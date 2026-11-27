#include "MoveVisitor.h"
#include <algorithm>
#include <raylib.h>
#include <cmath>
#include "../Player/Player.h"
#include "../Character/Character.h"
#include "../Monster/Zombie.h"
#include "../World/Map/Map.h"
#include "../World/Room/Room.h"
#include "../Monster/ZombieKing.h"

MoveVisitor::MoveVisitor(): deltaTime(0.0f), player(nullptr) {}

float MoveVisitor::getDeltaTime() { return deltaTime; }
void MoveVisitor::setDeltaTime(float deltaTime) { this->deltaTime = deltaTime; }

Player* MoveVisitor::getPlayer() { return player; }
const Player* MoveVisitor::getPlayer() const { return player; }
void MoveVisitor::setPlayer(Player* player) { this->player = player; }

void MoveVisitor::visit(Player& player)
{
    Character& character = player.getCharacter();
    const float speed = character.getMovementSpeed() * character.getMovementMultiplier();

    Vector2 move{ 0.0f, 0.0f };

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        move.y -= 1.0f;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        move.y += 1.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        move.x -= 1.0f;

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        move.x += 1.0f;

    const float length = std::sqrt(
        move.x * move.x + move.y * move.y
    );

    if (length > 0.0f)
    {
        move.x /= length;
        move.y /= length;
    }

    // Walking animation
    if (length > 0.0f) {
        player.setWalkClock(player.getWalkClock() + deltaTime * 11.0f);
    }

    const float targetStride = length > 0.0f ? std::sin(player.getWalkClock()) : 0.0f;
    const float newStride = player.getStride() + (targetStride - player.getStride()) * std::min(1.0f, deltaTime * 14.0f);
    player.setStride(newStride);

    // Update Player position
    Vector2 position = player.getPosition();
    const float stepX = move.x * speed * deltaTime;
    const float stepY = move.y * speed * deltaTime;

    Room* room = player.getCurrentRoom();

    if (room == nullptr) {
        position.x += stepX;
        position.y += stepY;
    }
    else {
        const Map& map = room->getMap();
        const float hitRadius = player.getHitRadius();

        const float nextX = position.x + stepX;
        if (!map.isBlocked(Vector2{ nextX - hitRadius, position.y - hitRadius }) &&
            !map.isBlocked(Vector2{ nextX + hitRadius, position.y - hitRadius }) &&
            !map.isBlocked(Vector2{ nextX - hitRadius, position.y + hitRadius }) &&
            !map.isBlocked(Vector2{ nextX + hitRadius, position.y + hitRadius })) {
            position.x = nextX;
        }

        const float nextY = position.y + stepY;
        if (!map.isBlocked(Vector2{ position.x - hitRadius, nextY - hitRadius }) &&
            !map.isBlocked(Vector2{ position.x + hitRadius, nextY - hitRadius }) &&
            !map.isBlocked(Vector2{ position.x - hitRadius, nextY + hitRadius }) &&
            !map.isBlocked(Vector2{ position.x + hitRadius, nextY + hitRadius })) {
            position.y = nextY;
        }

        // Pick up items the player walks over and store them in the inventory.
        Character::Inventory& inventory = character.getInventory();
        std::vector<Item>& items = room->getItems();

        constexpr float pickupRadius = 20.0f;
        constexpr int inventoryCapacity = 10;

        std::erase_if(items, [&](const Item& item) {
            // Inventory full: leave the item on the ground.
            if (inventory.size() >= inventoryCapacity) return false;

            const float dx = item.position.x - position.x;
            const float dy = item.position.y - position.y;
            const float reach = pickupRadius + player.getHitRadius();

            // Too far away.
            if (dx * dx + dy * dy > reach * reach) return false;

            inventory.pushBack(item.attachment);
            return true;   // removes it from the room
        });
    }

    player.setPosition(position);
}


void MoveVisitor::visit(Zombie& zombie)
{
    if (!player) return;

    zombie.update(deltaTime);

    if (zombie.claimKill()) {
        player->setCoins(player->getCoins() + (4 * zombie.getLevel()));
    }

    // Dead and stunned zombies stay where they are.
    if (zombie.isDead() || zombie.isStunned()) {
        return;
    }

    // Pick the nearest living target: the player or one of the allies.
    const Vector2 hit = zombie.getHitPosition();
    Vector2 nearest{};
    float best = 1e18f;
    bool found = false;

    if (!player->isDead()) {
        const Vector2 p = player->getHitPosition();
        const float dx = p.x - hit.x;
        const float dy = p.y - hit.y;
        best = dx * dx + dy * dy;
        nearest = p;
        found = true;
    }

    for (UniquePtr<Ally>& ally : player->getAllies()) {
        if (ally->isDead()) continue;

        const Vector2 p = ally->getHitPosition();
        const float dx = p.x - hit.x;
        const float dy = p.y - hit.y;
        const float d = dx * dx + dy * dy;

        if (d < best) {
            best = d;
            nearest = p;
            found = true;
        }
    }

    if (found) zombie.setTarget(nearest);

    // Walk toward the target.
    const Vector2 position = zombie.getPosition();
    const Vector2 target = zombie.getTarget();

    const float dx = target.x - position.x;
    const float dy = target.y - position.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    if (distance < 1.0f) {
        return;
    }

    // Always face the target, even when close enough to stop.
    zombie.setFacing(std::atan2(dy, dx));

    if (distance <= Enemy::StopDistance) {
        return;
    }

    zombie.setWalkClock(zombie.getWalkClock() + deltaTime * 6.0f);

    const float step = zombie.getSpeed() * deltaTime;

    zombie.setPosition(Vector2{
        position.x + dx / distance * step,
        position.y + dy / distance * step
        });
}

void MoveVisitor::visit(Ally& ally) {
    if (player == nullptr) {
        return;
    }

    Room* room = player->getCurrentRoom();

    Vector2 currentPosition = ally.getPosition();
    const Vector2 playerPosition = player->getPosition();

    const float dx = playerPosition.x - currentPosition.x;
    const float dy = playerPosition.y - currentPosition.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    const bool walking = distance > Ally::FollowDistance && distance <= Ally::TeleportDistance;

    if (walking) {
        ally.setWalkClock(ally.getWalkClock() + deltaTime * 11.0f);
    }

    const float targetStride = walking ? std::sin(ally.getWalkClock()) : 0.0f;
    ally.setStride(ally.getStride() + (targetStride - ally.getStride()) * std::min(1.0f, deltaTime * 14.0f));

    // Teleport next to the player instead of getting lost.
    if (distance > Ally::TeleportDistance) {
        Vector2 behind{ playerPosition.x - 20.0f, playerPosition.y };

        // Don't teleport into a wall.
        if (room != nullptr && room->getMap().isBlocked(behind)) {
            behind = playerPosition;
        }

        ally.setPosition(behind);
        return;
    }

    if (distance <= Ally::FollowDistance) {
        return;
    }

    const float speed = ally.getCharacter().getMovementSpeed() * 4.0f * 0.9f;
    const float stepX = dx / distance * speed * deltaTime;
    const float stepY = dy / distance * speed * deltaTime;

    if (room == nullptr) {
        ally.setPosition(Vector2{ currentPosition.x + stepX, currentPosition.y + stepY });
        return;
    }

    const Map& map = room->getMap();
    const float hitRadius = ally.getHitRadius();

    const float nextX = currentPosition.x + stepX;
    if (!map.isBlocked(Vector2{ nextX - hitRadius, currentPosition.y - hitRadius }) &&
        !map.isBlocked(Vector2{ nextX + hitRadius, currentPosition.y - hitRadius }) &&
        !map.isBlocked(Vector2{ nextX - hitRadius, currentPosition.y + hitRadius }) &&
        !map.isBlocked(Vector2{ nextX + hitRadius, currentPosition.y + hitRadius })) {
        currentPosition.x = nextX;
    }

    const float nextY = currentPosition.y + stepY;
    if (!map.isBlocked(Vector2{ currentPosition.x - hitRadius, nextY - hitRadius }) &&
        !map.isBlocked(Vector2{ currentPosition.x + hitRadius, nextY - hitRadius }) &&
        !map.isBlocked(Vector2{ currentPosition.x - hitRadius, nextY + hitRadius }) &&
        !map.isBlocked(Vector2{ currentPosition.x + hitRadius, nextY + hitRadius })) {
        currentPosition.y = nextY;
    }

    ally.setPosition(currentPosition);
}

void MoveVisitor::visit(ZombieKing& zombieKing)
{
    visit(static_cast<Zombie&>(zombieKing));
}