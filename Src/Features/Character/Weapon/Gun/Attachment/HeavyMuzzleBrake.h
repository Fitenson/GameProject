#pragma once
#include "GunPart.h"

// Slotted block on the end of the barrel. Less kick, a wider flash.
class HeavyMuzzleBrake : public GunPart {
public:
	HeavyMuzzleBrake() : GunPart("HeavyMuzzleBrake") {}
	explicit HeavyMuzzleBrake(const std::string& name) : GunPart(name) {}

	float length() const override;
	void modify(GunStats& stats) const override;
	void render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const override;
};