#include <algorithm>
#include <cmath>
#include "Entrance.h"
#include "../Map/Cell.h"

namespace {
	constexpr int W = 96;
	constexpr int H = 72;
	constexpr int Forest = 3;           // tree border
	constexpr int Margin = 10;
	constexpr int WallThickness = 2;
	constexpr int DoorHalf = 3;         // doorway and road are 7 cells wide
	constexpr int LaneHalf = 4;
	constexpr float PlazaRadius = 7.0f;
	constexpr int ForestDensity = 18;
}

Entrance::Entrance(): Room("Entrance", "Starting point", false, true) {
	this->config = RoomConfig::create(1, 0xE17A4CE2024ull, {.level = 1, .health = 1.0f, .speed = 1.0f, .damage = 1.0f});

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	MapLayout layout;
	layout.cellsX = W;
	layout.cellsY = H;
	layout.tiles.assign(static_cast<size_t>(W) * H, TileType::Grass);

	const int left = Margin, right = W - 1 - Margin;
	const int top = Margin, bottom = H - 1 - Margin;
	const int midY = H / 2;
	const float midX = W * 0.5f;

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * W + x]; };

	for (int y = 0; y < H; ++y) {
		for (int x = 0; x < W; ++x) {
			const uint32_t hash = hashCell(x, y);
			const int edge = std::min({ x, y, W - 1 - x, H - 1 - y });
			const bool insideYard = x >= left && x <= right && y >= top && y <= bottom;
			const bool onWall = insideYard &&
				(x < left + WallThickness || x > right - WallThickness ||
					y < top + WallThickness || y > bottom - WallThickness);
			const bool inDoorway = std::abs(y - midY) <= DoorHalf;
			const bool inLane = std::abs(y - midY) <= LaneHalf && x >= left;   // spawn to exit, always clear

			TileType type = TileType::Grass;

			if (edge < Forest) {
				// Open the tree border at the end of the road so the exit isn't boxed in.
				type = (x > right && inLane) ? TileType::Path : TileType::Tree;
			}
			else if (onWall) {
				type = (x > right - WallThickness && inDoorway) ? TileType::Path : TileType::Wall;
			}
			else if (insideYard) {
				type = TileType::Path;
				const float d = std::hypot(static_cast<float>(x) - midX, static_cast<float>(y - midY));
				if (!inLane && d > PlazaRadius && x > left + 8 && (hash >> 12) % 100 < 2) type = TileType::Rock;
			}
			else if (x > right && inLane) {
				type = TileType::Path;                                      // the road leaves the room
			}
			else if ((hash >> 16) % 100 < ForestDensity) {
				type = ((hash >> 4) % 100 < 15) ? TileType::Rock : TileType::Tree;
			}

			at(x, y) = type;
		}
	}

	// Four rocks mark the corners of the plaza (outside the lane, so they never block it).
	for (int dx : { -5, 5 }) {
		for (int dy : { -5, 5 }) at(static_cast<int>(midX) + dx, midY + dy) = TileType::Rock;
	}

	// The player starts at the west end of the courtyard, and the road leads east.
	layout.spawn = toPixels(static_cast<float>(left + 6), static_cast<float>(midY));
	exitPoint = toPixels(static_cast<float>(W - Forest - 3), static_cast<float>(midY));
	layout.waypoints = { layout.spawn, toPixels(midX, static_cast<float>(midY)), exitPoint };

	map = Map(std::move(layout));
}