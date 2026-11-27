#include "RoomConfig.h"
#include <algorithm>

RoomConfig::RoomConfig(
    int depth,
    uint64_t seed,
    int mapCells,
    int complexity,
    float mainRoadHalfWidth,
    float trailHalfWidth,
    int wobbleWaves,
    int decoyTrails,
    int loops,
    EnemyScale enemyScale
)
    : depth(depth),
    seed(seed),
    mapCells(mapCells),
    complexity(complexity),
    mainRoadHalfWidth(mainRoadHalfWidth),
    trailHalfWidth(trailHalfWidth),
    wobbleWaves(wobbleWaves),
    decoyTrails(decoyTrails),
    loops(loops),
    enemyScale(enemyScale) {}

RoomConfig RoomConfig::create(int depth, uint64_t seed, EnemyScale enemyScale)
{
    const int d = std::max(1, depth);
    const float t = static_cast<float>(d - 1);

    // Map dimensions
    const int mapCells = BaseMapCells + MapGrowth * std::min(d - 1, 12);

    // Map complexity
    const int complexity = d;

    // Paths
    const float mainRoadHalfWidth = std::max(7.0f, 12.0f - 0.25f * t);

    const float trailHalfWidth = std::max(4.0f, 9.0f - 0.2f * t);

    // Map structure
    const int wobbleWaves = 1 + d / 4;
    const int decoyTrails = std::min(4, d / 2);
    const int loops = std::min(4, d / 2);

    return RoomConfig(
        d,
        seed,
        mapCells,
        complexity,
        mainRoadHalfWidth,
        trailHalfWidth,
        wobbleWaves,
        decoyTrails,
        loops,
        enemyScale
    );
}

const EnemyScale& RoomConfig::getEnemyScale() const { return enemyScale; }