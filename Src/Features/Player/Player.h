#pragma once
#include <raylib.h>
#include <vector>
#include "../Game/Entity.h"
#include "../Character/Character.h"
#include "../Monster/Zombie.h"
#include "../Character/NPC/Ally.h"

class GameVisitor;
class Room;

class Player : public Entity {
public:
	Player(Character character, const Vector2& position);

	Character& getCharacter();
	const Character& getCharacter() const;
	
	void setAimTarget(const Vector2& worldTarget);
	Vector2 getAimDirection() const;
	void setAimDirection(Vector2 aimDirection);

	int getCoins();
	void setCoins(int coins);

	std::vector<UniquePtr<Ally>>& getAllies();
	int getLastKills() const;
	void setLastKills(int kills);

	float getWalkClock();
	void setWalkClock(float walkClock);

	float getStride();
	void setStride(float stride);

	float getInvulnerableTimer();
	void setInvulnerableTimer(float invulnerableTimer);

	Room* getCurrentRoom();
	const Room* getCurrentRoom() const;
	void setCurrentRoom(Room* room);

	Vector2 getHitPosition() const;
	float getHitRadius() const;
	void takeDamage(float amount);
	bool isDead() const;

	void update(float deltaTime) override;
	void render(Engine::Graphics::Renderer& renderer) const override;
	void accept(GameVisitor& visitor);

private:
	Character character;
	Room* currentRoom;
	Vector2 aimTarget{ 0.0f, 0.0f };
	Vector2 aimDirection{ 1.0f, 0.0f };
	std::vector<UniquePtr<Ally>> allies;
	float invulnerableTimer = 0.0f;
	float walkClock = 0.0f;
	float stride = 0.0f;
	int coins = 0;
	int lastKills = 0;

	static constexpr float HitRadius = 12.0f;
	static constexpr float InvulnerableTime = 0.5f;	// Delay period after a hit
	static constexpr float ShieldRadius = 28.0f;
};