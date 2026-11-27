#pragma once
#include "Room.h"

class ParkingLot : public Room {
public:
	ParkingLot();

	const Vector2& getEntryPoint() const;

private:
	Vector2 entryPoint{};

	static constexpr int Width = 96;
	static constexpr int Height = 56;
	static constexpr int Wall = 4;
	static constexpr int MainHalf = 3;
	static constexpr int MaxDy = 24;
	static constexpr int StallWidth = 6;
	static constexpr int CrossSpacing = 24;
};