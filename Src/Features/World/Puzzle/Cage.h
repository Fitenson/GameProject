#pragma once
#include <raylib.h>
#include "Engine/Graphics.h"

class GameVisitor;

class Cage {
public:
	Cage(int cellX, int cellY, const Vector2& position);

	int getCellX() const;
	int getCellY() const;
	const Vector2& getPosition() const;
	bool getIsFreed() const;
	void setIsFreed(bool isFreed);

	void accept(GameVisitor& visitor);
	void render(Engine::Graphics::Renderer& renderer) const;

private:
	int cellX, cellY;        // centre cell of the 3x3 cage
	Vector2 position;        // centre in pixels
	bool isFreed = false;
};