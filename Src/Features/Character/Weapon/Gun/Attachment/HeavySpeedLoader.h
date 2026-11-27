#pragma once
#include "GunPart.h"

// Belt-feed clip on the side of the receiver. Reloads faster.
class HeavySpeedLoader : public GunPart {
public:
	HeavySpeedLoader() : GunPart("HeavySpeedLoader") {}
	explicit HeavySpeedLoader(const std::string& name) : GunPart(name) {}

	float length() const override;
	void modify(GunStats& stats) const override;
	void render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const override;
};