#pragma once
#include "../Game/Visitor/GameVisitor.h"

class SpawnVisitor : public GameVisitor {
private:
	Player* player;
	float deltaTime;

public:
	SpawnVisitor();

	Player* getPlayer();
	void setPlayer(Player* player);

	float getDeltaTime() const;
	void setDeltaTime(float deltaTime);

	void visit(EnemySpawner& enemySpawner) override;
	void visit(ItemSpawner& itemSpawner) override;
};