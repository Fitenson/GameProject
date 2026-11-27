#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include "HospitalLobby.h"
#include "../Map/Cell.h"
#include "../Map/MapGenerator.h"

namespace {
	constexpr int W = 96;     // indoor room, multiples of 8
	constexpr int H = 112;
}

HospitalLobby::HospitalLobby() : Room("HospitalLobby", "Abandoned hospital lobby", false, false) {
	this->config = RoomConfig::create(5, 0x10BB7ull, { .level = 5, .health = 2.2f, .speed = 1.2f, .damage = 1.8f });

	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](float x, float y) { return Vector2{ x * cell + cell * 0.5f, y * cell + cell * 0.5f }; };
	const float cx = W * 0.5f - 0.5f;   // centre line of the building, between cells 47 and 48

	MapLayout layout;
	layout.cellsX = W;
	layout.cellsY = H;
	layout.tiles.assign(static_cast<size_t>(W) * H, TileType::Wall);   // solid until carved

	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * W + x]; };
	const auto fill = [&](int x0, int y0, int x1, int y1, TileType type) {
		for (int y = y0; y <= y1; ++y)
			for (int x = x0; x <= x1; ++x) at(x, y) = type;
		};

	// ---- Rooms and halls (carved as Path first, converted to Floor at the end)
	fill(44, 100, 51, 109, TileType::Path);   // vestibule, the south door to the ParkingLot
	fill(20, 56, 75, 99, TileType::Path);     // reception atrium
	fill(44, 47, 51, 55, TileType::Path);     // passage north
	fill(8, 38, 87, 46, TileType::Path);      // concourse
	fill(40, 10, 55, 37, TileType::Path);     // elevator hall, the way back to the Hospital

	// West and east doorways from the concourse to the outer walls.
	fill(1, 40, 7, 44, TileType::Path);       // -> Office
	fill(88, 40, 94, 44, TileType::Path);     // -> MedicalBay

	// Side rooms beside the atrium, four on each side, each with a doorway.
	for (int k = 0; k < 4; ++k) {
		const int y0 = 58 + k * 10;
		fill(6, y0, 17, y0 + 7, TileType::Path);
		fill(78, y0, 89, y0 + 7, TileType::Path);
		fill(18, y0 + 2, 19, y0 + 4, TileType::Path);
		fill(76, y0 + 2, 77, y0 + 4, TileType::Path);
	}

	// Clinics north of the concourse, with a doorway onto it. The middle is the elevator hall.
	for (int k = 0; k < 8; ++k) {
		if (k == 3 || k == 4) continue;
		const int x0 = 8 + k * 10;
		fill(x0, 18, x0 + 8, 35, TileType::Path);
		fill(x0 + 3, 36, x0 + 5, 37, TileType::Path);
	}

	// ---- Furniture
	fill(41, 10, 43, 13, TileType::Wall);     // elevator shafts
	fill(52, 10, 54, 13, TileType::Wall);

	for (int x : { 26, 33, 61, 68 }) {        // pillars, 2x2, none in the central aisle
		for (int y : { 62, 72, 82, 92 }) fill(x, y, x + 1, y + 1, TileType::Wall);
	}

	fill(40, 74, 55, 74, TileType::Wall);     // reception desk, open to the south
	fill(40, 74, 40, 79, TileType::Wall);
	fill(55, 74, 55, 79, TileType::Wall);

	for (int y : { 66, 78, 88 }) {            // waiting chairs, solid blocks so they sit on the floor
		for (int x = 22; x <= 30; x += 2) { at(x, y) = TileType::Wall; at(x + 42, y) = TileType::Wall; }
	}

	// ---- Abandoned debris (crates and overturned equipment), never in the central aisle or in doorways
	for (int y = 0; y < H; ++y) {
		for (int x = 0; x < W; ++x) {
			if (at(x, y) != TileType::Path) continue;
			const uint32_t hash = hashCell(x, y);
			const int roll = static_cast<int>((hash >> 12) % 100);

			const bool atrium = x >= 20 && x <= 75 && y >= 56 && y <= 99 && (x < 43 || x > 52);
			const bool clinic = y >= 18 && y <= 35 && (x - 8) % 10 != 9 && ((x - 8) % 10 < 2 || (x - 8) % 10 > 6);
			const bool concourse = x >= 8 && x <= 87 && y >= 38 && y <= 46 && y != 42;   // doorways stay clear
			const bool sideRoom = y >= 58 && y <= 97 && ((x >= 6 && x <= 17) || (x >= 78 && x <= 89)) &&
				((y - 58) % 10 < 1 || (y - 58) % 10 > 5);

			if ((atrium && roll < 2) || (clinic && roll < 5) || (concourse && roll < 2) || (sideRoom && roll < 6)) {
				at(x, y) = TileType::Wall;
			}
		}
	}

	// ---- Indoor floor: every walkable tile becomes tiled floor.
	for (TileType& tile : layout.tiles)
		if (tile == TileType::Path) tile = TileType::Floor;

	// ---- Entry and exits
	layout.spawn = toPixels(cx, 30.0f);                  // elevator hall, 18 cells from the north trigger
	entryPoint = toPixels(cx, 12.0f);                    // north end -> back to the Hospital

	officeExit = toPixels(2.0f, 42.0f);                    // -> Office
	medicalBayExit = toPixels(static_cast<float>(W - 3), 42.0f);   // -> MedicalBay
	parkingLotExit = toPixels(cx, 108.0f);                    // -> ParkingLot
	exitPoint = parkingLotExit;

	officeEntry = toPixels(10.0f, 42.0f);                // 8 cells inside each door
	medicalBayEntry = toPixels(static_cast<float>(W - 11), 42.0f);
	parkingLotEntry = toPixels(cx, 98.0f);

	layout.waypoints = { layout.spawn, toPixels(cx, 42.0f), parkingLotExit };

	map = Map(std::move(layout));   // last, nothing uses layout after this
}

const Vector2& HospitalLobby::getOfficeExit() const { return officeExit; }
const Vector2& HospitalLobby::getMedicalBayExit() const { return medicalBayExit; }
const Vector2& HospitalLobby::getParkingLotExit() const { return parkingLotExit; }
const Vector2& HospitalLobby::getOfficeEntry() const { return officeEntry; }
const Vector2& HospitalLobby::getMedicalEntry() const { return medicalBayEntry; }
const Vector2& HospitalLobby::getParkingLotEntry() const { return parkingLotEntry; }