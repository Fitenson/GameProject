#include <algorithm>
#include <cmath>
#include "Forest.h"
#include "../Map/Cell.h"
#include "../Map/MapGenerator.h"
#include "../../Game/Visitor/GameVisitor.h"

namespace {
	constexpr int Border = 3;      // MapGenerator's tree border
	constexpr int DoorHalf = 3;    // opening is 7 cells tall
	constexpr int KeyCount = 2;
}

Forest::Forest() : Room("Forest", "Dark forest", false, false) {
	this->config = RoomConfig::create(3, 0xF0125742ull, { .level = 3, .health = 1.6f, .speed = 1.1f, .damage = 1.4f });

	MapLayout layout = MapGenerator::generate(config);

	const float cell = static_cast<float>(Cell::Size);
	const int W = layout.cellsX;
	const int spawnY = static_cast<int>(layout.spawn.y / cell);

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * W + x]; };
	const auto toPixels = [cell](int x, int y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };
	const auto clear = [&](int cx, int cy, int half, TileType type) {
		for (int y = cy - half; y <= cy + half; ++y)
			for (int x = cx - half; x <= cx + half; ++x) at(x, y) = type;
		};

	// Open the west tree border at the spawn row, this is the way back to the Highway.
	for (int y = spawnY - DoorHalf; y <= spawnY + DoorHalf; ++y) {
		for (int x = 0; x < Border; ++x) at(x, y) = TileType::Path;
	}

	// Keys: beside the main road, a third and two thirds of the way along it.
	const std::vector<Vector2>& road = layout.waypoints;
	const int n = static_cast<int>(road.size());

	for (int k = 0; k < KeyCount; ++k) {
		const Vector2& p = road[static_cast<size_t>(n * (k + 1) / (KeyCount + 2))];
		const int cx = static_cast<int>(p.x / cell);
		const int cy = static_cast<int>(p.y / cell) + (k % 2 == 0 ? -5 : 5);

		clear(cx, cy, 1, TileType::Path);   // never inside a tree
		keys.emplace_back(toPixels(cx, cy));
	}

	// Caged ally: halfway along the road, off to one side, with a clear ring around the cage.
	const Vector2& mid = road[static_cast<size_t>(n / 2)];
	const int cageX = static_cast<int>(mid.x / cell);
	const int cageY = static_cast<int>(mid.y / cell) + 6;

	clear(cageX, cageY, 2, TileType::Path);
	clear(cageX, cageY, 1, TileType::Cage);   // solid until freed, use TileType::Wall if Cage isn't blocking
	cages.emplace_back(cageX, cageY, toPixels(cageX, cageY));

	entryPoint = Vector2{ 1.0f * cell + cell * 0.5f, spawnY * cell + cell * 0.5f };
	exitPoint = layout.waypoints.back();

	map = Map(std::move(layout));   // last, nothing uses layout after this
}

std::vector<Key>& Forest::getKeys() { return keys; }
std::vector<Cage>& Forest::getCages() { return cages; }

void Forest::accept(GameVisitor& visitor)
{
	Room::accept(visitor);                                // zombies
	for (Key& key : keys) key.accept(visitor);
	for (Cage& cage : cages) cage.accept(visitor);
}

void Forest::renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const
{
	const float radiusSquared = radius * radius;

	const auto visible = [&](const Vector2& p) {
		const float dx = p.x - center.x, dy = p.y - center.y;
		return dx * dx + dy * dy <= radiusSquared;
		};

	for (const Key& key : keys) if (visible(key.getPosition())) key.render(renderer);
	for (const Cage& cage : cages) if (visible(cage.getPosition())) cage.render(renderer);
}