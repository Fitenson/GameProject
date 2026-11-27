#pragma once
#include <vector>
#include "Room.h"
#include "../Puzzle/Key.h"

class Office : public Room {
public:
	Office();

	std::vector<Key>& getKeys();

	void accept(GameVisitor& visitor) override;
	void renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const override;

private:
	std::vector<Key> keys;
};