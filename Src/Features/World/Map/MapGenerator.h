#pragma once
#include <vector>
#include <raylib.h>
#include "TileType.h"
#include "../Room/RoomConfig.h"

/**
	Store the generated layout and map positions.
	MapLayout acts as a data container for the map generation result.
*/
struct MapLayout {
	int cellsX = 0;
	int cellsY = 0;
	std::vector<TileType> tiles;
	std::vector<Vector2> waypoints;
	Vector2 spawn{ 0.0f, 0.0f };
	int cageX = 0;
	int cageY = 0;
};

class MapGenerator {
public:
	static constexpr float Pi = 3.14159265f;
	static constexpr int BorderThickness = 3;
	static constexpr float PlazaRadius = 8.0f;
	static constexpr float PlazaSpacing = PlazaRadius * 2.0f + 4.0f;
	static constexpr float RegionPad = PlazaRadius + 4.0f;     // keeps clearings off the walls
	static constexpr float EdgeMargin = 12.0f;
	static constexpr float SpawnX = 12.0f;
	static constexpr float ClearingRadius = 8.0f;
	static constexpr float GateFlatten = 10.0f;                // road is flat this close to a gate
	static constexpr float RuneSpacing = 4.0f;

	//	Generate map layouts using room configuration
	static MapLayout generate(const RoomConfig& config);

private:
	// Data only
	struct Road {
		std::vector<Vector2> points;                    // centreline, in cells
		float halfWidth = 0.0f;
		float minX = 0, maxX = 0, minY = 0, maxY = 0;   // reach, for a quick reject
	};

	struct MainCurve {
		float centerY = 0, a1 = 0, f1 = 0, p1 = 0, a2 = 0, f2 = 0, p2 = 0;
		std::vector<float> gateX;
	};

	struct Region { float lo, hi; };

	// Road helpers
	static Road makeRoad(std::vector<Vector2> points, float halfWidth);
	static float distanceToSegment(float px, float py, Vector2 a, Vector2 b);

	// Distance to the road centreline, or 1e9 when the cell is far from the road.
	static float distanceToRoad(float x, float y, const Road& road);

	static float smoothstep(float t);

	// Main curve: y(x) = centre + A1 sin(f1 x + p1) + A2 sin(f2 x + p2), flattened near every gate.
	static float curveRaw(const MainCurve& curve, float x);
	static float curveAt(const MainCurve& curve, float x);

	// A curvy path from a to b: a bulge plus a smaller wobble, both vanishing at the ends.
	static std::vector<Vector2> makeTrail(Vector2 a, Vector2 b, float bulge, float wobble, int waves, int steps,
		float xLo, float xHi, float yLo, float yHi);
};