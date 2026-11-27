#pragma once
#include "Zombie.h"

// A large boss zombie: more health, damage and reach, slower attacks, and it enrages at low health.
class ZombieKing : public Zombie {
public:
	explicit ZombieKing(const Vector2& position = Vector2{ 0.0f, 0.0f });

	static constexpr float KingRadius = 26.0f;
	static constexpr float HealthMultiplier = 8.0f;
	static constexpr float DamageMultiplier = 1.5f;
	static constexpr float SpeedMultiplier = 0.75f;
	static constexpr float EnrageRatio = 0.3f;
	static constexpr float EnrageSpeedBoost = 1.6f;
	static constexpr float EnrageDamageBoost = 1.4f;

	bool isEnraged() const;

	// Stats read by the visitors through Zombie&
	float getDamage() const override;
	float getSpeed() const override;
	float getRadius() const override;
	float getHitRadius() const override;
	float getAttackReach() const override;
	float getAttackCooldown() const override;
	float getAttackWindup() const override;

	void applyLevel(int level, float healthScale, float speedScale, float damageScale) override;

	void render(Engine::Graphics::Renderer& renderer) const override;
	void accept(GameVisitor& visitor) override;
};