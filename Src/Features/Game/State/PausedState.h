#pragma once
#include "../GameState.h"

namespace GameState {
	class Paused : public GameFSM::State {
	private:
		bool leaving = false;

	public:
		void update(GameFSM::FullControl& control);
		void enter(GameFSM::Control& control);
		void react(const RenderEvent& event, GameFSM::EventControl& control);
		void exit(GameFSM::Control& control);
	};
}