#pragma once
#include "Engine/Navigation.h"
#include "../Game/GameContext.h"

class WorldScreen : public Engine::Navigation::Screen
{
public:
    WorldScreen(GameContext& context);

    void onEnter() override;
    void update(float deltaTime) override;
    void render() override;

private:
    GameContext& context;
};