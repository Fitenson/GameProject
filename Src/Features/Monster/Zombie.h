#pragma once
#include <raylib.h>
#include "Engine/Graphics.h"
#include "../Game/Entity.h"
#include "Enemy.h"

class Zombie : public Entity, public Enemy {
public:
	Zombie(const Vector2& position = Vector2{ 0.0f, 0.0f });

	static constexpr float Radius = 12.0f;
	static constexpr float BaseHp = 100.0f;
	static constexpr float BaseDamage = 10.0f;
	static constexpr float BaseSpeed = 80.0f;

	virtual float getMaxHp() const;
	virtual float getHp() const;
	virtual void setHp(float hp);

	virtual float getDamage() const;
	virtual float getSpeed() const;

	virtual void applyLevel(int level, float healthScale, float speedScale, float damageScale);
	virtual int getLevel() const;

	// Movement state, written by MoveVisitor.
	virtual void setTarget(const Vector2& target);
	virtual const Vector2& getTarget() const;
	virtual bool isStunned() const;

	virtual float getFacing() const;
	virtual void setFacing(float radians);
	virtual float getWalkClock() const;
	virtual void setWalkClock(float clock);

	virtual float getAttackCooldownLeft() const;
	virtual void setAttackCooldownLeft(float attackCooldownLeft);

	virtual float getWindupLeft() const;
	virtual void setWindupLeft(float windupLeft);

	virtual bool getIsAttacking() const;
	virtual void setIsAttacking(bool attacking);

	virtual float getStunTimer() const;
	virtual float getRadius() const;
	virtual float getAttackReach() const;
	virtual float getAttackCooldown() const;
	virtual float getAttackWindup() const;

	virtual void accept(GameVisitor& visitor) override;

	// Timers only. Movement lives in MoveVisitor.
	virtual void update(float deltaTime) override;
	virtual void render(Engine::Graphics::Renderer& renderer) const override;
	virtual void renderDeath(Engine::Graphics::Renderer& renderer) const override;

	virtual void teleport(const Vector2& position) override;
	virtual Vector2 getHitPosition() const override;
	virtual float getHitRadius() const override;
	virtual void takeDamage(float damage) override;
	virtual void stun(float seconds) override;
	virtual bool isDead() const override;
	virtual bool isRemovable() const override;

protected:
	float maxHp;
	float hp;
	float damage;
	float speed;
	Vector2 target;
	int level = 1;
	float facing = 0.0f;
	float walkClock = 0.0f;
};