#include <algorithm>
#include <cmath>
#include <utility>
#include "Map.h"
#include "Cell.h"
#include "MapGenerator.h"

Map::Map(const RoomConfig& config) : Map(MapGenerator::generate(config)) {}

Map::Map(MapLayout layout)
{
	cellsX = layout.cellsX;
	cellsY = layout.cellsY;
	chunksX = cellsX / static_cast<int>(Chunk::Width);
	chunksY = cellsY / static_cast<int>(Chunk::Height);

	tiles = std::move(layout.tiles);
	waypoints = std::move(layout.waypoints);
	spawn = layout.spawn;

	exploredChunks.reserve(64);
}

int Map::getCellsX() const { return cellsX; }
int Map::getCellsY() const { return cellsY; }

TileType Map::getTile(int cellX, int cellY) const
{
	if (cellX < 0 || cellY < 0 || cellX >= cellsX || cellY >= cellsY) return TileType::Tree;
	return tiles[static_cast<size_t>(cellY) * cellsX + cellX];
}

void Map::setTile(int cellX, int cellY, TileType type)
{
	if (cellX < 0 || cellY < 0 || cellX >= cellsX || cellY >= cellsY) return;
	tiles[static_cast<size_t>(cellY) * cellsX + cellX] = type;
	exploredChunks.clear();   // chunks copy their tiles, so they reload with the change
}

bool Map::isBlocked(const Vector2& worldPosition) const
{
	const float cell = static_cast<float>(Cell::Size);
	return isBlocking(getTile(
		static_cast<int>(std::floor(worldPosition.x / cell)),
		static_cast<int>(std::floor(worldPosition.y / cell))));
}

const Vector2& Map::getSpawn() const { return spawn; }
const std::vector<Vector2>& Map::getWaypoints() const { return waypoints; }

Rectangle Map::getPixelBounds() const
{
	const float cell = static_cast<float>(Cell::Size);
	return Rectangle{ 0.0f, 0.0f, cellsX * cell, cellsY * cell };
}

std::vector<Chunk>& Map::getExploredChunks() { return exploredChunks; }
const std::vector<Chunk>& Map::getExploredChunks() const { return exploredChunks; }

bool Map::isChunkExplored(int chunkX, int chunkY) const
{
	for (const Chunk& chunk : exploredChunks) {
		const Vector2& p = chunk.getPosition();
		if (static_cast<int>(p.x) == chunkX && static_cast<int>(p.y) == chunkY) return true;
	}
	return false;
}

void Map::loadChunks(const Vector2& center, float radius)
{
	const float chunkW = static_cast<float>(Chunk::Width * Cell::Size);
	const float chunkH = static_cast<float>(Chunk::Height * Cell::Size);

	const int minX = std::max(0, static_cast<int>(std::floor((center.x - radius) / chunkW)));
	const int maxX = std::min(chunksX - 1, static_cast<int>(std::floor((center.x + radius) / chunkW)));
	const int minY = std::max(0, static_cast<int>(std::floor((center.y - radius) / chunkH)));
	const int maxY = std::min(chunksY - 1, static_cast<int>(std::floor((center.y + radius) / chunkH)));

	for (int y = minY; y <= maxY; ++y) {
		for (int x = minX; x <= maxX; ++x) {
			if (circleTouchesChunk(center, radius, x, y)) loadChunk(x, y);
		}
	}

	unloadDistantChunks(center, radius);
}

void Map::loadChunk(int chunkX, int chunkY)
{
	if (isChunkExplored(chunkX, chunkY)) return;

	std::vector<TileType> chunkTiles;
	chunkTiles.reserve(Chunk::Width * Chunk::Height);

	for (int y = 0; y < static_cast<int>(Chunk::Height); ++y) {
		for (int x = 0; x < static_cast<int>(Chunk::Width); ++x) {
			chunkTiles.push_back(getTile(chunkX * static_cast<int>(Chunk::Width) + x,
				chunkY * static_cast<int>(Chunk::Height) + y));
		}
	}

	exploredChunks.emplace_back(Vector2{ static_cast<float>(chunkX), static_cast<float>(chunkY) }, chunkTiles);
}

void Map::unloadDistantChunks(const Vector2& center, float radius)
{
	std::erase_if(exploredChunks, [&](const Chunk& chunk) {
		const Vector2& p = chunk.getPosition();
		return !circleTouchesChunk(center, radius, static_cast<int>(p.x), static_cast<int>(p.y));
		});
}

bool Map::circleTouchesChunk(const Vector2& center, float radius, int chunkX, int chunkY)
{
	const float width = static_cast<float>(Chunk::Width * Cell::Size);
	const float height = static_cast<float>(Chunk::Height * Cell::Size);
	const float left = chunkX * width;
	const float top = chunkY * height;

	const float nearestX = std::clamp(center.x, left, left + width);
	const float nearestY = std::clamp(center.y, top, top + height);
	const float dx = center.x - nearestX;
	const float dy = center.y - nearestY;
	return dx * dx + dy * dy <= radius * radius;
}