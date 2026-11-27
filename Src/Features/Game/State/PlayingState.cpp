#include "PlayingState.h"
#include <algorithm>
#include <raylib.h>
#include "../../Player/Player.h"
#include "../../World/World.h"
#include "../../Monster/ZombieKing.h"

void GameState::Playing::update(GameFSM::FullControl& control)
{
    GameContext& context = control.context();

    if (IsKeyPressed(KEY_ESCAPE))
    {
        control.changeTo<GameState::Paused>();
        return;
    }

    if (context.dialog)
    {
        const int choice = context.dialog->update(context.deltaTime);

        if (choice >= 0)
        {
            if (choice == 1 && context.lockedRoom && context.player)
            {
                std::vector<Key>& keys = context.player->getCharacter().getKeys();

                if (!keys.empty())
                {
                    //  Use key to unlock the room
                    keys.pop_back();
                    context.lockedRoom->setIsLocked(false);
                }
            }

            context.lockedRoom = nullptr;
            context.dialog.reset();
            context.isPaused = false;
        }
        return;
    }

    if (!context.world || !context.player)
        return;

    Player& player = *context.player;
    World& world = *context.world;

    // Aim at the mouse, then update shield and ability timers.
    player.setAimTarget(world.getCamera().screenToWorld2D(GetMousePosition()));
    player.update(context.deltaTime);

    // Follow the player, load the visible chunks, remove finished zombies.
    world.update(context.deltaTime, player.getPosition());

    context.noticeTimer = std::max(0.0f, context.noticeTimer - context.deltaTime);

    // Remove defeated allies.
    std::erase_if(
        player.getAllies(),
        [](const UniquePtr<Ally>& ally) {
            return !ally || ally->isDead() || (ally->getIsClone() && ally->getLifetimeLeft() <= 0.0f);
        }
    );

    // Player died. Change state to GameOver
    if (player.isDead())
    {
        control.changeTo<GameState::GameOver>();
        return;
    }

    //  Player kill the boss. Change state to complete
    if (Room* room = player.getCurrentRoom())
    {
        for (const UniquePtr<Zombie>& enemy : room->getEnemies())
        {
            const ZombieKing* king = dynamic_cast<const ZombieKing*>(enemy.get());
            if (king && king->isDead())
            {
                control.changeTo<GameState::StageComplete>();
                return;
            }
        }
    }
}

void GameState::Playing::react(const RenderEvent& event, GameFSM::EventControl& control) {
    GameContext& context = control.context();
    if (context.dialog) {
        context.dialog->render(context.renderer);
    }
}