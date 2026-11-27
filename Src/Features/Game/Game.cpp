#include "Game.h"
#include "./Visitor/GameVisitor.h"

Game::Game(Engine::Application& app)
    : context(app), state(context) {}

void Game::accept(GameVisitor& visitor) { visitor.visit(*this); }

GameContext& Game::getContext() { return context; }

GameFSM::Instance& Game::getState() { return state; }