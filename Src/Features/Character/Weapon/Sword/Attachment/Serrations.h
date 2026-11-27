#pragma once

#include "SwordPart.h"

class Serrations : public SwordPart {
public:
	Serrations() = default;
	Serrations(const std::string& name);

	float length() const override;
	void modify(SwordStats& stats) const override;
	void render(Engine::Graphics::Renderer& renderer, const SwordMount& mount) const override;
};