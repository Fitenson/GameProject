#pragma once
#include "Room.h"

class HospitalLobby : public Room {
public:
	HospitalLobby();

	const Vector2& getOfficeExit() const;
	const Vector2& getMedicalBayExit() const;
	const Vector2& getParkingLotExit() const;

	const Vector2& getOfficeEntry() const;
	const Vector2& getMedicalEntry() const;
	const Vector2& getParkingLotEntry() const;

private:
	Vector2 officeExit{}, medicalBayExit{}, parkingLotExit{};
	Vector2 officeEntry{}, medicalBayEntry{}, parkingLotEntry{};
};