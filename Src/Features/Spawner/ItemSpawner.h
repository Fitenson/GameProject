#pragma once
#include <raylib.h>
#include "Engine/Core.h"
#include "../Character/Item.h"

class Map;
class GameVisitor;

class ItemSpawner {
public:
    ItemSpawner() = default;

    // Builds a random item at the given position. The caller adds it to a room.
    Item create(const Vector2& position) const;

    // A free point inside the vision circle.
    Vector2 pickSpawnPoint(
        const Vector2& center,
        float viewRadius,
        const Map& map
    ) const;

    float getSpawnTimer() const;
    void setSpawnTimer(float seconds);

    float getSpawnInterval() const;
    void setSpawnInterval(float seconds);

    int getMaxItems() const;
    void setMaxItems(int count);

    void accept(GameVisitor& visitor);

private:
    float spawnTimer = 0.0f;
    float spawnInterval = 8.0f;
    int maxItems = 8;
};