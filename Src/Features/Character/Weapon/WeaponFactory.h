#pragma once

#include "Engine/Core.h"
#include "Weapon.h"

enum class WeaponType { Gun, Sword, HeavyGun };

class WeaponFactory
{
public:
	static UniquePtr<Weapon> create(WeaponType type);
};