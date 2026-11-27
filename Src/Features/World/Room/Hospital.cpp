#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "Hospital.h"
#include "../Map/Cell.h"
#include "../Map/MapGenerator.h"

namespace {
	constexpr int HospitalDepth = 4;     // map size = 128 + 32 * (depth - 1), always a multiple of 8
	constexpr int Forest = 3;            // tree border
	constexpr int DoorHalf = 3;          // road and spine corridor are 7 cells wide
	constexpr int WallThickness = 2;
	constexpr int RoomDepth = 12;        // rooms along the outside of the building
	constexpr int Corridor = 5;          // ring corridor around the courtyards
	constexpr int RoomWidth = 9;         // one room every 9 cells, door in the middle
	constexpr int Band = WallThickness + RoomDepth;   // first corridor cell, counted from the outer wall
	constexpr int Inner = Band + Corridor;            // courtyard wall
	constexpr int SpineRoomEnd = 4 + RoomDepth - 1;   // rooms beside the central spine end here
	constexpr int ForestDensity = 18;
}

Hospital::Hospital() : Room("Hospital", "Abandoned hospital", true, false) {
	this->config = RoomConfig::create(HospitalDepth, 0x4057174ull, { .level = 4, .health = 1.9f, .speed = 1.15f, .damage = 1.6f });

	const int W = config.getMapCells();
	const int H = W;
	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };

	// The building grows with the map, the parking lot stays at the south.
	const int left = W / 8, right = W - 1 - W / 8;
	const int top = W / 10, bottom = W - 1 - W / 4;
	const int bw = right - left + 1;
	const int bh = bottom - top + 1;
	const int midX = left + bw / 2;

	MapLayout layout;
	layout.cellsX = W;
	layout.cellsY = H;
	layout.tiles.assign(static_cast<size_t>(W) * H, TileType::Grass);

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * W + x]; };

	// Everything inside the building footprint.
	const auto buildingTile = [&](int x, int y, uint32_t hash) -> TileType {
		const int lx = x - left, ly = y - top;
		const int dTop = ly, dBottom = bh - 1 - ly, dLeft = lx, dRight = bw - 1 - lx;
		const int d = std::min({ dTop, dBottom, dLeft, dRight });          // distance from the outer wall
		const bool horizontal = std::min(dTop, dBottom) <= std::min(dLeft, dRight);
		const int along = horizontal ? lx : ly;                            // position along the wall we are next to
		const int length = horizontal ? bw : bh;
		const bool corner = along < Band || along >= length - Band;
		const int dxm = std::abs(lx - bw / 2);                             // distance from the central spine
		const int r = along % RoomWidth;
		const bool collapsed = (hash >> 8) % 100 < 4;                      // broken wall piece

		// Outer wall: the front door at the south, a few collapsed sections.
		if (d < WallThickness) {
			if (dBottom < WallThickness && dxm <= DoorHalf) return TileType::Path;
			const bool breach = !corner && hashCell(along, horizontal ? 7 : 13) % 100 < 3;
			return breach ? TileType::Path : TileType::Wall;
		}

		// Rooms around the outside, with the spine corridor cutting through the north and south bands.
		if (d < Band) {
			if (horizontal && dxm <= DoorHalf) return TileType::Path;

			if (d == Band - 1) {                                           // wall facing the corridor, a door per room
				return ((r >= 3 && r <= 5) || collapsed) ? TileType::Path : TileType::Wall;
			}
			if (!corner && r == 0) return collapsed ? TileType::Path : TileType::Wall;   // wall between rooms

			const bool doorLane = r >= 2 && r <= 6;
			if (!doorLane && (hash >> 12) % 100 < 5) return TileType::Rock;              // beds, overturned equipment
			return TileType::Path;
		}

		// Ring corridor. The middle row is never blocked.
		if (d < Inner) {
			const bool middle = d == Band + Corridor / 2;
			if (!middle && d != Band && d != Inner - 1 && dxm > DoorHalf + 2 && (hash >> 12) % 100 < 2) return TileType::Rock;
			return TileType::Path;
		}

		// Central spine from the front door to the north end.
		if (dxm <= DoorHalf) return TileType::Path;

		// Rooms beside the spine.
		if (dxm <= SpineRoomEnd) {
			const int sr = ly % RoomWidth;
			if (d == Inner) return TileType::Wall;
			if (dxm == 4) return ((sr >= 3 && sr <= 5) || collapsed) ? TileType::Path : TileType::Wall;
			if (dxm == SpineRoomEnd) return collapsed ? TileType::Path : TileType::Wall;
			if (sr == 0) return collapsed ? TileType::Path : TileType::Wall;
			if (!(sr >= 2 && sr <= 6) && (hash >> 12) % 100 < 5) return TileType::Rock;
			return TileType::Path;
		}

		// Courtyards: wall with doors to the ring corridor, overgrown garden inside.
		if (d == Inner) {
			const int cr = along % 24;
			return ((cr >= 10 && cr <= 12) || collapsed) ? TileType::Path : TileType::Wall;
		}
		if (d <= Inner + 2 || dxm <= SpineRoomEnd + 3) return TileType::Path;            // walkway around the garden
		if ((hash >> 16) % 100 < 10) return TileType::Tree;
		if ((hash >> 16) % 100 < 12) return TileType::Rock;
		return TileType::Grass;
		};

	for (int y = 0; y < H; ++y) {
		for (int x = 0; x < W; ++x) {
			const uint32_t hash = hashCell(x, y);
			const int edge = std::min({ x, y, W - 1 - x, H - 1 - y });
			const int dx0 = std::abs(x - midX);

			const bool inBuilding = x >= left && x <= right && y >= top && y <= bottom;
			const bool nearBuilding = x >= left - 3 && x <= right + 3 && y >= top - 3 && y <= bottom + 3;

			TileType type = TileType::Grass;

			if (edge < Forest) {
				type = (y > bottom && dx0 <= DoorHalf) ? TileType::Path : TileType::Tree;   // road leaves through the border
			}
			else if (inBuilding) {
				type = buildingTile(x, y, hash);
			}
			else if (y > bottom && dx0 <= DoorHalf) {
				type = TileType::Path;                                                      // road to the front door
			}
			else if (y > bottom && x >= left - 6 && x <= right + 6) {
				// Parking lot with a clear central drive.
				type = TileType::Path;
				const int py = y - bottom;
				if (dx0 > 6 && py > 6 && py % 9 == 4 && x % 6 < 2 && (hash >> 12) % 100 < 65) type = TileType::Rock;   // abandoned cars
				if (py >= 2 && py <= 3 && dx0 == 6) type = TileType::Wall;                                              // ambulance canopy pillars
				if (py >= 1 && py <= 2 && dx0 == DoorHalf + 1) type = TileType::Wall;   // door frame posts
			}
			else if (nearBuilding) {
				type = TileType::Grass;                                                     // clear ground around the walls
			}
			else if ((hash >> 16) % 100 < ForestDensity) {
				type = ((hash >> 4) % 100 < 20) ? TileType::Rock : TileType::Tree;
			}

			at(x, y) = type;
		}
	}

	layout.spawn = toPixels(static_cast<float>(midX), static_cast<float>(bottom + 14));   // parking lot
	entryPoint = toPixels(static_cast<float>(midX), static_cast<float>(H - 2));           // road end -> Highway
	exitPoint = toPixels(static_cast<float>(midX), static_cast<float>(bottom - 1));       // front door -> HospitalLobby
	layout.waypoints = { layout.spawn, exitPoint };

	map = Map(std::move(layout));
}