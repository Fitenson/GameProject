#pragma once

#include <hfsm2/machine.hpp>
#include "GameContext.h"

class RenderEvent {};

using GameConfig = hfsm2::Config::ContextT<GameContext&>;
using GameMachine = hfsm2::MachineT<GameConfig>;

namespace GameState {
    class Loading;
    class Playing;
    class Paused;
    class StageComplete;
    class GameOver;
}

// MainMenu is first, so it is the initial state.
using GameFSM = GameMachine::PeerRoot<
    GameState::Loading,
    GameState::Playing,
    GameState::Paused,
    GameState::StageComplete,
    GameState::GameOver
>;