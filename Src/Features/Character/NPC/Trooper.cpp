#include "Trooper.h"

Trooper::Trooper() {
	this->role = "Trooper";
	this->stats = {
		.hp = 120,
		.maxHp = 120,
		.damage = 15,
		.armor = 15,
		.movementSpeed = 195,
		.attackSpeed = 1
	};
}