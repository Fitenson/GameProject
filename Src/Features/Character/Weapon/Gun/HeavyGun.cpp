#include "HeavyGun.h"
#include "./Attachment/HeavyReceiver.h"
#include "./Attachment/HeavyBarrel.h"
#include "../../../Game/Visitor/GameVisitor.h"

HeavyGun::HeavyGun() : Gun("Heavy Gun", 0.6f, 3.0f) {}

void HeavyGun::accept(GameVisitor& visitor) {
	visitor.visit(*this);
}