#include "WorldScreen.h"
#include "../Character/Weapon/WeaponFactory.h"
#include "../Character/NPC/Trooper.h"
#include "./Room/Entrance.h"

namespace
{
    constexpr int CoinPerKill = 5;
    constexpr size_t MaxAllies = 3;

    // Select the Trooper's weapon based on the player's avatar.
    WeaponType startingWeapon(const std::string& role)
    {
        if (role == "Assasin")
            return WeaponType::Sword;

        if (role == "Tanker")
            return WeaponType::HeavyGun;

        return WeaponType::Gun;
    }

    void keepOutOfObstacles(
        const Map& map,
        Entity& entity,
        const Vector2& before)
    {
        Vector2 after = entity.getPosition();

        if (!map.isBlocked(after))
            return;

        const Vector2 slideX{ after.x, before.y };
        const Vector2 slideY{ before.x, after.y };

        if (!map.isBlocked(slideX))
            after = slideX;
        else if (!map.isBlocked(slideY))
            after = slideY;
        else
            after = before;

        entity.setPosition(after);
    }

    // Render ammunition information.
    void drawAmmo(GameContext& context)
    {
        Engine::Graphics::Renderer& renderer = context.renderer;

        const AmmoInfo ammo =
            context.player->getCharacter().getCurrentAmmoInfo();

        if (!ammo.used)
            return;

        const float y =
            static_cast<float>(GetScreenHeight()) - 76.0f;

        if (ammo.reloading)
        {
            renderer.drawText(
                "RELOADING...",
                Vector2{ 16.0f, y },
                26,
                Color{ 245, 200, 60, 255 }
            );
        }
        else
        {
            const bool low =
                ammo.loaded <= std::max(1, ammo.capacity / 4);

            renderer.drawText(
                std::to_string(ammo.loaded) +
                " / " +
                std::to_string(ammo.capacity),
                Vector2{ 16.0f, y },
                30,
                low
                ? Color{ 230, 90, 70, 255 }
                : WHITE
            );
        }

        renderer.drawText(
            "R: reload   (spare bullets: " +
            std::to_string(ammo.standby) + ")",
            Vector2{ 16.0f, y + 34.0f },
            14,
            Color{ 200, 215, 215, 255 }
        );
    }

    // Render the gameplay HUD.
    void drawHud(GameContext& context)
    {
        Engine::Graphics::Renderer& renderer = context.renderer;

        const Room* room = context.world.get()->getCurrentRoom();
        const std::string roomText = "ROOM: " + room->getName();

        renderer.drawText(
            roomText,
            Vector2{ 16.0f, 16.0f },
            22,
            WHITE
        );

        // Player currency.
        renderer.drawText(
            "Coin: " + std::to_string(context.player->getCoins()),
            Vector2{
                16.0f,
                static_cast<float>(GetScreenHeight()) - 110.0f
            },
            20,
            Color{ 245, 200, 60, 255 }
        );

        drawAmmo(context);

        // Pickup notification.
        if (context.noticeTimer > 0.0f)
        {
            const int width =
                renderer.measureText(context.notice, 24);

            renderer.drawText(
                context.notice,
                Vector2{
                    (static_cast<float>(GetScreenWidth()) - width) * 0.5f,
                    120.0f
                },
                24,
                Color{ 255, 230, 120, 255 }
            );
        }
    }
}


WorldScreen::WorldScreen(GameContext& context)
: Screen(context.renderer, context.navigation), context(context) {}

// Gameplay screen has become active.
void WorldScreen::onEnter()
{
    if (!context.player) {
        return;
    }

    Character& character = context.player->getCharacter();

    if (!character.getAvatar()) {
        return;
    }

    // Create the world object
    context.world = makeUnique<World>();

    const Vector2 spawn = context.world->getCurrentRoom()->getMap().getSpawn();

    context.player->setPosition(spawn);
    context.player->setCurrentRoom(context.world->getCurrentRoom());

    // Restore character HP.
    character.heal(character.getMaxHp());

    // Reset kill tracking.
    context.player->setLastKills(0);

    // Create the starting weapon.
    if (character.getWeaponCount() == 0) {
        WeaponType weaponType = WeaponType::Gun;

        switch (character.getAvatarVariant()) {
        case AvatarVariant::Soldier:
            weaponType = WeaponType::Gun;
            break;

        case AvatarVariant::Assasin:
            weaponType = WeaponType::Sword;
            break;

        case AvatarVariant::Tanker:
            weaponType = WeaponType::HeavyGun;
            break;
        }

        character.equip(WeaponFactory::create(weaponType));
    }

    // Position allies.
    auto& allies = context.player->getAllies();

    float offset = 0.0f;

    for (UniquePtr<Ally>& ally : allies) {
        if (!ally) {
            continue;
        }

        offset += 24.0f;

        ally->setPosition(Vector2{
            spawn.x - offset,
            spawn.y + 10.0f
            });

        ally->setPlayerPosition(spawn);
    }

    // Set initial world focus.
    context.world->setFocus(spawn);
}

void WorldScreen::update(float deltaTime)
{
    context.deltaTime = deltaTime;
}

void WorldScreen::render()
{
    if (!context.world || !context.player)
        return;

    Engine::Graphics::Renderer& renderer = context.renderer;

    // Render the world.
    renderer.beginWorld(
        context.world->getCamera().getCamera()
    );

    context.world->render(renderer);

    // Render allies.
    for (const UniquePtr<Ally>& ally : context.player->getAllies())
    {
        ally->render(renderer);
    }

    // Render player.
    context.player->render(renderer);

    renderer.endWorld();

    // Render HUD.
    drawHud(context);
}