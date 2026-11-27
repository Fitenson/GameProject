#include "Engine/Graphics.h"
#include "Soldier.h"
#include "../../Game/Visitor/GameVisitor.h"

Soldier::Soldier() {
	this->role = "Soldier";
	this->stats = {
		.hp = 150,
		.maxHp = 150,
		.damage = 20,
		.armor = 20,
		.movementSpeed = 200,
		.attackSpeed = 1
	};
}

std::string Soldier::getAbilityName() const { return "Overdrive"; }

void Soldier::accept(GameVisitor& visitor) {
	visitor.visit(*this);
}