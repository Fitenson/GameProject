#include <algorithm>
#include <cmath>
#include <string>
#include <type_traits>
#include <variant>
#include "Room.h"
#include "../../Game/Visitor/GameVisitor.h"
#include "../../Character/Weapon/Weapon.h"

namespace {
	Color colorOf(const Item& item)
	{
		return std::visit(
			[](const auto& attachment) -> Color
			{
				using T = std::decay_t<decltype(attachment)>;

				if constexpr (std::is_same_v<T, GunAttachment>)
				{
					switch (attachment)
					{
					case GunAttachment::Scope:
						return Color{ 90, 170, 255, 255 };

					case GunAttachment::Compensator:
						return Color{ 245, 200, 60, 255 };

					case GunAttachment::Suppressor:
						return Color{ 175, 95, 225, 255 };

					default:
						return WHITE;
					}
				}
				else
				{
					return WHITE;
				}
			},
			item.attachment.attachment
		);
	}
}

Room::Room(const std::string& name, const std::string& description, bool isLocked, bool isExplored) :
	name(name), description(description), kills(0), isLocked(isLocked), isExplored(isExplored) {
}

const std::string& Room::getName() const { return name; }
void Room::setName(const std::string& name) { this->name = name; }

const Map& Room::getMap() const { return map; }
Map& Room::getMap() { return map; }

RoomConfig& Room::getConfig() { return config; }
const RoomConfig& Room::getConfig() const { return config; }
void Room::setConfig(RoomConfig& config) { this->config = config; }

const Vector2& Room::getEntryPoint() const { return entryPoint; }
const Vector2& Room::getExitPoint() const { return exitPoint; }

const std::vector<RoomExit>& Room::getExits() const { return exits; }
void Room::addExit(const RoomExit& exit) { exits.push_back(exit); }

bool Room::getIsLocked() const { return isLocked; }
void Room::setIsLocked(bool isLocked) { this->isLocked = isLocked; }

bool Room::getIsExplored() const { return isExplored; }
void Room::setIsExplored(bool isExplored) { this->isExplored = isExplored; }

int Room::getKills() const { return kills; }
void Room::setKills(int kills) { this->kills = kills; }

int Room::consumeKills()
{
	const int result = kills;
	kills = 0;
	return result;
}

std::vector<UniquePtr<Zombie>>& Room::getEnemies() { return enemies; }
const std::vector<UniquePtr<Zombie>>& Room::getEnemies() const { return enemies; }

Zombie& Room::addEnemy(UniquePtr<Zombie> enemy)
{
	enemies.push_back(std::move(enemy));
	return *enemies.back();
}

int Room::getAlive() const
{
	return static_cast<int>(std::count_if(enemies.begin(), enemies.end(),
		[](const UniquePtr<Zombie>& enemy) { return !enemy->isDead(); }));
}

void Room::clearEnemies()
{
	enemies.clear();
	kills = 0;
}

void Room::collectTargets(std::vector<Zombie*>& out, const Vector2& center, float radius)
{
	const float radiusSquared = radius * radius;

	for (UniquePtr<Zombie>& enemy : enemies) {
		if (enemy->isDead()) continue;

		const Vector2 p = enemy->getHitPosition();
		const float dx = p.x - center.x;
		const float dy = p.y - center.y;

		if (dx * dx + dy * dy <= radiusSquared) out.push_back(enemy.get());
	}
}

void Room::accept(GameVisitor& visitor)
{
	for (UniquePtr<Zombie>& enemy : enemies) {
		enemy->accept(visitor);
	}
}

Item& Room::addItem(const Item& item)
{
	items.push_back(item);
	return items.back();
}

std::vector<Item>& Room::getItems() { return items; }
const std::vector<Item>& Room::getItems() const { return items; }
int Room::getItemCount() const { return static_cast<int>(items.size()); }
void Room::clearItems() { items.clear(); }

void Room::update(float deltaTime, const Vector2& center, float radius)
{
	map.loadChunks(center, radius);
	std::erase_if(enemies, [](const UniquePtr<Zombie>& enemy) { return enemy->isRemovable(); });
}

void Room::render(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const
{
	const auto visible = [&](const Chunk& chunk) {
		Rectangle rectangle = chunk.getBounds();
		rectangle.x -= 24.0f; rectangle.y -= 24.0f; rectangle.width += 48.0f; rectangle.height += 48.0f;   // tall trees overhang the edge
		return renderer.isVisible(rectangle);
		};

	for (const Chunk& chunk : map.getExploredChunks()) {
		if (visible(chunk)) chunk.renderGround(renderer, center, radius);
	}
	for (const Chunk& chunk : map.getExploredChunks()) {
		if (visible(chunk)) chunk.renderObjects(renderer, center, radius);
	}
}

void Room::renderItems(Engine::Graphics::Renderer& renderer, const Vector2& viewCenter, float viewRadius) const
{
	const float time = static_cast<float>(GetTime());
	const float radiusSquared = viewRadius * viewRadius;

	for (const Item& item : items) {
		const float dx = item.position.x - viewCenter.x;
		const float dy = item.position.y - viewCenter.y;

		if (dx * dx + dy * dy > radiusSquared) continue;

		const Color color = colorOf(item);
		const float bob = std::sin(time * 3.0f) * 2.0f;
		const Vector2 center{ item.position.x, item.position.y + bob };

		renderer.drawCircle(
			center,
			14.0f + std::sin(time * 4.0f) * 2.0f,
			Color{ color.r, color.g, color.b, 50 }
		);

		renderer.drawCircle(
			Vector2{ center.x + 1.5f, center.y + 9.0f },
			6.0f,
			Color{ 0, 0, 0, 70 }
		);

		const Rectangle crate{ center.x - 7.0f, center.y - 7.0f, 14.0f, 14.0f };

		renderer.drawRectangle(crate, Color{ 55, 60, 72, 255 });
		renderer.drawRectangleOutline(crate, 2.0f, color);
		renderer.drawCircle(center, 3.0f, color);

		const std::string label = Weapon::getAttachmentName(item.attachment);

		renderer.drawText(
			label,
			Vector2{ center.x - renderer.measureText(label, 10) * 0.5f, center.y - 22.0f },
			10,
			WHITE
		);
	}
}

// Enemies are only drawn inside the vision circle.
void Room::renderEnemies(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const
{
	const float radiusSquared = radius * radius;

	for (const UniquePtr<Zombie>& enemy : enemies) {
		const Vector2 p = enemy->getHitPosition();
		const float dx = p.x - center.x;
		const float dy = p.y - center.y;

		if (dx * dx + dy * dy <= radiusSquared) {
			enemy->render(renderer);
		}
	}
}