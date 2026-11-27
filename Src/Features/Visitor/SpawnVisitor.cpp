#include "SpawnVisitor.h"
#include "../Player/Player.h"
#include "../Spawner/EnemySpawner.h"
#include "../World/World.h"
#include "../World/Room/Room.h"

SpawnVisitor::SpawnVisitor() : player(nullptr), deltaTime(0.0f) {}

Player* SpawnVisitor::getPlayer() { return player; }
void SpawnVisitor::setPlayer(Player* player) { this->player = player; }

float SpawnVisitor::getDeltaTime() const { return deltaTime; }
void SpawnVisitor::setDeltaTime(float deltaTime) { this->deltaTime = deltaTime; }

void SpawnVisitor::visit(EnemySpawner& enemySpawner)
{
    if (!player) {
        return;
    }

    Room* room = player->getCurrentRoom();

    if (!room) {
        return;
    }

    const Vector2 center = player->getPosition();
    constexpr float radius = World::exploreRadius;

    enemySpawner.recycle(*room, center, radius);

    float spawnTimer = enemySpawner.getSpawnTimer() - deltaTime;

    if (spawnTimer > 0.0f || room->getAlive() >= enemySpawner.getMaxAlive()) {
        enemySpawner.setSpawnTimer(spawnTimer);
        return;
    }

    enemySpawner.setSpawnTimer(enemySpawner.getSpawnInterval());

    // The spawner builds the zombie, the room owns it.
    room->addEnemy(
        enemySpawner.create(
            enemySpawner.pickSpawnPoint(center, radius, room->getMap()),
            room->getConfig().getEnemyScale()
        )
    );
}

void SpawnVisitor::visit(ItemSpawner& itemSpawner)
{
    if (!player) {
        return;
    }

    Room* room = player->getCurrentRoom();

    if (!room) {
        return;
    }

    float spawnTimer = itemSpawner.getSpawnTimer() - deltaTime;

    if (spawnTimer > 0.0f || room->getItemCount() >= itemSpawner.getMaxItems()) {
        itemSpawner.setSpawnTimer(spawnTimer);
        return;
    }

    itemSpawner.setSpawnTimer(itemSpawner.getSpawnInterval());

    // The spawner builds the item, the room owns it.
    room->addItem(
        itemSpawner.create(
            itemSpawner.pickSpawnPoint(player->getPosition(), World::exploreRadius, room->getMap())
        )
    );
}