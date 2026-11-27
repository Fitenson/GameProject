#pragma once
#include "../Game/Visitor/GameVisitor.h"

class AttackVisitor : public GameVisitor {
private:
	float deltaTime;
	Player* player;

	bool isAllyAttack = false;
	Vector2 attackOrigin{};
	Vector2 attackDirection{ 1.0f, 0.0f };
	float attackBaseDamage = 0.0f;
	bool attackTrigger = false;

public:
	AttackVisitor();

	float getDeltaTime();
	void setDeltaTime(float deltaTime);

	Player* getPlayer();
	void setPlayer(Player* player);

	void visit(Player& player) override;
	void visit(Ally& ally) override;
	void visit(Soldier& soldier) override;
	void visit(Assasin& assasin) override;
	void visit(Tanker& tanker) override;
	void visit(Gun& gun) override;
	void visit(Sword& sword) override;
	void visit(HeavyGun& heavyGun) override;
	void visit(Zombie& zombie) override;
	void visit(ZombieKing& zombie) override;
};