#include <algorithm>
#include <cmath>
#include <utility>
#include "Player.h"
#include "../Game/Visitor/GameVisitor.h"

Player::Player(Character character, const Vector2& position)
    : Entity(position),
    character(std::move(character)),
    currentRoom(nullptr),
    aimTarget(position)
{
    allies.reserve(4);
}

Character& Player::getCharacter() { return character; }
const Character& Player::getCharacter() const { return character; }

void Player::setAimTarget(const Vector2& worldTarget) { aimTarget = worldTarget; }
Vector2 Player::getAimDirection() const { return aimDirection; }
void Player::setAimDirection(Vector2 aimDirection) { this->aimDirection = aimDirection; }

int Player::getCoins() { return coins; }
void Player::setCoins(int coins) { this->coins = coins; }

std::vector<UniquePtr<Ally>>& Player::getAllies() { return allies; }

int Player::getLastKills() const { return lastKills; }
void Player::setLastKills(int kills) { this->lastKills = kills; }

float Player::getWalkClock() { return walkClock; }
void Player::setWalkClock(float walkClock) { this->walkClock = walkClock; }

float Player::getStride() { return stride; }
void Player::setStride(float stride) { this->stride = stride; }

float Player::getInvulnerableTimer() { return invulnerableTimer; }
void Player::setInvulnerableTimer(float invulnerableTimer) { this->invulnerableTimer = invulnerableTimer; }

Room* Player::getCurrentRoom() { return currentRoom; }
const Room* Player::getCurrentRoom() const { return currentRoom; }
void Player::setCurrentRoom(Room* currentRoom) { this->currentRoom = currentRoom; }

Vector2 Player::getHitPosition() const { return position; }
float Player::getHitRadius() const { return HitRadius; }
bool Player::isDead() const { return character.isDead(); }

void Player::takeDamage(float amount)
{
	if (isDead() || invulnerableTimer > 0.0f) return;   // grace period stops damage stacking
	character.takeDamage(amount);
	invulnerableTimer = InvulnerableTime;
}

void Player::accept(GameVisitor& visitor) {
    character.accept(visitor);

    if (IsKeyPressed(KEY_Q))
    {
        Avatar* avatar = character.getAvatar().get();
        if (avatar != nullptr) {
            avatar->activateAbility();
            avatar->accept(visitor);
        }
    }
    

    for (UniquePtr<Ally>& ally : allies) {
        ally->accept(visitor);
    }

    visitor.visit(*this);
}

void Player::render(Engine::Graphics::Renderer& renderer) const
{
    const Avatar& avatar = *character.getAvatar().get();
    const AvatarPose pose{ position, aimDirection, stride, character.getHandPose(position, aimDirection) };

    avatar.renderBody(renderer, pose);  // legs, torso
    character.renderWeaponEffects(renderer); // bullets, slashes
    character.renderHeldWeapon(renderer, position, aimDirection); // the weapon
    avatar.renderUpper(renderer, pose);  // arms on top of the weapon, then the helmet

    // Blink red while invulnerable.
    const bool blink = invulnerableTimer > 0.0f && (static_cast<int>(invulnerableTimer * 20.0f) % 2 == 0);
    if (blink) renderer.drawCircle(position, HitRadius + 2.0f, Color{ 255, 40, 40, 110 });

    const Shield* shield = character.getShield();
    if (shield != nullptr) {
        shield->render(renderer, position, ShieldRadius);
    }

    // Health bar.
    constexpr float barWidth = 36.0f;
    constexpr float barHeight = 5.0f;

    const float top = position.y
        - (shield ? ShieldRadius : HitRadius)
        - 10.0f;

    if (character.getHp() < character.getMaxHp()) {
        const float ratio = std::clamp(
            character.getHp() / character.getMaxHp(),
            0.0f,
            1.0f
        );

        const Rectangle back{
            position.x - barWidth * 0.5f,
            top,
            barWidth,
            barHeight
        };

        renderer.drawRectangle(back, Color{ 20, 20, 20, 200 });

        renderer.drawRectangle(
            Rectangle{ back.x, back.y, back.width * ratio, back.height },
            Color{ 80, 200, 80, 255 }
        );

        renderer.drawRectangleOutline(back, 1.0f, BLACK);
    }

    if (shield) {
        shield->renderBar(
            renderer,
            Rectangle{
                position.x - barWidth * 0.5f,
                top - barHeight - 3.0f,
                barWidth,
                barHeight
            }
        );
    }

    if (avatar.isAbilityActive()) {
        const float pulse = std::sin(static_cast<float>(GetTime()) * 10.0f);
        renderer.drawCircleOutline(position, HitRadius + 6.0f + pulse * 2.0f, Color{ 255, 200, 60, 200 });
    }
}


void Player::update(float deltaTime)
{
	character.update(deltaTime);   // shield timers and repair

	// Aim at the mouse
	const float aimX = aimTarget.x - position.x;
	const float aimY = aimTarget.y - position.y;
	const float aimLength = std::sqrt(aimX * aimX + aimY * aimY);

	if (aimLength > 1.0f) {
		aimDirection = Vector2{ aimX / aimLength, aimY / aimLength };
	}
}