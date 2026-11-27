#pragma once
#include <array>
#include <string>
#include <raylib.h>
#include "Engine/Core.h"
#include "Engine/Navigation.h"
#include "Engine/UI.h"
#include "Engine/Graphics.h"
#include "../Game/GameContext.h"
#include "../Character/Avatar/Avatar.h"
#include "../Character/Avatar/AvatarFactory.h"

class AvatarMenuScreen : public Engine::Navigation::Screen
{
public:
    struct AvatarOption {
        AvatarVariant variant;
        std::string name;
        float damage;
        float armor;
        float movementSpeed;
        Color color;
        Rectangle bounds{};
        UniquePtr<Avatar> avatar;
    };

    AvatarMenuScreen(
        Engine::Graphics::Renderer& renderer,
        Engine::Navigation::NavigationStack& navigation,
        GameContext& context
    );

    GameContext& getContext();

    void update(float deltaTime) override;
    void render() override;

private:
    AvatarOption makeOption(AvatarVariant variant, Color color);

    // Layout
    void ensureAvatars();
    void layout();

    // Update
    void handleInput();

    // Render
    void drawTitle();
    void drawCard(const AvatarOption& option, bool selected, bool hovered);

    GameContext& context;

    std::array<AvatarOption, 3> options;

    Engine::UI::Button confirmButton;
    Engine::UI::Button backButton;

    int selectedIndex = 0;
    int hoveredIndex = -1;

    Rectangle titleBounds{};
};