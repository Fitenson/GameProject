#include <iostream>
#include <cctype>
#include <string>
#include <utility>
#include <raylib.h>
#include "AvatarMenuScreen.h"
#include "Engine/Core.h"
#include "../Character/Avatar/Soldier.h"
#include "../Character/Avatar/Assasin.h"
#include "../Character/Avatar/Tanker.h"
#include "../World/WorldScreen.h"

namespace UI = Engine::UI;

namespace {
    constexpr Color DarkGreen{ 20, 160, 133, 255 };
    constexpr Color Gold{ 255, 203, 0, 255 };
    constexpr Color CardHover{ 225, 250, 244, 255 };

    UI::Modifier buttonStyle()
    {
        return UI::Modifier()
            .background(WHITE)
            .hover(CardHover)
            .textColor(DarkGreen)
            .fontSize(30)
            .borderThickness(0.0f)
            .borderColor(BLANK);
    }

    std::string toUpper(std::string text)
    {
        for (char& character : text) {
            character = static_cast<char>(
                std::toupper(static_cast<unsigned char>(character))
                );
        }

        return text;
    }
}

AvatarMenuScreen::AvatarMenuScreen(
    Engine::Graphics::Renderer& renderer,
    Engine::Navigation::NavigationStack& navigation,
    GameContext& context
) : Screen(context.renderer, context.navigation),
context(context),
options{
    makeOption(AvatarVariant::Soldier, BLUE),
    makeOption(AvatarVariant::Assasin, PURPLE),
    makeOption(AvatarVariant::Tanker, ORANGE)
} {}

GameContext& AvatarMenuScreen::getContext() { return context; }

void AvatarMenuScreen::update(float)
{
    layout();
    handleInput();
}

void AvatarMenuScreen::render()
{
    getRenderer().clear(DarkGreen);

    drawTitle();

    for (size_t i = 0; i < options.size(); ++i) {
        drawCard(
            options[i],
            static_cast<int>(i) == selectedIndex,
            static_cast<int>(i) == hoveredIndex
        );
    }

    confirmButton.render();
    backButton.render();
}

AvatarMenuScreen::AvatarOption AvatarMenuScreen::makeOption(
    AvatarVariant variant,
    Color color
)
{
    AvatarOption option{};

    option.variant = variant;
    option.color = color;

    option.avatar = AvatarFactory::createAvatar(variant);

    option.name = option.avatar->getRole();
    option.damage = option.avatar->getDamage();
    option.armor = option.avatar->getArmor();
    option.movementSpeed = option.avatar->getMovementSpeed();

    return option;
}

void AvatarMenuScreen::ensureAvatars()
{
    for (auto& option : options) {
        if (option.avatar) {
            continue;
        }

        option.avatar = AvatarFactory::createAvatar(option.variant);

        if (!option.avatar) {
            continue;
        }

        option.name = option.avatar->getRole();
        option.damage = option.avatar->getDamage();
        option.armor = option.avatar->getArmor();
        option.movementSpeed = option.avatar->getMovementSpeed();
    }
}

void AvatarMenuScreen::layout()
{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();

    constexpr float CardWidth = 220.0f;
    constexpr float CardHeight = 320.0f;
    constexpr float CardSpacing = 30.0f;

    constexpr float ButtonWidth = 200.0f;
    constexpr float ButtonHeight = 60.0f;

    constexpr float TitleHeight = 50.0f;
    constexpr float TitleSpacing = 40.0f;
    constexpr float ButtonSpacing = 40.0f;

    ensureAvatars();

    // Complete content height.
    constexpr float ContentHeight =
        TitleHeight +
        TitleSpacing +
        CardHeight +
        ButtonSpacing +
        ButtonHeight;

    // Center the entire menu vertically.
    const float startY = (height - ContentHeight) * 0.5f;

    const float titleY = startY;
    const float cardY = titleY + TitleHeight + TitleSpacing;
    const float buttonsY = cardY + CardHeight + ButtonSpacing;

    // Center avatar cards horizontally.
    const float count = static_cast<float>(options.size());

    const float rowWidth =
        count * CardWidth + (count - 1.0f) * CardSpacing;

    const float startX = (width - rowWidth) * 0.5f;

    for (size_t i = 0; i < options.size(); ++i) {
        options[i].bounds = Rectangle{
            startX + static_cast<float>(i) * (CardWidth + CardSpacing),
            cardY,
            CardWidth,
            CardHeight
        };
    }

    // Title.
    titleBounds = Rectangle{
        0.0f,
        titleY,
        static_cast<float>(width),
        TitleHeight
    };

    // Center buttons horizontally.
    const float buttonsWidth = ButtonWidth * 2.0f + CardSpacing;
    const float buttonsX = (width - buttonsWidth) * 0.5f;

    backButton.modifier(buttonStyle());
    confirmButton.modifier(buttonStyle());

    backButton.setLabel("BACK");
    confirmButton.setLabel("START");

    backButton.setBounds(Rectangle{
        buttonsX,
        buttonsY,
        ButtonWidth,
        ButtonHeight
        });

    confirmButton.setBounds(Rectangle{
        buttonsX + ButtonWidth + CardSpacing,
        buttonsY,
        ButtonWidth,
        ButtonHeight
        });
}

void AvatarMenuScreen::handleInput()
{
    const int count = static_cast<int>(options.size());

    if (count == 0) {
        return;
    }

    // Mouse selection.
    const Vector2 mouse = GetMousePosition();

    hoveredIndex = -1;

    for (int index = 0; index < options.size(); ++index) {
        if (CheckCollisionPointRec(mouse, options[index].bounds)) {
            hoveredIndex = static_cast<int>(index);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                selectedIndex = hoveredIndex;
            }

            break;
        }
    }

    // Keyboard selection.
    if (IsKeyPressed(KEY_RIGHT)) {
        selectedIndex = (selectedIndex + 1) % count;
    }

    if (IsKeyPressed(KEY_LEFT)) {
        selectedIndex = (selectedIndex + count - 1) % count;
    }

    // Buttons.
    confirmButton.update();
    backButton.update();

    // Back to the main menu.
    if (backButton.wasClicked()) {
        context.navigation.pop();
        return;
    }

    if (confirmButton.wasClicked()) {
        const int count = static_cast<int>(options.size());

        // Validate the selected index.
        if (selectedIndex < 0 || selectedIndex >= count) {
            return;
        }

        // Make sure the Player exists.
        if (!context.player) {
            return;
        }

        AvatarOption& selectedOption = options[selectedIndex];

        // Make sure the selected avatar exists.
        if (!selectedOption.avatar) {
            return;
        }

        Character& character = context.player->getCharacter();

        character.setAvatarVariant(selectedOption.variant);
        character.setAvatar(std::move(selectedOption.avatar));

        if (selectedOption.variant == AvatarVariant::Tanker) {
            character.equip(makeUnique<Shield>(100));
        }

        context.navigation.push(makeUnique<WorldScreen>(context));
    }
}

void AvatarMenuScreen::drawTitle()
{
    auto& renderer = getRenderer();

    const std::string title = "CHOOSE YOUR AVATAR";
    constexpr int TitleSize = 50;

    const int titleWidth = renderer.measureText(title, TitleSize);

    renderer.drawText(
        title,
        Vector2{
            titleBounds.x + (titleBounds.width - titleWidth) * 0.5f,
            titleBounds.y
        },
        TitleSize,
        WHITE
    );
}

void AvatarMenuScreen::drawCard(
    const AvatarOption& option,
    bool selected,
    bool hovered
)
{
    auto& renderer = getRenderer();

    renderer.drawRectangle(option.bounds, hovered ? CardHover : WHITE);

    // Avatar preview.
    const Rectangle preview{
        option.bounds.x + 20.0f,
        option.bounds.y + 20.0f,
        option.bounds.width - 40.0f,
        140.0f
    };

    renderer.drawRectangle(preview, option.color);

    // Avatar name.
    constexpr int NameSize = 28;

    const int nameWidth = renderer.measureText(option.name, NameSize);
    const float nameY = preview.y + preview.height + 15.0f;

    renderer.drawText(
        option.name,
        Vector2{
            option.bounds.x + (option.bounds.width - nameWidth) * 0.5f,
            nameY
        },
        NameSize,
        DarkGreen
    );

    // Avatar statistics.
    const std::string lines[3] = {
        "DAMAGE  " + std::to_string(static_cast<int>(option.damage)),
        "ARMOR   " + std::to_string(static_cast<int>(option.armor)),
        "SPEED   " + std::to_string(static_cast<int>(option.movementSpeed))
    };

    float lineY = nameY + 40.0f;

    for (const std::string& line : lines) {
        renderer.drawText(
            line,
            Vector2{ option.bounds.x + 40.0f, lineY },
            18,
            DARKGRAY
        );

        lineY += 24.0f;
    }

    // Selection outline.
    if (selected) {
        renderer.drawRectangleOutline(option.bounds, 6.0f, Gold);
    }
}