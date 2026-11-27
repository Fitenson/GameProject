#pragma once
#include "../Game/Visitor/GameVisitor.h"

class MoveVisitor : public GameVisitor {
private:
	float deltaTime;
	Player* player;

public:
	MoveVisitor();

	float getDeltaTime();
	void setDeltaTime(float deltaTime);

	Player* getPlayer();
	const Player* getPlayer() const;
	void setPlayer(Player* player);

	void visit(Player& player) override;
	void visit(Zombie& zombie) override;
	void visit(ZombieKing& zombieKing) override;
	void visit(Ally& ally) override;
};