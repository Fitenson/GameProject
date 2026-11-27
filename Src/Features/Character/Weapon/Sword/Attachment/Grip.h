#pragma once

#include "SwordPart.h"

class Grip : public SwordPart {
public:
	Grip() = default;
	Grip(const std::string& name);

	float length() const override;
	void render(Engine::Graphics::Renderer& renderer, const SwordMount& mount) const override;
};