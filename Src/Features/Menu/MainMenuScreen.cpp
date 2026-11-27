#include <vector>
#include <raylib.h>
#include "MainMenuScreen.h"
#include "Engine/Core.h"
#include "Engine/UI.h"
#include "./AvatarMenuScreen.h"

namespace Layout = Engine::Layout;

MainMenuScreen::MainMenuScreen(GameContext& context) : Screen(context.renderer, context.navigation), context(context) {}

Engine::UI::Label& MainMenuScreen::getTitle()
{
    return title;
}

Engine::UI::Button& MainMenuScreen::getPlayButton()
{
    return playButton;
}

Engine::UI::Button& MainMenuScreen::getExitButton()
{
    return exitButton;
}

GameContext& MainMenuScreen::getContext()
{
    return context;
}

void MainMenuScreen::update(float deltaTime)
{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();

    title.setText("2D Shooter");
    title.setModifier(Engine::UI::Modifier().fontSize(50).textColor(WHITE));

    playButton.setBounds(Rectangle{});
    playButton.setLabel("PLAY");
    playButton.modifier(buttonStyle());

    exitButton.setBounds(Rectangle{});
    exitButton.setLabel("EXIT");
    exitButton.modifier(buttonStyle());

    const Rectangle area{ 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height) };
    const Vector2 buttonSize{ 200.0f, 60.0f };

    const std::vector<Rectangle> slots = Layout::Column()
        .spacing(30.0f)
        .mainAlign(Layout::Align::Center)
        .crossAlign(Layout::Align::Center)
        .build(area, { title.getSize(), buttonSize, buttonSize });

    title.setBounds(slots[0]);
    playButton.setBounds(slots[1]);
    exitButton.setBounds(slots[2]);

    playButton.update();
    exitButton.update();

    if (playButton.wasClicked()) {
        context.player = makeUnique<Player>(
            Character{},
            Vector2{ 500.0f, 500.0f }
        );

        getNavigation().push(makeUnique<AvatarMenuScreen>(
            getRenderer(),
            getNavigation(),
            context
        ));
        return;
    }

    if (exitButton.wasClicked()) {
        context.app.stop();
    }
}

void MainMenuScreen::render()
{
    getRenderer().clear(DarkGreen);

    title.render();
    playButton.render();
    exitButton.render();
}

void MainMenuScreen::onEnter() {}
void MainMenuScreen::onExit() {}
void MainMenuScreen::onPause() {}
void MainMenuScreen::onResume() {}

Engine::UI::Modifier MainMenuScreen::buttonStyle()
{
    return Engine::UI::Modifier()
        .background(WHITE)
        .hover(Color{ 225, 250, 244, 255 })
        .textColor(MainMenuScreen::DarkGreen)
        .fontSize(30)
        .borderThickness(0.0f)
        .borderColor(BLANK);
}