// EnemySpawner.h
#pragma once
#include <raylib.h>
#include "Engine/Core.h"
#include "../World/Room/RoomConfig.h"

class Map;
class Room;
class Zombie;
class GameVisitor;

class EnemySpawner {
public:
	EnemySpawner() = default;

	// Builds a zombie scaled by the given enemy scale. The caller adds it to a room.
	UniquePtr<Zombie> create(const Vector2& position, const EnemyScale& scale) const;

	// A point on the ring just outside the vision circle.
	Vector2 pickSpawnPoint(const Vector2& center, float viewRadius, const Map& map) const;

	// Moves living enemies that fell far behind back onto the ring.
	void recycle(Room& room, const Vector2& center, float viewRadius);

	float getSpawnTimer() const;
	void setSpawnTimer(float seconds);

	float getSpawnInterval() const;
	void setSpawnInterval(float seconds);

	int getMaxAlive() const;
	void setMaxAlive(int count);

	void accept(GameVisitor& visitor);

private:
	float spawnDistance(float viewRadius) const;

	int spawnChunksBeyondView = 2;

	float spawnTimer = 0.0f;
	float spawnInterval = 2.0f;   // seconds between spawns
	int maxAlive = 10;            // per room
};