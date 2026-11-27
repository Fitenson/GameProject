#pragma once
#include <raylib.h>
#include "Engine/Graphics.h"

class GameVisitor;

class Key {
public:
	Key(const Vector2& position);

	const Vector2& getPosition() const;
	bool getIsCollected() const;
	void setIsCollected(bool isCollected);

	void accept(GameVisitor& visitor);
	void render(Engine::Graphics::Renderer& renderer) const;

private:
	Vector2 position;
	bool isCollected = false;
};