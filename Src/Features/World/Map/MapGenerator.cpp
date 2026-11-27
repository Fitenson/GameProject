#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>
#include "MapGenerator.h"
#include "Cell.h"
#include "Engine/Core.h"

MapGenerator::Road MapGenerator::makeRoad(std::vector<Vector2> points, float halfWidth)
{
	Road road;
	road.points = std::move(points);
	road.halfWidth = halfWidth;
	road.minX = road.maxX = road.points.front().x;
	road.minY = road.maxY = road.points.front().y;
	for (const Vector2& p : road.points) {
		road.minX = std::min(road.minX, p.x); road.maxX = std::max(road.maxX, p.x);
		road.minY = std::min(road.minY, p.y); road.maxY = std::max(road.maxY, p.y);
	}
	const float reach = halfWidth + 8.0f;   // forest density only looks 8 cells past the edge
	road.minX -= reach; road.maxX += reach; road.minY -= reach; road.maxY += reach;
	return road;
}

float MapGenerator::distanceToSegment(float px, float py, Vector2 a, Vector2 b)
{
	const float abx = b.x - a.x, aby = b.y - a.y;
	const float lengthSquared = abx * abx + aby * aby;
	float t = lengthSquared > 0.0f ? ((px - a.x) * abx + (py - a.y) * aby) / lengthSquared : 0.0f;
	t = std::clamp(t, 0.0f, 1.0f);
	const float dx = px - (a.x + abx * t);
	const float dy = py - (a.y + aby * t);
	return std::sqrt(dx * dx + dy * dy);
}

float MapGenerator::distanceToRoad(float x, float y, const Road& road)
{
	if (x < road.minX || x > road.maxX || y < road.minY || y > road.maxY) return 1e9f;
	float best = 1e9f;
	for (size_t i = 0; i + 1 < road.points.size(); ++i) {
		best = std::min(best, distanceToSegment(x, y, road.points[i], road.points[i + 1]));
	}
	return best;
}

float MapGenerator::smoothstep(float t)
{
	t = std::clamp(t, 0.0f, 1.0f);
	return t * t * (3.0f - 2.0f * t);
}

float MapGenerator::curveRaw(const MainCurve& curve, float x)
{
	return curve.centerY
		+ curve.a1 * std::sin(curve.f1 * x + curve.p1)
		+ curve.a2 * std::sin(curve.f2 * x + curve.p2);
}

float MapGenerator::curveAt(const MainCurve& curve, float x)
{
	float y = curveRaw(curve, x);
	for (float gx : curve.gateX) {
		const float w = smoothstep(std::abs(x - gx) / GateFlatten);   // 0 at the gate, 1 far away
		y = curveRaw(curve, gx) * (1.0f - w) + y * w;
	}
	return y;
}

std::vector<Vector2> MapGenerator::makeTrail(Vector2 a, Vector2 b, float bulge, float wobble, int waves, int steps,
	float xLo, float xHi, float yLo, float yHi)
{
	const Vector2 d{ b.x - a.x, b.y - a.y };
	const float length = std::max(1.0f, std::sqrt(d.x * d.x + d.y * d.y));
	const Vector2 normal{ -d.y / length, d.x / length };

	std::vector<Vector2> points;
	for (int i = 0; i <= steps; ++i) {
		const float t = static_cast<float>(i) / static_cast<float>(steps);
		const float offset = bulge * std::sin(Pi * t) + wobble * std::sin(2.0f * Pi * waves * t) * std::sin(Pi * t);
		Vector2 p{ a.x + d.x * t + normal.x * offset, a.y + d.y * t + normal.y * offset };
		p.x = std::clamp(p.x, xLo, xHi);
		p.y = std::clamp(p.y, yLo, yHi);
		points.push_back(p);
	}
	return points;
}

MapLayout MapGenerator::generate(const RoomConfig& config)
{
	SeededRandom rng(config.getSeed());
	MapLayout layout;

	const int W = config.getMapCells();
	const int H = config.getMapCells();
	const float fw = static_cast<float>(W);
	const float fh = static_cast<float>(H);
	const float cell = static_cast<float>(Cell::Size);
	const auto toPixels = [cell](Vector2 c) { return Vector2{ c.x * cell + cell * 0.5f, c.y * cell + cell * 0.5f }; };

	layout.cellsX = W;
	layout.cellsY = H;

	// ---- Main road: two sine waves whose size grows with the stage
	MainCurve curve;
	curve.centerY = fh * 0.5f;
	const float maxAmp = fh * 0.5f - 16.0f - config.getMainRoadHalfWidth();
	curve.a1 = std::min(maxAmp * 0.6f, 4.0f + 1.6f * config.getComplexity());
	curve.f1 = rng.real(0.035f, 0.055f);
	curve.p1 = rng.real(0.0f, 2.0f * Pi);
	curve.a2 = std::min(maxAmp * 0.3f, 1.0f + 0.8f * config.getComplexity());
	curve.f2 = rng.real(0.08f, 0.12f) + 0.008f * config.getComplexity();
	curve.p2 = rng.real(0.0f, 2.0f * Pi);

	std::vector<float> xs;
	for (float x = SpawnX; x <= fw - SpawnX; x += 6.0f) xs.push_back(x);
	std::sort(xs.begin(), xs.end());

	std::vector<Road> roads;
	std::vector<Vector2> mainPoints;
	for (float x : xs) {
		mainPoints.push_back(Vector2{ x, curveAt(curve, x) });
		layout.waypoints.push_back(toPixels(mainPoints.back()));
	}
	roads.push_back(makeRoad(mainPoints, config.getMainRoadHalfWidth()));

	const Vector2 spawnCell{ SpawnX, curveAt(curve, SpawnX) };
	layout.spawn = toPixels(spawnCell);

	// ---- Trails and clearings
	std::vector<Vector2> plazas;
	const float yLo = EdgeMargin, yHi = fh - EdgeMargin;
	const int steps = 6 + config.getComplexity() / 2;
	const float wobble = std::min(8.0f, 1.5f + 0.6f * config.getComplexity());

	const auto addTrail = [&](Vector2 from, Vector2 to, float bulge, const Region& region) {
		roads.push_back(makeRoad(
			makeTrail(from, to, bulge, wobble, config.getWobbleWaves(), steps, region.lo - 3.0f, region.hi + 3.0f, yLo, yHi),
			config.getTrailHalfWidth()));
		};

	// Finds a clearing off the main road inside a region, links it with a trail, returns its centre.
	const auto addSpot = [&](const Region& region) -> Vector2 {
		Vector2 anchor{ region.lo, curveAt(curve, region.lo) };
		Vector2 plaza{ region.lo, std::clamp(anchor.y + 20.0f, yLo, yHi) };

		for (int attempt = 0; attempt < 40; ++attempt) {
			const float ax = rng.real(region.lo, region.hi);
			const float ay = curveAt(curve, ax);
			const float dir = rng.chance(0.5f) ? 1.0f : -1.0f;
			const float room = dir > 0.0f ? yHi - ay : ay - yLo;
			if (room < 20.0f) continue;

			anchor = Vector2{ ax, ay };
			plaza = Vector2{ std::clamp(ax + rng.real(-8.0f, 8.0f), region.lo, region.hi),
							 ay + dir * rng.real(18.0f, room) };

			const bool apart = std::all_of(plazas.begin(), plazas.end(), [&](const Vector2& other) {
				return std::hypot(other.x - plaza.x, other.y - plaza.y) >= PlazaSpacing;
				});
			if (apart) break;
		}

		addTrail(anchor, plaza, rng.real(-6.0f, 6.0f), region);
		plazas.push_back(plaza);
		return plaza;
		};

	// ---- Tiles
	layout.tiles.assign(static_cast<size_t>(W) * H, TileType::Grass);

	for (int y = 0; y < H; ++y) {
		for (int x = 0; x < W; ++x) {
			const float fx = static_cast<float>(x), fy = static_cast<float>(y);

			float outside = 1e9f;   // distance past the road edge (<= 0 means on the road)
			for (const Road& road : roads) {
				const float d = distanceToRoad(fx, fy, road);
				if (d < 1e9f) outside = std::min(outside, d - road.halfWidth);
			}

			bool inPlaza = false;
			for (const Vector2& p : plazas) {
				if (std::hypot(fx - p.x, fy - p.y) <= PlazaRadius) { inPlaza = true; break; }
			}

			const int edge = std::min({ x, y, W - 1 - x, H - 1 - y });
			const float spawnDistance = std::hypot(fx - spawnCell.x, fy - spawnCell.y);
			const uint32_t hash = hashCell(x, y);

			TileType type = TileType::Grass;

			if (edge < BorderThickness) {
				type = TileType::Tree;
			}
			else if (outside <= 0.0f || inPlaza) {
				type = TileType::Path;
			}
			else if (spawnDistance < ClearingRadius) {
				type = TileType::Grass;
			}
			else {
				const uint32_t density = outside < 3.0f ? 4 : (outside < 7.0f ? 18 : 45);
				if ((hash >> 16) % 100 < density) {
					type = ((hash >> 4) % 100 < 15) ? TileType::Rock : TileType::Tree;
				}
			}

			layout.tiles[static_cast<size_t>(y) * W + x] = type;
		}
	}

	return layout;
}