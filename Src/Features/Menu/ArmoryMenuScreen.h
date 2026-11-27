#pragma once
#include <array>
#include <functional>
#include <string>
#include <vector>
#include <raylib.h>
#include "Engine/Core.h"
#include "Engine/UI.h"
#include "Engine/Graphics.h"
#include "Engine/Navigation.h"
#include "../Game/GameContext.h"
#include "../Player/Player.h"
#include "../Character/Weapon/Gun/GunAttachment.h"

class ArmoryMenuScreen : public Engine::Navigation::Screen {
public:
    enum class Tab { Weapons, Allies };

    struct Control {
        Engine::UI::Button button;
        Rectangle bounds{};
        bool enabled;
        bool highlighted;
        std::function<void()> action;
    };

    ArmoryMenuScreen(GameContext& context, std::string backLabel = "BACK");

    // Screen interface
    void update(float deltaTime) override;
    void render() override;

    // Player and attachment storage
    Player& getPlayer();
    GameContext& getContext();

private:
    // Layout
    void layoutWeaponsTab(float contentX, float contentY);
    void layoutAlliesTab(float contentX, float contentY);

    // Helpers used by layout
    void addLabel(const std::string& text, float x, float y, float width, float height);
    void addControl(
        const Rectangle& bounds,
        const std::string& text,
        bool highlighted,
        std::function<void()> action
    );

    Player& player;
    GameContext& context;

    Tab tab = Tab::Weapons;
    int inventoryPage = 0;
    int hovered = -1;
    bool closeRequested = false;

    std::string message;
    float messageTimer = 0.0f;

    std::vector<Control> controls;
    std::vector<Engine::UI::Label> labels;
    std::vector<Rectangle> panels;

    std::string backLabel;
};