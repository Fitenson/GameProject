#pragma once

#include "SwordPart.h"

class Pommel : public SwordPart {
public:
	Pommel() = default;
	Pommel(const std::string& name);

	float length() const override;
	void render(Engine::Graphics::Renderer& renderer, const SwordMount& mount) const override;
};
