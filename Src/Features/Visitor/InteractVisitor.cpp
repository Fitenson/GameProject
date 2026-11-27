#include <raylib.h>
#include "InteractVisitor.h"
#include "Engine/Core.h"
#include "../Game/GameContext.h"
#include "../Player/Player.h"
#include "../Character/Weapon/WeaponFactory.h"
#include "../Character/NPC/Trooper.h"
#include "../World/Room/Room.h"
#include "../World/Puzzle/Key.h"
#include "../World/Puzzle/Cage.h"

namespace {
	constexpr float KeyReach = 30.0f;
	constexpr float CageReach = 40.0f;

	bool within(const Vector2& a, const Vector2& b, float reach)
	{
		const float dx = a.x - b.x, dy = a.y - b.y;
		return dx * dx + dy * dy <= reach * reach;
	}
}

Player* InteractVisitor::getPlayer() { return player; }
void InteractVisitor::setPlayer(Player* player) { this->player = player; }

void InteractVisitor::visit(Key& key)
{
	if (!player || key.getIsCollected() || !IsKeyPressed(KEY_E)) return;
	if (!within(player->getPosition(), key.getPosition(), KeyReach)) return;

	key.setIsCollected(true);
	player->getCharacter().getKeys().push_back(key);
}

void InteractVisitor::visit(Cage& cage)
{
	if (!player || cage.getIsFreed() || !IsKeyPressed(KEY_E)) return;
	if (!within(player->getPosition(), cage.getPosition(), CageReach)) return;

	Room* room = player->getCurrentRoom();
	if (!room) return;

	cage.setIsFreed(true);

	// Open the cage tiles so the ground is walkable again.
	for (int y = cage.getCellY() - 1; y <= cage.getCellY() + 1; ++y) {
		for (int x = cage.getCellX() - 1; x <= cage.getCellX() + 1; ++x) {
			room->getMap().setTile(x, y, TileType::Path);
		}
	}

	Character allyCharacter(
		"Trooper",
		1,
		makeUnique<Trooper>()
	);

	allyCharacter.equip(WeaponFactory::create(WeaponType::Gun));

	player->getAllies().push_back(
		makeUnique<Ally>(
			std::move(allyCharacter),
			cage.getPosition()
		)
	);
}