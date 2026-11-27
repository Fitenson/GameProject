#include <cmath>
#include "ItemSpawner.h"
#include "../World/Map/Map.h"
#include "../Game/Visitor/GameVisitor.h"

float ItemSpawner::getSpawnTimer() const { return spawnTimer; }
void ItemSpawner::setSpawnTimer(float seconds) { spawnTimer = seconds; }

float ItemSpawner::getSpawnInterval() const { return spawnInterval; }
void ItemSpawner::setSpawnInterval(float seconds) { spawnInterval = seconds; }

int ItemSpawner::getMaxItems() const { return maxItems; }
void ItemSpawner::setMaxItems(int count) { maxItems = count; }

Vector2 ItemSpawner::pickSpawnPoint(
    const Vector2& center,
    float viewRadius,
    const Map& map
) const
{
    const Rectangle bounds = map.getPixelBounds();
    const float margin = 24.0f;

    for (int attempt = 0; attempt < 30; ++attempt)
    {
        const float angle = GetRandomValue(0, 35999) / 100.0f * DEG2RAD;
        const float distance = viewRadius * (0.35f + 0.55f * GetRandomValue(0, 100) / 100.0f);

        const Vector2 position{
            center.x + std::cos(angle) * distance,
            center.y + std::sin(angle) * distance
        };

        const bool inMap =
            position.x > bounds.x + margin &&
            position.x < bounds.x + bounds.width - margin &&
            position.y > bounds.y + margin &&
            position.y < bounds.y + bounds.height - margin;

        if (inMap && !map.isBlocked(position))
        {
            return position;
        }
    }

    return center;
}

Item ItemSpawner::create(const Vector2& position) const
{
    Attachment attachment;

    if (GetRandomValue(0, 1) == 0)
    {
        attachment.attachment = static_cast<GunAttachment>(GetRandomValue(0, static_cast<int>(GunAttachment::Count) - 1));
    }
    else
    {
        attachment.attachment = static_cast<SwordAttachment>(GetRandomValue(0, 2));
    }

    return Item{ position, attachment };
}

void ItemSpawner::accept(GameVisitor& visitor)
{
    visitor.visit(*this);
}