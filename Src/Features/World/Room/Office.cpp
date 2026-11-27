#include <vector>
#include "Office.h"
#include "../Puzzle/MazeBuilder.h"
#include "../Map/Cell.h"
#include "../../Game/Visitor/GameVisitor.h"

namespace {
	constexpr MazeSpec Spec{ 280, 14, 4, 2, 0x0FF1CE5ull, 6, 3 };
}

Office::Office() : Room("Office", "Abandoned office", false, false) {
	this->config = RoomConfig::create(6, Spec.seed, { .level = 6, .health = 2.5f, .speed = 1.25f, .damage = 2.0f });

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	MapLayout layout;
	const MazeResult maze = carveMaze(layout, Spec, false);

	const int size = Spec.size;
	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * size + x]; };

	// The maze rock becomes desks
	std::vector<std::pair<int, int>> desks;
	for (int y = 0; y < size; ++y)
		for (int x = 0; x < size; ++x)
			if (at(x, y) == TileType::Rock) desks.emplace_back(x, y);

	for (const auto& desk : desks) {
		at(desk.first, desk.second) = TileType::Wall;
		if (desk.first + 1 < size && at(desk.first + 1, desk.second) == TileType::Path) at(desk.first + 1, desk.second) = TileType::Wall;
	}

	// Every walkable tile becomes office floor, including the two doors.
	for (TileType& tile : layout.tiles)
		if (tile == TileType::Path) tile = TileType::Floor;

	const float half = maze.corridor * 0.5f - 0.5f;
	const auto centre = [&](int index) {
		return toPixels(maze.origin(Spec, index % Spec.cells) + half, maze.origin(Spec, index / Spec.cells) + half);
		};

	const float doorY = maze.origin(Spec, maze.row) + half;

	layout.spawn = centre(maze.row * Spec.cells);                       // first cell, 8 cells from the west door
	entryPoint = toPixels(1.0f, doorY);                                 // west door
	exitPoint = toPixels(static_cast<float>(Spec.size - 2), doorY);     // east door
	layout.waypoints = { layout.spawn, exitPoint };

	// The key waits at the farthest dead end.
	keys.emplace_back(centre(maze.farthest));

	map = Map(std::move(layout));   // last
}

std::vector<Key>& Office::getKeys() { return keys; }

void Office::accept(GameVisitor& visitor)
{
	Room::accept(visitor);
	for (Key& key : keys) key.accept(visitor);
}

void Office::renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const
{
	for (const Key& key : keys) {
		const float dx = key.getPosition().x - center.x, dy = key.getPosition().y - center.y;
		if (dx * dx + dy * dy <= radius * radius) key.render(renderer);
	}
}