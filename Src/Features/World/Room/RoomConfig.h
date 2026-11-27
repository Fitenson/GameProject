#pragma once
#include <cstdint>

struct EnemyScale {
    int level;
    float health;
    float speed;
    float damage;
};

class RoomConfig {
public:
    RoomConfig() = default;

    RoomConfig(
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
    );

    static constexpr int BaseMapCells = 128;
    static constexpr int MapGrowth = 32;

    static RoomConfig create(int depth, uint64_t seed, EnemyScale enemyScale);

    // Room info
    int getDepth() const { return depth; }
    uint64_t getSeed() const { return seed; }

    // Map generation
    int getMapCells() const { return mapCells; }
    int getComplexity() const { return complexity; }
    float getMainRoadHalfWidth() const { return mainRoadHalfWidth; }
    float getTrailHalfWidth() const { return trailHalfWidth; }
    int getWobbleWaves() const { return wobbleWaves; }
    int getDecoyTrails() const { return decoyTrails; }
    int getLoops() const { return loops; }

    // Enemy scaling
    const EnemyScale& getEnemyScale() const;

private:
    int depth;
    uint64_t seed;

    int mapCells;
    int complexity;
    float mainRoadHalfWidth;
    float trailHalfWidth;
    int wobbleWaves;
    int decoyTrails;
    int loops;

    EnemyScale enemyScale;
};