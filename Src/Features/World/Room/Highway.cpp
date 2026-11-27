#include <algorithm>
#include <cmath>
#include "Highway.h"
#include "../Map/Cell.h"
#include "../Map/MapGenerator.h"

namespace {
	constexpr int W = 96;
	constexpr int H = 96;
	constexpr int Border = 3;           // tree border
	constexpr int HighwayHalf = 6;      // the highway is 13 cells wide, west to east
	constexpr int DoorHalf = 3;         // the north-south road is 7 cells wide
	constexpr int Verge = 2;            // grass shoulder beside the roads, no trees
	constexpr int ForestDensity = 22;
}

Highway::Highway() : Room("Highway", "Abandoned highway", false, false) {
	this->config = RoomConfig::create(2, 0x11B2A27ull, { .level = 2, .health = 1.3f, .speed = 1.05f, .damage = 1.2f });

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	const int midY = H / 2;
	const int doorX = ((W / 2) / 20) * 20 + 1;   // x = 41, the north-south road

	MapLayout layout;
	layout.cellsX = W;
	layout.cellsY = H;
	layout.tiles.assign(static_cast<size_t>(W) * H, TileType::Grass);

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * W + x]; };

	for (int y = 0; y < H; ++y) {
		for (int x = 0; x < W; ++x) {
			const uint32_t hash = hashCell(x, y);
			const int edge = std::min({ x, y, W - 1 - x, H - 1 - y });

			const int dy = std::abs(y - midY);
			const int dx = std::abs(x - doorX);

			const bool onHighway = dy <= HighwayHalf && x < W - 1 - Border - 4;   // ends before the east border
			const bool onCrossRoad = dx <= DoorHalf;
			const bool onRoad = onHighway || onCrossRoad;

			// Distance from the road edge (<= 0 means on the road).
			const int outsideY = dy - HighwayHalf;
			const int outsideX = dx - DoorHalf;
			const int outside = std::min(outsideY, outsideX);

			TileType type = TileType::Grass;

			if (edge < Border) {
				// Tree border, opened where a road leaves the map.
				const bool westDoor = x < Border && dy <= HighwayHalf;
				const bool northSouthDoor = (y < Border || y > H - 1 - Border) && onCrossRoad;
				type = (westDoor || northSouthDoor) ? TileType::Path : TileType::Tree;
			}
			else if (onRoad) {
				type = TileType::Path;

				// Wrecked cars on the highway, never on the cross road, never in the middle lanes.
				const bool nearCross = dx <= DoorHalf + 2;
				if (onHighway && !nearCross && dy >= 2 && x > 18 && (hash >> 12) % 100 < 3) type = TileType::Rock;
			}
			else if (dy == HighwayHalf + 1 && x < W - 1 - Border - 4 && (x % 10) < 7) {
				type = TileType::Wall;       // guardrail, with a 3-cell gap every 10 cells
			}
			else if (outside <= Verge) {
				type = TileType::Grass;      // clear shoulder, so the roads never get blocked
			}
			else if ((hash >> 16) % 100 < ForestDensity) {
				type = ((hash >> 4) % 100 < 20) ? TileType::Rock : TileType::Tree;
			}

			at(x, y) = type;
		}
	}

	// A dead end at the east: a pile of wrecks across the highway.
	for (int y = midY - HighwayHalf; y <= midY + HighwayHalf; ++y) {
		for (int x = W - 1 - Border - 4; x < W - 1 - Border; ++x) at(x, y) = TileType::Rock;
	}

	layout.spawn = toPixels(14.0f, static_cast<float>(midY));
	layout.waypoints = { toPixels(4.0f, static_cast<float>(midY)), toPixels(static_cast<float>(doorX), static_cast<float>(midY)), toPixels(static_cast<float>(W - 12), static_cast<float>(midY)) };

	const float doorPx = doorX * cell + cell * 0.5f;

	entryPoint = Vector2{ 1.0f * cell + cell * 0.5f, midY * cell + cell * 0.5f };   // west end -> back to Entrance
	forestExit = Vector2{ doorPx, (H - 2) * cell + cell * 0.5f };                   // south door -> Forest
	hospitalExit = Vector2{ doorPx, 1.0f * cell + cell * 0.5f };                      // north door -> Hospital (later)
	exitPoint = hospitalExit;

	entranceArrival = layout.spawn;                                                   // x = 14, west part of the highway
	forestArrival = Vector2{ doorPx, forestExit.y - 6.0f * cell };
	hospitalArrival = Vector2{ doorPx, hospitalExit.y + 6.0f * cell };

	map = Map(std::move(layout));
}

const Vector2& Highway::getForestExit() const { return forestExit; }
const Vector2& Highway::getHospitalExit() const { return hospitalExit; }
const Vector2& Highway::getEntranceArrival() const { return entranceArrival; }
const Vector2& Highway::getForestArrival() const { return forestArrival; }
const Vector2& Highway::getHospitalArrival() const { return hospitalArrival; }