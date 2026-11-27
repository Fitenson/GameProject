#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
#include "Engine/Core.h"
#include "../Map/MapGenerator.h"

struct MazeSpec {
	int size;        // map size in cells, a multiple of 8. Must be >= wall*scale + cells*(corridor+wall)*scale + door margin
	int cells;       // maze is cells x cells rooms
	int corridor;    // corridor width before scaling
	int wall;        // wall thickness before scaling
	uint64_t seed;
	int loops;       // extra walls knocked out
	int scale = 1;   // multiplies corridor and wall, the layout stays the same
};

struct MazeResult {
	int offset = 0, pitch = 0, row = 0;
	int corridor = 0, wall = 0;   // real widths, after scaling
	int farthest = 0;      // cell farthest from the start, index = y * cells + x
	int cage = -1;         // dead end far from both the start and the key, or -1
	std::vector<int> degree;

	int origin(const MazeSpec&, int i) const { return offset + wall + i * pitch; }
};

// Carves a maze into layout.tiles (solid everywhere else), with a door on the west and east wall.
inline MazeResult carveMaze(MapLayout& layout, const MazeSpec& spec, bool findCage)
{
	const int n = spec.cells;
	MazeResult result;
	result.corridor = spec.corridor * spec.scale;
	result.wall = spec.wall * spec.scale;
	result.pitch = result.corridor + result.wall;
	result.offset = (spec.size - (result.wall + n * result.pitch)) / 2;
	result.row = n / 2;

	layout.cellsX = layout.cellsY = spec.size;
	layout.tiles.assign(static_cast<size_t>(spec.size) * spec.size, TileType::Wall);

	SeededRandom rng(spec.seed);
	const auto pick = [&](int k) { return std::min(k - 1, static_cast<int>(rng.real(0.0f, static_cast<float>(k)))); };
	const auto idx = [n](int x, int y) { return y * n + x; };

	std::vector<bool> east(n * n, false), south(n * n, false), visited(n * n, false);

	const auto open = [&](int x, int y, int dx, int dy) {
		if (dx == 1) east[idx(x, y)] = true;
		else if (dx == -1) east[idx(x - 1, y)] = true;
		else if (dy == 1) south[idx(x, y)] = true;
		else south[idx(x, y - 1)] = true;
		};

	// Depth-first search: one winding path with many dead ends.
	std::vector<int> stack{ idx(0, result.row) };
	visited[stack.back()] = true;
	const int DX[4] = { 1, -1, 0, 0 }, DY[4] = { 0, 0, 1, -1 };

	while (!stack.empty()) {
		const int x = stack.back() % n, y = stack.back() / n;
		std::vector<int> options;
		for (int d = 0; d < 4; ++d) {
			const int nx = x + DX[d], ny = y + DY[d];
			if (nx >= 0 && ny >= 0 && nx < n && ny < n && !visited[idx(nx, ny)]) options.push_back(d);
		}
		if (options.empty()) { stack.pop_back(); continue; }

		const int d = options[pick(static_cast<int>(options.size()))];
		open(x, y, DX[d], DY[d]);
		visited[idx(x + DX[d], y + DY[d])] = true;
		stack.push_back(idx(x + DX[d], y + DY[d]));
	}

	// Loops: open a few more walls so there is more than one route.
	for (int made = 0, tries = 0; made < spec.loops && tries < spec.loops * 40; ++tries) {
		const int x = pick(n), y = pick(n);
		if (pick(2) == 0 && x + 1 < n && !east[idx(x, y)]) { east[idx(x, y)] = true; ++made; }
		else if (y + 1 < n && !south[idx(x, y)]) { south[idx(x, y)] = true; ++made; }
	}

	// Carve the tiles.
	const auto at = [&](int x, int y) -> TileType& { return layout.tiles[static_cast<size_t>(y) * spec.size + x]; };
	const auto fill = [&](int x0, int y0, int x1, int y1) {
		for (int y = y0; y <= y1; ++y)
			for (int x = x0; x <= x1; ++x) at(x, y) = TileType::Path;
		};

	result.degree.assign(n * n, 0);
	for (int y = 0; y < n; ++y) {
		for (int x = 0; x < n; ++x) {
			const int cx = result.origin(spec, x), cy = result.origin(spec, y);
			fill(cx, cy, cx + result.corridor - 1, cy + result.corridor - 1);
			if (east[idx(x, y)]) { fill(cx + result.corridor, cy, cx + result.pitch - 1, cy + result.corridor - 1); ++result.degree[idx(x, y)]; ++result.degree[idx(x + 1, y)]; }
			if (south[idx(x, y)]) { fill(cx, cy + result.corridor, cx + result.corridor - 1, cy + result.pitch - 1); ++result.degree[idx(x, y)]; ++result.degree[idx(x, y + 1)]; }
		}
	}

	// Doors: west at the start cell, east at the same row.
	const int doorY = result.origin(spec, result.row);
	fill(0, doorY, result.origin(spec, 0), doorY + result.corridor - 1);
	fill(result.origin(spec, n - 1) + result.corridor - 1, doorY, spec.size - 1, doorY + result.corridor - 1);

	// Distances by walking the open passages.
	const auto walk = [&](int from) {
		std::vector<int> dist(n * n, -1);
		std::vector<int> queue{ from };
		dist[from] = 0;

		for (size_t head = 0; head < queue.size(); ++head) {
			const int x = queue[head] % n, y = queue[head] / n;
			const bool links[4] = { x + 1 < n && east[idx(x, y)], x > 0 && east[idx(x - 1, y)],
									y + 1 < n && south[idx(x, y)], y > 0 && south[idx(x, y - 1)] };
			for (int d = 0; d < 4; ++d) {
				if (!links[d]) continue;
				const int next = idx(x + DX[d], y + DY[d]);
				if (dist[next] < 0) { dist[next] = dist[queue[head]] + 1; queue.push_back(next); }
			}
		}
		return dist;
		};

	const int start = idx(0, result.row);
	const std::vector<int> fromStart = walk(start);
	result.farthest = static_cast<int>(std::max_element(fromStart.begin(), fromStart.end()) - fromStart.begin());

	if (findCage) {
		const std::vector<int> fromKey = walk(result.farthest);
		int best = -1;
		for (int index = 0; index < n * n; ++index) {
			if (index == start || index == result.farthest || result.degree[index] != 1) continue;
			if (best < 0 || std::min(fromStart[index], fromKey[index]) > std::min(fromStart[best], fromKey[best])) best = index;
		}
		result.cage = best;
	}

	// Rubble in the corner of some cells (a scale x scale block, never blocks the corridor).
	for (int y = 0; y < n; ++y)
		for (int x = 0; x < n; ++x)
			if (hashCell(x, y) % 100 < 8 && idx(x, y) != start && idx(x, y) != result.farthest && idx(x, y) != result.cage)
				for (int oy = 0; oy < spec.scale; ++oy)
					for (int ox = 0; ox < spec.scale; ++ox)
						at(result.origin(spec, x) + ox, result.origin(spec, y) + oy) = TileType::Rock;

	return result;
}