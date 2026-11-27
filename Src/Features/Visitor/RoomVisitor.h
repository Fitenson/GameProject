#pragma once
#include "../Game/Visitor/GameVisitor.h"
#include "../Game/GameContext.h"

class Room;

class RoomVisitor : public GameVisitor {
private:
	GameContext* context;

public:
	RoomVisitor();

	GameContext* getContext();
	void setContext(GameContext* context);

	void visit(Player& player) override;
	void visit(Room& room) override;
	void visit(Entrance& entrance) override;
	void visit(Highway& highway) override;
};