#include <algorithm>
#include <cmath>
#include <string>
#include "ZombieKing.h"
#include "../Game/Visitor/GameVisitor.h"

ZombieKing::ZombieKing(const Vector2& position) : Zombie(position)
{
	applyLevel(1, 1.0f, 1.0f, 1.0f);
}

bool ZombieKing::isEnraged() const
{
	return !isDead() && getHp() <= getMaxHp() * EnrageRatio;
}

float ZombieKing::getDamage() const
{
	return Zombie::getDamage() * (isEnraged() ? EnrageDamageBoost : 1.0f);
}

float ZombieKing::getSpeed() const
{
	return Zombie::getSpeed() * (isEnraged() ? EnrageSpeedBoost : 1.0f);
}

float ZombieKing::getRadius() const { return KingRadius; }
float ZombieKing::getHitRadius() const { return KingRadius; }

float ZombieKing::getAttackReach() const { return Zombie::getAttackReach() * 1.5f; }
float ZombieKing::getAttackCooldown() const { return Zombie::getAttackCooldown() * 1.2f; }   // heavy, slower swings
float ZombieKing::getAttackWindup() const { return Zombie::getAttackWindup() * 1.4f; }       // easier to dodge

void ZombieKing::accept(GameVisitor& visitor) { visitor.visit(*this); }

void ZombieKing::applyLevel(int level, float healthScale, float speedScale, float damageScale)
{
	Zombie::applyLevel(level, healthScale * HealthMultiplier, speedScale * SpeedMultiplier, damageScale * DamageMultiplier);
}

void ZombieKing::render(Engine::Graphics::Renderer& renderer) const
{
	// The normal zombie draws the death animation.
	if (isDead()) {
		Zombie::render(renderer);
		return;
	}

	const Vector2 position = getPosition();
	const float radius = KingRadius;
	const bool enraged = isEnraged();

	const Color body = isStunned() ? Color{ 200, 200, 90, 255 }
		: enraged ? Color{ 170, 50, 50, 255 }
	: Color{ 95, 120, 70, 255 };
	const Color dark{ static_cast<unsigned char>(body.r * 0.7f), static_cast<unsigned char>(body.g * 0.7f), static_cast<unsigned char>(body.b * 0.7f), 255 };

	// Aura
	const float pulse = std::sin(static_cast<float>(GetTime()) * (enraged ? 9.0f : 3.0f));
	renderer.drawCircle(position, radius + 8.0f + pulse * 2.0f, Color{ enraged ? static_cast<unsigned char>(220) : static_cast<unsigned char>(120), 40, 40, 60 });

	// Local axes
	const float facing = getFacing();
	const float c = std::cos(facing), s = std::sin(facing);
	const auto at = [&](float forward, float side) {
		return Vector2{ position.x + c * forward - s * side, position.y + s * forward + c * side };
		};

	// Arms
	const float sway = std::sin(getWalkClock());
	const float shoulder = radius * 0.75f;
	const float leftReach = radius * (1.4f + 0.2f * sway);
	const float rightReach = radius * (1.4f - 0.2f * sway);

	renderer.drawLine(at(0.0f, -shoulder), at(leftReach, -shoulder), 9.0f, dark);
	renderer.drawLine(at(0.0f, shoulder), at(rightReach, shoulder), 9.0f, dark);
	renderer.drawCircle(at(leftReach, -shoulder), 6.0f, body);
	renderer.drawCircle(at(rightReach, shoulder), 6.0f, body);

	// Torso and head
	renderer.drawCircle(position, radius, dark);
	renderer.drawCircleOutline(position, radius, BLACK);

	const Vector2 head = at(radius * 0.15f, 0.0f);
	renderer.drawCircle(head, radius * 0.58f, body);
	renderer.drawCircleOutline(head, radius * 0.58f, BLACK);

	// Eyes
	renderer.drawCircle(at(radius * 0.55f, -radius * 0.22f), 3.0f, Color{ 255, 60, 40, 255 });
	renderer.drawCircle(at(radius * 0.55f, radius * 0.22f), 3.0f, Color{ 255, 60, 40, 255 });

	// Crown on the head
	const Color gold{ 245, 200, 60, 255 };
	renderer.drawLine(at(radius * 0.05f, -radius * 0.4f), at(radius * 0.05f, radius * 0.4f), 3.0f, gold);
	for (int i = -1; i <= 1; ++i) {
		renderer.drawCircle(at(radius * 0.05f, i * radius * 0.35f), 3.0f, gold);
	}

	// Display health bar
	constexpr float barWidth = 70.0f;
	constexpr float barHeight = 8.0f;
	const float ratio = std::clamp(getHp() / getMaxHp(), 0.0f, 1.0f);
	const Rectangle back{ position.x - barWidth * 0.5f, position.y - radius - 20.0f, barWidth, barHeight };

	renderer.drawRectangle(back, Color{ 20, 20, 20, 220 });
	renderer.drawRectangle(Rectangle{ back.x, back.y, back.width * ratio, back.height },
		enraged ? Color{ 230, 60, 50, 255 } : Color{ 200, 80, 80, 255 });
	renderer.drawRectangleOutline(back, 1.5f, BLACK);
	renderer.drawText("ZOMBIE KING  Lv " + std::to_string(getLevel()), Vector2{ back.x - 4.0f, back.y - 14.0f }, 11, WHITE);
}