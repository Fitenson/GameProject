#include <cmath>
#include <utility>
#include "Ally.h"
#include "../../Game/Visitor/GameVisitor.h"

Ally::Ally(Character character, const Vector2& position)
	: Entity(position), character(std::move(character)), playerPosition(position) {
}

Vector2& Ally::getPlayerPosition() { return playerPosition; }
const Vector2& Ally::getPlayerPosition() const { return playerPosition; }
void Ally::setPlayerPosition(const Vector2& leaderPosition) { playerPosition = leaderPosition; }

Vector2 Ally::getHitPosition() const { return position; }

float Ally::getHitRadius() const { return BodyRadius; }

Character& Ally::getCharacter() { return character; }

const Character& Ally::getCharacter() const { return character; }

Vector2 Ally::getAimDirection() const { return aimDirection; }
void Ally::setAimDirection(const Vector2& aimDirection) { this->aimDirection = aimDirection; }

float Ally::getInvulnerableTimer() const { return invulnerableTimer; }
void Ally::setInvulnerableTimer(float invulnerableTimer) { this->invulnerableTimer = invulnerableTimer; }

float Ally::getWalkClock() const { return walkClock; }
void Ally::setWalkClock(float walkClock) { this->walkClock = walkClock; }

float Ally::getStride() const { return stride; }
void Ally::setStride(float stride) { this->stride = stride; }

int Ally::getArmorLevel() const { return armorLevel; }
void Ally::setArmorLevel(int armorLevel) { this->armorLevel = armorLevel; }

bool Ally::getIsClone() const { return isClone; }
void Ally::setIsClone(bool isClone) { this->isClone = isClone; }

float Ally::getLifetimeLeft() const { return lifetimeLeft; }
void Ally::setLifetimeLeft(float lifetimeLeft) { this->lifetimeLeft = lifetimeLeft; }

bool Ally::isDead() const { return character.isDead(); }

void Ally::accept(GameVisitor& visitor) {
	visitor.visit(*this);
}

void Ally::render(Engine::Graphics::Renderer& renderer) const
{
	const Avatar* avatar = character.getAvatar().get();
	if (!avatar) return;

	const AvatarPose pose{ position, aimDirection, stride, character.getHandPose(position, aimDirection) };

	avatar->renderBody(renderer, pose);                                  // legs, torso
	character.renderWeaponEffects(renderer);                             // bullets, slashes
	character.renderHeldWeapon(renderer, position, aimDirection);        // the weapon
	avatar->renderUpper(renderer, pose);                                 // arms, then helmet

	// Red flash while the grace period runs.
	const bool blink = invulnerableTimer > 0.0f && (static_cast<int>(invulnerableTimer * 30.0f) % 2 == 0);
	if (blink) renderer.drawCircle(position, BodyRadius + 2.0f, Color{ 255, 40, 40, 110 });

	if (character.getHp() < character.getMaxHp()) {
		constexpr float barWidth = 28.0f;
		const float ratio = std::clamp(character.getHp() / character.getMaxHp(), 0.0f, 1.0f);
		const Rectangle back{ position.x - barWidth * 0.5f, position.y - BodyRadius - 14.0f, barWidth, 4.0f };
		renderer.drawRectangle(back, Color{ 20, 20, 20, 200 });
		renderer.drawRectangle(Rectangle{ back.x, back.y, back.width * ratio, back.height }, Color{ 80, 200, 80, 255 });
		renderer.drawRectangleOutline(back, 1.0f, BLACK);
	}

	if (isClone) {
		renderer.drawCircle(position, BodyRadius + 3.0f, Color{ 60, 20, 110, 90 });
	}
}

void Ally::takeDamage(float amount)
{
	if (isDead() || invulnerableTimer > 0.0f) return;
	character.takeDamage(amount);   // armor applies
	invulnerableTimer = InvulnerableTime;
}