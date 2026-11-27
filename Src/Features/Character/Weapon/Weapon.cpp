#include <algorithm>
#include <cmath>
#include "Weapon.h"
#include "../../Game/Visitor/GameVisitor.h"

Weapon::Weapon(const std::string& name, float cooldown, float damageMultiplier, bool automatic)
	: name(name), cooldown(cooldown), damageMultiplier(damageMultiplier), automatic(automatic) {}

const std::string& Weapon::getName() const { return name; }

bool Weapon::isFiring() const { return firingTimer > 0.0f; }

float Weapon::getMovementMultiplier() const { return isFiring() ? movementMultiplier : 1.0f; }

AmmoInfo Weapon::getAmmoInfo() const { return {}; }

HandPose Weapon::getHandPose(const Vector2& origin, const Vector2& direction) const
{
	HandPose pose;
	pose.hasRight = true;
	pose.right = Vector2{ origin.x + direction.x * 14.0f - direction.y * 3.0f, origin.y + direction.y * 14.0f + direction.x * 3.0f };
	return pose;
}

int Weapon::getLevel() const { return level; }
void Weapon::setLevel(int level) { this->level = level; }
bool Weapon::isLevelMax() const { return level >= MaxLevel; }

float Weapon::getDamageMultiplier() const { return damageMultiplier; }
void Weapon::setDamageMultiplier(float damageMultiplier) { this->damageMultiplier = damageMultiplier; }

float Weapon::getCooldown() const { return cooldown; }
void Weapon::setCooldown(float cooldown) { this->cooldown = cooldown; }

float Weapon::getCooldownLeft() const { return cooldownLeft; }
void Weapon::setCooldownLeft(float cooldownLeft) { this->cooldownLeft = cooldownLeft; }

float Weapon::getFiringTimer() const { return firingTimer; }
void Weapon::setFiringTimer(float firingTimer) { this->firingTimer = firingTimer; }

void Weapon::accept(GameVisitor& visitor) {
	visitor.visit(*this);
}

std::string Weapon::getAttachmentName(const Attachment& attachment)
{
	return std::visit(
		[](const auto& value) -> std::string
		{
			return attachmentName(value);
		},
		attachment.attachment
	);
}

int Weapon::getUpgradeCost() const { return 40 * level; }

void Weapon::setMovementMultiplier(float multiplier) { movementMultiplier = multiplier; }