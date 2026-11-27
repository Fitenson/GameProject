#pragma once
#include "../Game/Visitor/GameVisitor.h"

class InteractVisitor : public GameVisitor {
private:
	Player* player = nullptr;

public:
	Player* getPlayer();
	void setPlayer(Player* player);

	void visit(Key& key) override;
	void visit(Cage& cage) override;
};