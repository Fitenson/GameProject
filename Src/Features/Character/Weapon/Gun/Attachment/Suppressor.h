#pragma once

#include "GunPart.h"

class Suppressor : public GunPart {
public:
	Suppressor() = default;
	Suppressor(const std::string& name);

	float length() const override;
	void modify(GunStats& stats) const override;
	void render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const override;
};
