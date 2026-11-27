#pragma once
#include "Engine/Navigation.h"
#include "Engine/UI.h"
#include "Engine/Graphics.h"
#include "../Game/GameContext.h"

class MainMenuScreen : public Engine::Navigation::Screen
{
public:
    MainMenuScreen(GameContext& context);

    static constexpr Color DarkGreen{ 20, 160, 133, 255 };

    Engine::UI::Label& getTitle();
    Engine::UI::Button& getPlayButton();
    Engine::UI::Button& getExitButton();

    GameContext& getContext();

    void update(float deltaTime) override;
    void onEnter() override;
    void onExit() override;
    void onPause() override;
    void onResume() override;
    void render() override;

private:
    GameContext& context;
    Engine::UI::Label title;
    Engine::UI::Button playButton;
    Engine::UI::Button exitButton;

    Engine::UI::Modifier buttonStyle();
};