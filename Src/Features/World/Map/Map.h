#pragma once
#include <vector>
#include <raylib.h>
#include "Chunk.h"
#include "TileType.h"
#include "MapGenerator.h"
#include "../Room/RoomConfig.h"

class Map {
public:
	Map() = default;
	Map(const RoomConfig& config);
	Map(MapLayout layout);

	// Chunks info
	std::vector<Chunk>& getExploredChunks();
	const std::vector<Chunk>& getExploredChunks() const;
	void loadChunks(const Vector2& center, float radius);
	bool isChunkExplored(int chunkX, int chunkY) const;

	// Tiles info
	TileType getTile(int cellX, int cellY) const;
	void setTile(int cellX, int cellY, TileType type);
	bool isBlocked(const Vector2& worldPosition) const;

	// Layout info
	const Vector2& getSpawn() const;
	const std::vector<Vector2>& getWaypoints() const;
	Rectangle getPixelBounds() const;
	int getCellsX() const;
	int getCellsY() const;

private:
	//	Chunks around the character
	std::vector<Chunk> exploredChunks;

	//	Types of road display
	std::vector<TileType> tiles;

	//	Turning point of roads inside a map
	std::vector<Vector2> waypoints;

	//	Where character spawn in a map
	Vector2 spawn{ 0.0f, 0.0f };

	//	Total dimensions of the map, measured in cells and chunks
	int cellsX = 0, cellsY = 0, chunksX = 0, chunksY = 0;

	//	To load chunks as player move the character
	void loadChunk(int chunkX, int chunkY);

	//	Remove chunks that move far from player
	void unloadDistantChunks(const Vector2& center, float radius);

	//	Check if the character circle view touches chunk
	static bool circleTouchesChunk(const Vector2& center, float radius, int chunkX, int chunkY);
};