#pragma once
#include <vector>
#include <array>
#include "Engine/Core.h"
#include "Engine/UI.h"
#include "Engine/Graphics.h"
#include "Engine/Navigation.h"
#include "../Player/Player.h"
#include "../World/World.h"
#include "Visitor/GameVisitor.h"

struct GameContext
{
	Engine::Application& app;
	Engine::Graphics::Renderer renderer;
	Engine::Navigation::NavigationStack navigation;
	UniquePtr<Engine::UI::Dialog> dialog;
	UniquePtr<Player> player;
	UniquePtr<World> world;
	Room* lockedRoom;
	float deltaTime = 0.0f;
	int selectedStage = 1;
	int unlockedStages = 1;
	std::string notice;
	float noticeTimer = 0.0f;
	bool isPaused = false;
};