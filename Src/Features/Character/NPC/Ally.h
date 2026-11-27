#pragma once
#include <raylib.h>
#include "Engine/Graphics.h"
#include "../../Game/Entity.h"
#include "../Character.h"

class GameVisitor;

class Ally : public Entity {
public:
	Ally(Character character, const Vector2& position);

	static constexpr float FollowDistance = 40.0f;
	static constexpr float TeleportDistance = 400.0f;
	static constexpr float FireRange = 240.0f;
	static constexpr float BodyRadius = 10.0f;
	static constexpr float InvulnerableTime = 0.3f;

	Vector2& getPlayerPosition();
	const Vector2& getPlayerPosition() const;
	void setPlayerPosition(const Vector2& leaderPosition);

	Vector2 getHitPosition() const;
	float getHitRadius() const;
	void takeDamage(float amount);
	float getWalkClock() const;
	void setWalkClock(float walkClock);

	float getStride() const;
	void setStride(float stride);

	bool isDead() const;

	Character& getCharacter();
	const Character& getCharacter() const;

	Vector2 getAimDirection() const;
	void setAimDirection(const Vector2& aimDirection);

	float getInvulnerableTimer() const;
	void setInvulnerableTimer(float invulnerableTimer);

	int getArmorLevel() const;
	void setArmorLevel(int armorLevel);

	bool getIsClone() const;
	void setIsClone(bool isClone);

	float getLifetimeLeft() const;
	void setLifetimeLeft(float lifetimeLeft);

	void update(float deltaTime) override {}
	void accept(GameVisitor& visitor);
	void render(Engine::Graphics::Renderer& renderer) const override;

private:
	Character character;
	Vector2 playerPosition{ 0.0f, 0.0f };
	Vector2 aimDirection{ 1.0f, 0.0f };
	float invulnerableTimer = 0.0f;
	float walkClock = 0.0f;
	float stride = 0.0f;
	float lifetimeLeft = 0.0f;
	int armorLevel = 1;
	bool isClone = false;
};