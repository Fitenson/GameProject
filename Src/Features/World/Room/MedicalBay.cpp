#include "MedicalBay.h"
#include "../Puzzle/MazeBuilder.h"
#include "../Map/Cell.h"
#include "../../Game/Visitor/GameVisitor.h"

namespace {
	constexpr MazeSpec Spec{ 360, 19, 4, 2, 0x3ED1CA1ull, 14, 3 };
}

MedicalBay::MedicalBay() : Room("MedicalBay", "Abandoned medical bay", false, false) {
	this->config = RoomConfig::create(7, Spec.seed, { .level = 7, .health = 2.8f, .speed = 1.3f, .damage = 2.2f });

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	MapLayout layout;
	const MazeResult maze = carveMaze(layout, Spec, true);

	const float half = maze.corridor * 0.5f - 0.5f;
	const auto centre = [&](int index) {
		return toPixels(maze.origin(Spec, index % Spec.cells) + half, maze.origin(Spec, index / Spec.cells) + half);
		};

	const float doorY = maze.origin(Spec, maze.row) + half;

	layout.spawn = centre(maze.row * Spec.cells);
	entryPoint = toPixels(1.0f, doorY);
	exitPoint = toPixels(static_cast<float>(Spec.size - 2), doorY);
	layout.waypoints = { layout.spawn, exitPoint };

	keys.emplace_back(centre(maze.farthest));   // adjust to your Key constructor

	// Caged ally in a far dead end. The cage is solid until it is freed.
	if (maze.cage >= 0) {
		const int cageX = maze.origin(Spec, maze.cage % Spec.cells) + maze.corridor / 2;
		const int cageY = maze.origin(Spec, maze.cage / Spec.cells) + maze.corridor / 2;

		for (int y = cageY - 1; y <= cageY + 1; ++y)
			for (int x = cageX - 1; x <= cageX + 1; ++x)
				layout.tiles[static_cast<size_t>(y) * Spec.size + x] = TileType::Cage;

		cages.emplace_back(cageX, cageY, toPixels(static_cast<float>(cageX), static_cast<float>(cageY)));
	}

	map = Map(std::move(layout));
}

std::vector<Key>& MedicalBay::getKeys() { return keys; }
std::vector<Cage>& MedicalBay::getCages() { return cages; }

void MedicalBay::accept(GameVisitor& visitor)
{
	Room::accept(visitor);
	for (Key& key : keys) key.accept(visitor);
	for (Cage& cage : cages) cage.accept(visitor);
}

void MedicalBay::renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const
{
	const float r2 = radius * radius;
	const auto near = [&](const Vector2& p) { const float dx = p.x - center.x, dy = p.y - center.y; return dx * dx + dy * dy <= r2; };

	for (const Key& key : keys) if (near(key.getPosition())) key.render(renderer);
	for (const Cage& cage : cages) if (near(cage.getPosition())) cage.render(renderer);
}