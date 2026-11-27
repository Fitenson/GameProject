#include "Cage.h"
#include "../Map/Cell.h"
#include "../../Game/Visitor/GameVisitor.h"

Cage::Cage(int cellX, int cellY, const Vector2& position)
	: cellX(cellX), cellY(cellY), position(position) {
}

int Cage::getCellX() const { return cellX; }
int Cage::getCellY() const { return cellY; }
const Vector2& Cage::getPosition() const { return position; }
bool Cage::getIsFreed() const { return isFreed; }
void Cage::setIsFreed(bool isFreed) { this->isFreed = isFreed; }

void Cage::accept(GameVisitor& visitor) { visitor.visit(*this); }

void Cage::render(Engine::Graphics::Renderer& renderer) const
{
	if (isFreed) return;

	const float size = static_cast<float>(Cell::Size);
	const Rectangle bounds{ (cellX - 1) * size, (cellY - 1) * size, 3.0f * size, 3.0f * size };
	const Color iron{ 50, 50, 58, 255 };

	renderer.drawCircle(position, 6.0f, Color{ 40, 170, 170, 255 });   // the prisoner
	renderer.drawCircleOutline(position, 6.0f, WHITE);

	for (int i = 0; i <= 4; ++i) {
		const float x = bounds.x + bounds.width * i / 4.0f;
		renderer.drawLine(Vector2{ x, bounds.y }, Vector2{ x, bounds.y + bounds.height }, 1.5f, iron);
	}
	renderer.drawRectangleOutline(bounds, 2.0f, iron);
}