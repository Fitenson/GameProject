#pragma once
#include "Gun.h"

class GameVisitor;

class HeavyGun : public Gun {
public:
	HeavyGun();

	void accept(GameVisitor& visitor) override;
};