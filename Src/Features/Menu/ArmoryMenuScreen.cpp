#include <algorithm>
#include <functional>
#include <string>
#include <utility>
#include <raylib.h>
#include <variant>
#include "ArmoryMenuScreen.h"
#include "../Character/Weapon/Gun/Gun.h"
#include "../Character/Weapon/Gun/HeavyGun.h"
#include "../Character/Weapon/Gun/Attachment/Scope.h"
#include "../Character/Weapon/Gun/Attachment/Compensator.h"
#include "../Character/Weapon/Gun/Attachment/Suppressor.h"
#include "../Character/Weapon/Gun/Attachment/HeavyBipod.h"
#include "../Character/Weapon/Gun/Attachment/HeavySpeedLoader.h"
#include "../Character/Weapon/Gun/Attachment/HeavyMuzzleBrake.h"
#include "../Character/Weapon/Sword/Sword.h"
#include "../Character/Weapon/Sword/Attachment/Serrations.h"
#include "../Character/Weapon/Sword/Attachment/Fuller.h"
#include "../Character/Weapon/Sword/Attachment/Crescent.h"

namespace {
    constexpr Color BackgroundColor{ 18, 34, 38, 255 };
    constexpr Color PanelColor{ 28, 52, 58, 255 };
    constexpr Color DarkGreen{ 20, 160, 133, 255 };
    constexpr Color HighlightColor{ 245, 200, 60, 255 };

    constexpr float PanelWidth = 760.0f;
    constexpr float PanelHeight = 500.0f;

    constexpr float ButtonWidth = 160.0f;
    constexpr float ButtonHeight = 48.0f;
    constexpr float ButtonSpacing = 20.0f;

    constexpr int AllyMaxLevel = 10;
    constexpr float ArmorPerLevel = 5.0f;
    constexpr int ArmorCostPerLevel = 30;
    constexpr int HealCost = 20;

    Engine::UI::Modifier armoryButtonStyle(bool enabled)
    {
        return Engine::UI::Modifier()
            .fontSize(22)
            .textColor(enabled ? WHITE : LIGHTGRAY)
            .disabled(!enabled);
    }
}

ArmoryMenuScreen::ArmoryMenuScreen(
    GameContext& context,
    std::string backLabel
): Screen(context.renderer, context.navigation),
player(*context.player), context(context),
backLabel(std::move(backLabel)) {}

Player& ArmoryMenuScreen::getPlayer()
{
    return player;
}

GameContext& ArmoryMenuScreen::getContext()
{
    return context;
}

void ArmoryMenuScreen::update(float deltaTime)
{
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());

    const float panelX = (width - PanelWidth) * 0.5f;
    const float panelY = (height - PanelHeight) * 0.5f;

    panels.clear();
    labels.clear();
    controls.clear();

    panels.push_back(Rectangle{ panelX, panelY, PanelWidth, PanelHeight });

    // Title
    addLabel("ARMORY", panelX + 30.0f, panelY + 20.0f, PanelWidth - 60.0f, 45.0f);

    // Tabs
    const float tabY = panelY + 85.0f;
    const float tabWidth = 180.0f;

    addControl(
        Rectangle{ panelX + 40.0f, tabY, tabWidth, ButtonHeight },
        "WEAPONS",
        tab == Tab::Weapons,
        [this]() {
            tab = Tab::Weapons;
            inventoryPage = 0;
        }
    );

    addControl(
        Rectangle{ panelX + 40.0f + tabWidth + ButtonSpacing, tabY, tabWidth, ButtonHeight },
        "ALLIES",
        tab == Tab::Allies,
        [this]() {
            tab = Tab::Allies;
        }
    );

    const float contentX = panelX + 50.0f;
    const float contentY = tabY + 85.0f;

    if (tab == Tab::Weapons) {
        layoutWeaponsTab(contentX, contentY);
    }
    else {
        layoutAlliesTab(contentX, contentY);
    }

    // Back button
    addControl(
        Rectangle{
            panelX + PanelWidth - ButtonWidth - 40.0f,
            panelY + PanelHeight - ButtonHeight - 25.0f,
            ButtonWidth,
            ButtonHeight
        },
        backLabel,
        false,
        [this]() {
            closeRequested = true;
        }
    );

    // Notification timer
    if (messageTimer > 0.0f) {
        messageTimer = std::max(0.0f, messageTimer - deltaTime);
    }

    // Close menu
    if (closeRequested || IsKeyPressed(KEY_ESCAPE)) {
        closeRequested = false;
        context.isPaused = false;
        getNavigation().pop();
        return;
    }

    // Switch tabs using keyboard
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT)) {
        tab = (tab == Tab::Weapons) ? Tab::Allies : Tab::Weapons;
    }

    const Vector2 mouse = GetMousePosition();

    hovered = -1;

    // Detect hovered control
    for (int index = 0; index < static_cast<int>(controls.size()); ++index) {
        const auto& control = controls[index];

        if (control.enabled && CheckCollisionPointRec(mouse, control.bounds)) {
            hovered = index;
            break;
        }
    }

    // Update buttons and execute actions
    for (auto& control : controls) {
        control.button.setEnabled(control.enabled);
        control.button.modifier(armoryButtonStyle(control.enabled));
        control.button.update();

        if (control.button.wasClicked() && control.enabled && control.action) {
            control.action();
        }
    }
}

void ArmoryMenuScreen::render()
{
    auto& renderer = getRenderer();

    renderer.clear(BackgroundColor);

    // Panels
    for (const Rectangle& panel : panels) {
        renderer.drawRectangle(panel, PanelColor);
        renderer.drawRectangleOutline(panel, 2.0f, DarkGreen);
    }

    // Labels
    for (auto& label : labels) {
        label.render();
    }

    // Buttons
    for (size_t i = 0; i < controls.size(); ++i) {
        auto& control = controls[i];

        control.button.render();

        if (control.highlighted) {
            renderer.drawRectangleOutline(control.bounds, 4.0f, HighlightColor);
        }

        if (static_cast<int>(i) == hovered) {
            renderer.drawRectangleOutline(control.bounds, 2.0f, DarkGreen);
        }
    }

    // Notification
    if (messageTimer > 0.0f) {
        const int textWidth = renderer.measureText(message, 24);

        const unsigned char alpha = static_cast<unsigned char>(
            255.0f * std::min(1.0f, messageTimer)
            );

        renderer.drawText(
            message,
            Vector2{
                (static_cast<float>(GetScreenWidth()) - textWidth) * 0.5f,
                static_cast<float>(GetScreenHeight()) - 60.0f
            },
            24,
            Color{ 245, 200, 60, alpha }
        );
    }
}

void ArmoryMenuScreen::addLabel(
    const std::string& text,
    float x,
    float y,
    float width,
    float height
)
{
    Engine::UI::Label label(text);
    label.setBounds(Rectangle{ x, y, width, height });
    label.setModifier(
        Engine::UI::Modifier()
        .fontSize(20)
        .textColor(Color{ 230, 235, 235, 255 })
    );

    labels.push_back(std::move(label));
}

void ArmoryMenuScreen::addControl(
    const Rectangle& bounds,
    const std::string& text,
    bool highlighted,
    std::function<void()> action
)
{
    Engine::UI::Button button(bounds, text);
    button.modifier(armoryButtonStyle(true));

    controls.push_back(Control{
        std::move(button),
        bounds,
        true,
        highlighted,
        std::move(action)
        });
}

void ArmoryMenuScreen::layoutWeaponsTab(float contentX, float contentY)
{
    Character& character = player.getCharacter();

    // The player has one weapon, stored at index 0.
    Weapon* weapon = character.getWeapon(0);

    if (!weapon) {
        addLabel("NO WEAPONS AVAILABLE", contentX, contentY, 600.0f, 35.0f);
        return;
    }

    // Weapon info and upgrade
    addLabel(
        "WEAPON: " + weapon->getName() +
        "   LEVEL: " + std::to_string(weapon->getLevel()) + " / " + std::to_string(Weapon::MaxLevel),
        contentX, contentY - 10.0f, 400.0f, 30.0f
    );

    addLabel(
        "COINS: " + std::to_string(player.getCoins()),
        contentX, contentY + 25.0f, 400.0f, 30.0f
    );

    const bool canUpgrade =
        !weapon->isLevelMax() &&
        player.getCoins() >= weapon->getUpgradeCost();

    const std::string upgradeText = weapon->isLevelMax()
        ? "MAX LEVEL"
        : "UPGRADE - " + std::to_string(weapon->getUpgradeCost());

    addControl(
        Rectangle{ contentX + 420.0f, contentY - 5.0f, 250.0f, 45.0f },
        upgradeText,
        false,
        [this]() {
            Weapon* currentWeapon = player.getCharacter().getWeapon(0);

            if (!currentWeapon || currentWeapon->isLevelMax()) {
                return;
            }

            const int cost = currentWeapon->getUpgradeCost();

            if (player.getCoins() < cost) {
                message = "NOT ENOUGH COINS";
                messageTimer = 2.0f;
                return;
            }

            player.setCoins(player.getCoins() - cost);
            currentWeapon->setLevel(currentWeapon->getLevel() + 1);

            message = "WEAPON UPGRADED";
            messageTimer = 2.0f;
        }
    );
    controls.back().enabled = canUpgrade;
    controls.back().button.setEnabled(canUpgrade);
    controls.back().button.modifier(armoryButtonStyle(canUpgrade));

    Character::Inventory& inventory = character.getInventory();
    const int total = inventory.size();

    addLabel("PARTS: " + std::to_string(total), contentX, contentY + 65.0f, 400.0f, 30.0f);

    if (total == 0) {
        addLabel("NO PARTS IN YOUR INVENTORY", contentX, contentY + 100.0f, 600.0f, 35.0f);
        return;
    }

    constexpr int perPage = 3;
    const int pages = (total + perPage - 1) / perPage;
    inventoryPage = std::clamp(inventoryPage, 0, pages - 1);

    const int first = inventoryPage * perPage;
    const int last = std::min(total, first + perPage);

    auto iterator = inventory.getIterator();
    for (int skip = 0; skip < first; ++skip) ++iterator;

    // The weapon the player holds decides which parts fit.
    // HeavyGun derives from Gun, so both normal and heavy guns end up in `gun`.
    Gun* gun = dynamic_cast<Gun*>(weapon);
    const bool isHeavy = dynamic_cast<HeavyGun*>(weapon) != nullptr;
    Sword* sword = dynamic_cast<Sword*>(weapon);

    float rowY = contentY + 100.0f;

    for (int index = first; index < last; ++index, ++iterator) {
        const Attachment attachment = iterator.getCurrent()->getValue();

        const GunAttachment* gunPart = std::get_if<GunAttachment>(&attachment.attachment);
        const SwordAttachment* swordPart = std::get_if<SwordAttachment>(&attachment.attachment);

        // partName must match what AssemblyWeaponVisitor searches for.
        std::string partName = Weapon::getAttachmentName(attachment);
        int cost = 40;
        bool heavyPart = false;

        if (gunPart) {
            switch (*gunPart) {
            case GunAttachment::Scope:
                partName = "Scope";
                cost = 40;
                break;
            case GunAttachment::Compensator:
                partName = "Compensator";
                cost = 60;
                break;
            case GunAttachment::Suppressor:
                partName = "Suppressor";
                cost = 80;
                break;
            case GunAttachment::HeavyBipod:
                partName = "HeavyBipod";
                cost = 70;
                heavyPart = true;
                break;
            case GunAttachment::HeavySpeedLoader:
                partName = "HeavySpeedLoader";
                cost = 60;
                heavyPart = true;
                break;
            case GunAttachment::HeavyMuzzleBrake:
                partName = "HeavyMuzzleBrake";
                cost = 80;
                heavyPart = true;
                break;
            default:
                break;
            }
        }
        else if (swordPart) {
            switch (*swordPart) {
            case SwordAttachment::Serrations:
                partName = "Serrations";
                cost = 60;
                break;
            case SwordAttachment::Fuller:
                partName = "Fuller";
                cost = 50;
                break;
            case SwordAttachment::Crescent:
                partName = "Crescent";
                cost = 70;
                break;
            default:
                break;
            }
        }

        const int sellPrice = cost / 2;

        // Normal gun parts fit a normal gun, heavy parts fit the heavy gun, sword parts fit a sword.
        const bool matches = (gunPart && gun && heavyPart == isHeavy) || (swordPart && sword);

        bool installed = false;
        if (gunPart && gun) {
            installed = gun->getParts().searchIf([&](GunPart* part) { return part && part->getName() == partName; }) != nullptr;
        }
        else if (swordPart && sword) {
            installed = sword->getParts().searchIf([&](SwordPart* part) { return part && part->getName() == partName; }) != nullptr;
        }

        std::string text = partName + (gunPart ? (heavyPart ? "  [HEAVY]" : "  [GUN]") : "  [SWORD]");
        if (!matches)  text += "  - can't use";
        if (installed) text += "  - installed";

        addLabel(text, contentX, rowY, 330.0f, 40.0f);

        // ATTACH
        addControl(
            Rectangle{ contentX + 340.0f, rowY, 120.0f, 40.0f },
            "ATTACH",
            false,
            [this, index, gun, sword, attachment, partName]() {
                Character& tempCharacter = player.getCharacter();

                // Read the enum from the captured copy, not from a pointer into the loop.
                const GunAttachment* gunPart = std::get_if<GunAttachment>(&attachment.attachment);
                const SwordAttachment* swordPart = std::get_if<SwordAttachment>(&attachment.attachment);

                if (gun && gunPart) {
                    GunPart* part = nullptr;
                    switch (*gunPart) {
                    case GunAttachment::Scope:            part = new Scope(partName);            break;
                    case GunAttachment::Compensator:      part = new Compensator(partName);      break;
                    case GunAttachment::Suppressor:       part = new Suppressor(partName);       break;
                    case GunAttachment::HeavyBipod:       part = new HeavyBipod(partName);       break;
                    case GunAttachment::HeavySpeedLoader: part = new HeavySpeedLoader(partName); break;
                    case GunAttachment::HeavyMuzzleBrake: part = new HeavyMuzzleBrake(partName); break;
                    default: break;
                    }
                    if (!part) return;
                    gun->addPart(part);
                }
                else if (sword && swordPart) {
                    SwordPart* part = nullptr;
                    switch (*swordPart) {
                    case SwordAttachment::Serrations: part = new Serrations(partName); break;
                    case SwordAttachment::Fuller:     part = new Fuller(partName);     break;
                    case SwordAttachment::Crescent:   part = new Crescent(partName);   break;
                    default: break;
                    }
                    if (!part) return;
                    sword->addPart(part);
                }
                else {
                    return;
                }

                tempCharacter.getInventory().pop(index);
                tempCharacter.setIsWeaponReady(false);   // AssemblyWeaponVisitor rebuilds the weapon

                message = "PART ATTACHED";
                messageTimer = 2.0f;
            }
        );

        const bool canAttach = matches && !installed;
        controls.back().enabled = canAttach;
        controls.back().button.setEnabled(canAttach);
        controls.back().button.modifier(armoryButtonStyle(canAttach));

        // SELL
        addControl(
            Rectangle{ contentX + 470.0f, rowY, 120.0f, 40.0f },
            "SELL +" + std::to_string(sellPrice),
            false,
            [this, index, sellPrice]() {
                player.setCoins(player.getCoins() + sellPrice);
                player.getCharacter().getInventory().pop(index);

                message = "PART SOLD";
                messageTimer = 2.0f;
            }
        );

        rowY += 45.0f;
    }

    // Paging, bottom left of the panel (same row as the BACK button).
    if (pages > 1) {
        const float pageY = contentY - 170.0f + PanelHeight - ButtonHeight - 25.0f;

        addControl(Rectangle{ contentX - 10.0f, pageY, 110.0f, ButtonHeight }, "< PAGE", false,
            [this, pages]() { inventoryPage = (inventoryPage + pages - 1) % pages; });

        addControl(Rectangle{ contentX + 110.0f, pageY, 110.0f, ButtonHeight }, "PAGE >", false,
            [this, pages]() { inventoryPage = (inventoryPage + 1) % pages; });
    }
}

void ArmoryMenuScreen::layoutAlliesTab(float contentX, float contentY)
{
    auto& allies = player.getAllies();

    addLabel(
        "YOUR ALLIES: " + std::to_string(allies.size()) + "     COINS: " + std::to_string(player.getCoins()),
        contentX, contentY - 10.0f, 600.0f, 30.0f
    );

    if (allies.empty()) {
        addLabel("YOU DO NOT HAVE ANY ALLIES", contentX, contentY + 40.0f, 600.0f, 35.0f);
        return;
    }

    float rowY = contentY + 25.0f;

    for (size_t i = 0; i < allies.size(); ++i) {
        if (!allies[i]) {
            continue;
        }

        Ally& ally = *allies[i];
        Character& allyCharacter = ally.getCharacter();
        Weapon* weapon = allyCharacter.getWeapon(0);

        const int weaponLevel = weapon ? weapon->getLevel() : 1;
        const int armorLevel = ally.getArmorLevel();

        addLabel(
            allyCharacter.getName() +
            "   HP " + std::to_string(static_cast<int>(allyCharacter.getHp())) +
            "/" + std::to_string(static_cast<int>(allyCharacter.getMaxHp())) +
            "   WEAPON LV " + std::to_string(weaponLevel) + "/" + std::to_string(AllyMaxLevel) +
            "   ARMOR LV " + std::to_string(armorLevel) + "/" + std::to_string(AllyMaxLevel),
            contentX, rowY, 650.0f, 28.0f
        );

        const float buttonY = rowY + 30.0f;

        // Upgrade weapon
        const bool weaponMax = !weapon || weaponLevel >= AllyMaxLevel;
        const int weaponCost = weapon ? weapon->getUpgradeCost() : 0;

        addControl(
            Rectangle{ contentX, buttonY, 200.0f, 36.0f },
            weaponMax ? "WEAPON MAX" : "WEAPON - " + std::to_string(weaponCost),
            false,
            [this, i]() {
                auto& list = player.getAllies();
                if (i >= list.size() || !list[i]) return;

                Weapon* tempWeapon = list[i]->getCharacter().getWeapon(0);
                if (!tempWeapon || tempWeapon->getLevel() >= AllyMaxLevel) return;

                const int cost = tempWeapon->getUpgradeCost();
                if (player.getCoins() < cost) {
                    message = "NOT ENOUGH COINS";
                    messageTimer = 2.0f;
                    return;
                }

                player.setCoins(player.getCoins() - cost);
                tempWeapon->setLevel(tempWeapon->getLevel() + 1);

                message = "ALLY WEAPON UPGRADED";
                messageTimer = 2.0f;
            }
        );
        const bool canUpgradeWeapon = !weaponMax && player.getCoins() >= weaponCost;
        controls.back().enabled = canUpgradeWeapon;
        controls.back().button.setEnabled(canUpgradeWeapon);
        controls.back().button.modifier(armoryButtonStyle(canUpgradeWeapon));

        // Upgrade armor
        const bool armorMax = armorLevel >= AllyMaxLevel;
        const int armorCost = ArmorCostPerLevel * armorLevel;

        addControl(
            Rectangle{ contentX + 210.0f, buttonY, 200.0f, 36.0f },
            armorMax ? "ARMOR MAX" : "ARMOR - " + std::to_string(armorCost),
            false,
            [this, i]() {
                auto& list = player.getAllies();
                if (i >= list.size() || !list[i]) return;

                Ally& a = *list[i];
                if (a.getArmorLevel() >= AllyMaxLevel) return;

                const int cost = ArmorCostPerLevel * a.getArmorLevel();
                if (player.getCoins() < cost) {
                    message = "NOT ENOUGH COINS";
                    messageTimer = 2.0f;
                    return;
                }

                player.setCoins(player.getCoins() - cost);

                float armor = a.getCharacter().getArmor() + ArmorPerLevel;
                a.getCharacter().setArmor(armor);
                a.setArmorLevel(a.getArmorLevel() + 1);

                message = "ALLY ARMOR UPGRADED";
                messageTimer = 2.0f;
            }
        );
        const bool canUpgradeArmor = !armorMax && player.getCoins() >= armorCost;
        controls.back().enabled = canUpgradeArmor;
        controls.back().button.setEnabled(canUpgradeArmor);
        controls.back().button.modifier(armoryButtonStyle(canUpgradeArmor));

        // Heal (no limit, only costs coins)
        const bool hurt = allyCharacter.getHp() < allyCharacter.getMaxHp();

        addControl(
            Rectangle{ contentX + 420.0f, buttonY, 200.0f, 36.0f },
            "HEAL - " + std::to_string(HealCost),
            false,
            [this, i]() {
                auto& list = player.getAllies();
                if (i >= list.size() || !list[i]) return;

                Character& c = list[i]->getCharacter();
                if (c.getHp() >= c.getMaxHp()) return;

                if (player.getCoins() < HealCost) {
                    message = "NOT ENOUGH COINS";
                    messageTimer = 2.0f;
                    return;
                }

                player.setCoins(player.getCoins() - HealCost);
                c.heal(c.getMaxHp());

                message = "ALLY HEALED";
                messageTimer = 2.0f;
            }
        );
        const bool canHeal = hurt && !allyCharacter.isDead() && player.getCoins() >= HealCost;
        controls.back().enabled = canHeal;
        controls.back().button.setEnabled(canHeal);
        controls.back().button.modifier(armoryButtonStyle(canHeal));

        rowY += 80.0f;
    }
}