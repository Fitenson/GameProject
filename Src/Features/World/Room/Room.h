#pragma once
#include <string>
#include <vector>
#include <raylib.h>
#include "Engine/Core.h"
#include "Engine/DataStructure.h"
#include "Engine/Graphics.h"
#include "../Map/Map.h"
#include "../../Monster/Zombie.h"
#include "../../Character/Item.h"
#include "../../Character/Combat/Target.h"
#include "RoomConfig.h"

class GameVisitor;
class Room;

struct RoomExit {
	Vector2 position;    // trigger point in this room
	Room* target;        // nullptr = not built yet, ignored
	Vector2 arrival;     // where the player appears in the target room
};

class Room : public Engine::DataStructure::TreeNode {
public:
	Room() = default;
	Room(const std::string& name, const std::string& description, bool isLocked, bool isExplored);
	virtual ~Room() = default;

	const std::string& getName() const;
	void setName(const std::string& name);

	const Map& getMap() const;
	Map& getMap();

	RoomConfig& getConfig();
	const RoomConfig& getConfig() const;
	void setConfig(RoomConfig& config);

	const Vector2& getEntryPoint() const;
	const Vector2& getExitPoint() const;
	const std::vector<RoomExit>& getExits() const;
	void addExit(const RoomExit& exit);

	// Enemies
	std::vector<UniquePtr<Zombie>>& getEnemies();
	const std::vector<UniquePtr<Zombie>>& getEnemies() const;
	Zombie& addEnemy(UniquePtr<Zombie> enemy);
	int getAlive() const;
	void clearEnemies();
	void collectTargets(std::vector<Zombie*>& out, const Vector2& center, float radius);

	virtual void accept(GameVisitor& visitor);
	virtual void renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const {}

	// Items
	Item& addItem(const Item& item);
	std::vector<Item>& getItems();
	const std::vector<Item>& getItems() const;
	int getItemCount() const;
	void clearItems();

	// Kills
	int getKills() const;
	void setKills(int kills);
	int consumeKills();                      // kills since the last call

	bool getIsLocked() const;
	void setIsLocked(bool isLocked);

	bool getIsExplored() const;
	void setIsExplored(bool isExplored);

	void update(float deltaTime, const Vector2& center, float radius);

	void render(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const;
	void renderItems(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const;
	void renderEnemies(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const;

protected:
	std::string name;
	std::string description;
	std::vector<UniquePtr<Zombie>> enemies;
	std::vector<Item> items;
	RoomConfig config;
	Map map;
	Vector2 entryPoint{};
	Vector2 exitPoint{};
	std::vector<RoomExit> exits;
	int kills = 0;
	bool isLocked = false;
	bool isExplored = false;
};