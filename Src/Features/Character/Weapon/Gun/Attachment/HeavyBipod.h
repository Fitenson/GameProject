#pragma once
#include "GunPart.h"

// Folding legs under the receiver. Reduce recoil of the big shells and increase attack speed.
class HeavyBipod : public GunPart {
public:
	HeavyBipod() : GunPart("HeavyBipod") {}
	explicit HeavyBipod(const std::string& name) : GunPart(name) {}

	float length() const override;
	void modify(GunStats& stats) const override;
	void render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const override;
};