#include <cmath>
#include "RoomVisitor.h"
#include "../Player/Player.h"
#include "../World/Room/Room.h"
#include "../World/World.h"
#include "../World/Map/Cell.h"

RoomVisitor::RoomVisitor() : context(nullptr) {}

GameContext* RoomVisitor::getContext() { return context; }
void RoomVisitor::setContext(GameContext* context) { this->context = context; }

void RoomVisitor::visit(Player& player) {
	if (!context) return;

	World* world = context->world.get();
	if (world == nullptr) return;

	Room* room = world->getCurrentRoom();
	if (!room) return;

	const float reach = 2.0f * static_cast<float>(Cell::Size);
	const Vector2 position = player.getPosition();
	std::vector<Key>& roomKeys = player.getCharacter().getKeys();

	for (const RoomExit& exit : room->getExits()) {
		if (!exit.target) continue;

		const float dx = position.x - exit.position.x;
		const float dy = position.y - exit.position.y;
		const float distanceSquared = dx * dx + dy * dy;
		if (distanceSquared > reach * reach) continue;

		// Display dialog if the room is locked and a key is needed
		if (exit.target->getIsLocked()) {
			if (!context->dialog) {
				const bool hasKey = !roomKeys.empty();

				context->dialog = makeUnique<Engine::UI::Dialog>(
					"LOCKED",
					hasKey
					? exit.target->getName() + " is locked. Use a key to open it?"
					: exit.target->getName() + " is locked. You need a key."
				);

				context->dialog->addButton("CANCEL");

				if (hasKey) {
					context->dialog->addButton("USE", hasKey);
				}

				context->lockedRoom = exit.target;
				context->isPaused = true;
			}

			// Push the player out of the trigger so the dialog doesn't reopen.
			const float length = std::sqrt(distanceSquared);
			if (length > 0.001f) {
				const float push = reach + 8.0f;
				player.setPosition(Vector2{
					exit.position.x + dx / length * push,
					exit.position.y + dy / length * push
				});
			}
			return;
		}

		room->clearEnemies();
		world->setCurrentRoom(exit.target);
		player.setCurrentRoom(exit.target);
		player.setPosition(exit.arrival);
		world->setFocus(exit.arrival);
		return;
	}
}

void RoomVisitor::visit(Room& room) {}

void RoomVisitor::visit(Entrance& entrance) {}

void RoomVisitor::visit(Highway& highway) {}