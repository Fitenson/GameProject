#pragma once
#include <string>
#include "Engine/Graphics.h"
#include "../Combat/HandPose.h"
#include "../Item.h"
#include "AmmoInfo.h"

 class GameVisitor;

class Weapon {
public:
	virtual ~Weapon() = default;

	static constexpr int MaxLevel = 5;

	bool isFiring() const;

	virtual float getDamageMultiplier() const;
	virtual void setDamageMultiplier(float damageMultiplier);

	virtual float getMovementMultiplier() const;
	virtual void setMovementMultiplier(float multiplier);

	virtual float getCooldown() const;
	virtual void setCooldown(float cooldown);

	virtual float getCooldownLeft() const;
	virtual void setCooldownLeft(float cooldownLeft);

	virtual float getFiringTimer() const;
	virtual void setFiringTimer(float firingTimer);

	virtual void renderHeld(Engine::Graphics::Renderer& renderer, const Vector2& origin, const Vector2& direction) const = 0;
	virtual void renderEffects(Engine::Graphics::Renderer& renderer) const {}
	virtual AmmoInfo getAmmoInfo() const;
	virtual HandPose getHandPose(const Vector2& origin, const Vector2& direction) const;

	const std::string& getName() const;
	int getLevel() const;
	void setLevel(int level);
	bool isLevelMax() const;
	int getUpgradeCost() const;

	static std::string getAttachmentName(const Attachment& attachment);

	virtual void accept(GameVisitor& visitor);

protected:
	Weapon(const std::string& name, float cooldown, float damageMultiplier, bool automatic);

	std::string name;
	float cooldown = 0.4f;
	float cooldownLeft = 0.0f;
	float damageMultiplier;
	float movementMultiplier = 1.0f;
	float firingTimer = 0.4f;
	int level = 1;
	bool automatic;
};