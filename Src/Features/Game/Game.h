#pragma once
#include "Engine/Core.h"
#include "GameState.h"
#include "GameContext.h"
#include "State/StageCompleteState.h"
#include "State/GameOverState.h"
#include "State/LoadingState.h"
#include "State/PlayingState.h"
#include "State/PausedState.h"

class GameVisitor;

class Game
{
public:
    Game(Engine::Application& app);

    GameFSM::Instance& getState();
    GameContext& getContext();

    void accept(GameVisitor& visitor);

private:
    GameContext context;
    GameFSM::Instance state;
};