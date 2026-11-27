#pragma once
#include "../GameState.h"

namespace GameState {
    class Loading : public GameFSM::State {
    public:
        void update(GameFSM::FullControl& control);
        void react(const RenderEvent& event, GameFSM::EventControl& control);
    };
}
