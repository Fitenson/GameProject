#pragma once
#include "../Game/Visitor/GameVisitor.h"
#include "../Character/Character.h"

class AssemblyWeaponVisitor : public GameVisitor {
private:
	Player* player = nullptr;
	Character* allyCharacter = nullptr;

public:
	void setPlayer(Player* player);

	void visit(class Weapon& gun) override;
	void visit(class Gun& gun) override;
	void visit(class Sword& sword) override;
	void visit(class HeavyGun& heavyGun) override;
	void visit(Ally& ally) override;
};