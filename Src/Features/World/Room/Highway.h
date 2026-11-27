#pragma once
#include "Room.h"

class Highway : public Room {
public:
	Highway();

	const Vector2& getForestExit() const;      // south door
	const Vector2& getHospitalExit() const;    // west door

	const Vector2& getEntranceArrival() const;
	const Vector2& getForestArrival() const;
	const Vector2& getHospitalArrival() const;

private:
	Vector2 forestExit{};
	Vector2 hospitalExit{};
	Vector2 entranceArrival{};
	Vector2 forestArrival{};
	Vector2 hospitalArrival{};
};