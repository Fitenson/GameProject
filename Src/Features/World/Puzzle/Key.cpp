#include <cmath>
#include "Key.h"
#include "../../Game/Visitor/GameVisitor.h"

Key::Key(const Vector2& position) : position(position) {}

const Vector2& Key::getPosition() const { return position; }
bool Key::getIsCollected() const { return isCollected; }
void Key::setIsCollected(bool isCollected) { this->isCollected = isCollected; }

void Key::accept(GameVisitor& visitor) { visitor.visit(*this); }

void Key::render(Engine::Graphics::Renderer& renderer) const
{
	if (isCollected) return;

	const float bob = std::sin(static_cast<float>(GetTime()) * 3.0f) * 2.0f;
	const Vector2 p{ position.x, position.y + bob };
	const Color gold{ 245, 200, 60, 255 };

	renderer.drawCircle(p, 13.0f, Color{ 245, 200, 60, 50 });                    // glow
	renderer.drawCircle(Vector2{ p.x - 4.0f, p.y }, 4.0f, gold);                 // bow
	renderer.drawLine(Vector2{ p.x, p.y }, Vector2{ p.x + 8.0f, p.y }, 2.5f, gold);   // shaft
	renderer.drawLine(Vector2{ p.x + 6.0f, p.y }, Vector2{ p.x + 6.0f, p.y + 4.0f }, 2.0f, gold);   // teeth
}