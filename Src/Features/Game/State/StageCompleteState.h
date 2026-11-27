#pragma once
#include "../GameState.h"

namespace GameState
{
    class StageComplete : public GameFSM::State {
    private:
        bool leaving = false;

    public:
        void enter(GameFSM::Control& control);
        void update(GameFSM::FullControl& control);
        void react(const RenderEvent& event, GameFSM::EventControl& control);
        void exit(GameFSM::Control& control);
    };
}
