#pragma once
#include <vector>
#include "Room.h"
#include "../Puzzle/Key.h"
#include "../Puzzle/Cage.h"

class Forest : public Room {
public:
	Forest();

	std::vector<Key>& getKeys();
	std::vector<Cage>& getCages();

	void accept(GameVisitor& visitor) override;
	void renderFeatures(Engine::Graphics::Renderer& renderer, const Vector2& center, float radius) const override;

private:
	std::vector<Key> keys;
	std::vector<Cage> cages;
};