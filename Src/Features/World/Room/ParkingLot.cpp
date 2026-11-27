#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "ParkingLot.h"
#include "../Map/Cell.h"
#include "../Map/MapGenerator.h"
#include "../../Monster/ZombieKing.h"

ParkingLot::ParkingLot() : Room("ParkingLot", "Underground parking garage", true, false) {
	this->config = RoomConfig::create(8, 0x9A8C1075ull, { .level = 8, .health = 2.8f, .speed = 1.3f, .damage = 2.4f });

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	const int midY = Height / 2;

	MapLayout layout;
	layout.cellsX = Width;
	layout.cellsY = Height;
	layout.tiles.assign(static_cast<size_t>(Width) * Height, TileType::Wall);   // solid concrete until carved

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * Width + x]; };

	for (int y = 0; y < Height; ++y) {
		for (int x = 0; x < Width; ++x) {
			const int dy = std::abs(y - midY);
			const bool mainLane = dy <= MainHalf;

			if (mainLane && x < Wall) {
				at(x, y) = TileType::Path;
				continue;
			}

			const bool inside = x >= Wall && x <= Width - 1 - Wall && dy <= MaxDy;
			if (!inside) continue;   // stays Wall

			const uint32_t hash = hashCell(x, y);

			const bool sideLane = (dy >= 10 && dy <= 13) || (dy >= 20 && dy <= MaxDy);
			const bool crossLane = (x % CrossSpacing) >= 10 && (x % CrossSpacing) <= 13;
			const bool stallRow = (dy >= 4 && dy <= 9) || (dy >= 14 && dy <= 19);

			TileType type = TileType::Path;   // concrete floor

			if (mainLane || sideLane || crossLane) {
				type = TileType::Path;
			}
			else if (stallRow) {
				if (x % StallWidth == 0) {
					type = TileType::Wall;
				}
				else if (x % StallWidth == 3 && (dy == 6 || dy == 16) && (hash >> 12) % 100 < 65) {
					type = TileType::Rock;
				}
			}

			at(x, y) = type;
		}
	}

	// The player comes in at the west side. There is no other exit, this is the last room.
	layout.spawn = toPixels(12.0f, static_cast<float>(midY));
	entryPoint = toPixels(1.0f, static_cast<float>(midY));
	exitPoint = toPixels(static_cast<float>(Width - 6), static_cast<float>(midY));
	layout.waypoints = { layout.spawn, toPixels(Width * 0.5f, static_cast<float>(midY)), exitPoint };

	UniquePtr<ZombieKing> king = makeUnique<ZombieKing>(toPixels(static_cast<float>(Width - 14), static_cast<float>(midY)));
	const EnemyScale& scale = config.getEnemyScale();
	king->applyLevel(scale.level, scale.health, scale.speed, scale.damage);
	enemies.push_back(std::move(king));

	map = Map(std::move(layout));
}

const Vector2& ParkingLot::getEntryPoint() const { return entryPoint; }