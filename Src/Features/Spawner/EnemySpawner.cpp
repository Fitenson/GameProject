// EnemySpawner.cpp
#include <algorithm>
#include <cmath>
#include "EnemySpawner.h"
#include "../World/Room/Room.h"
#include "../World/Map/Map.h"
#include "../World/Map/Chunk.h"
#include "../World/Map/Cell.h"
#include "../Monster/Zombie.h"
#include "../Monster/ZombieKing.h"
#include "../Game/Visitor/GameVisitor.h"

float EnemySpawner::getSpawnTimer() const { return spawnTimer; }
void EnemySpawner::setSpawnTimer(float seconds) { spawnTimer = seconds; }

float EnemySpawner::getSpawnInterval() const { return spawnInterval; }
void EnemySpawner::setSpawnInterval(float seconds) { spawnInterval = seconds; }

int EnemySpawner::getMaxAlive() const { return maxAlive; }
void EnemySpawner::setMaxAlive(int count) { maxAlive = count; }

float EnemySpawner::spawnDistance(float viewRadius) const
{
	const float chunkSize = static_cast<float>(Chunk::Width * Cell::Size);
	return viewRadius + spawnChunksBeyondView * chunkSize;
}

Vector2 EnemySpawner::pickSpawnPoint(const Vector2& center, float viewRadius, const Map& map) const
{
	const Rectangle bounds = map.getPixelBounds();
	const float distance = spawnDistance(viewRadius);
	const float margin = 16.0f;

	Vector2 point = center;
	for (int attempt = 0; attempt < 16; ++attempt) {
		const float angle = GetRandomValue(0, 35999) / 100.0f * DEG2RAD;
		point = Vector2{ center.x + std::cos(angle) * distance, center.y + std::sin(angle) * distance };

		const bool inMap = point.x > bounds.x + margin && point.x < bounds.x + bounds.width - margin &&
			point.y > bounds.y + margin && point.y < bounds.y + bounds.height - margin;
		if (inMap && !map.isBlocked(point)) return point;
	}

	// Fallback: never fail.
	point.x = std::clamp(point.x, bounds.x + margin, bounds.x + bounds.width - margin);
	point.y = std::clamp(point.y, bounds.y + margin, bounds.y + bounds.height - margin);
	return point;
}

UniquePtr<Zombie> EnemySpawner::create(const Vector2& position, const EnemyScale& scale) const
{
	UniquePtr<Zombie> zombie = makeUnique<Zombie>(position);
	zombie->applyLevel(scale.level, scale.health, scale.speed, scale.damage);
	return zombie;
}

void EnemySpawner::recycle(Room& room, const Vector2& center, float viewRadius)
{
	const float limit = spawnDistance(viewRadius) * 1.6f;
	const float limitSquared = limit * limit;

	for (UniquePtr<Zombie>& enemy : room.getEnemies()) {
		if (enemy->isDead()) continue;
		if (dynamic_cast<ZombieKing*>(enemy.get())) continue;

		const Vector2 p = enemy->getHitPosition();
		const float dx = p.x - center.x;
		const float dy = p.y - center.y;

		if (dx * dx + dy * dy > limitSquared) {
			enemy->teleport(pickSpawnPoint(center, viewRadius, room.getMap()));
		}
	}
}

void EnemySpawner::accept(GameVisitor& visitor)
{
	visitor.visit(*this);
}