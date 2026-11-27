#pragma once

#include <cmath>
#include <raylib.h>
#include "Engine/Core.h"
#include "Engine/Graphics.h"
#include "../SwordStats.h"
#include "../SwordMount.h"

class SwordPart {
public:
	SwordPart(const std::string& name): name(name) {}
	virtual ~SwordPart() = default;

	const std::string& getName() const {
		return name;
	}

	virtual float length() const = 0;                       // extension along the blade axis
	virtual void modify(SwordStats& stats) const {}         // default: no effect
	virtual void render(Engine::Graphics::Renderer& renderer, const SwordMount& mount) const = 0;

protected:
	std::string name;

	static void segment(Engine::Graphics::Renderer& renderer, const SwordMount& mount, float from, float to, float thickness, Color color)
	{
		renderer.drawLine(mount.pointAt(from, 0.0f), mount.pointAt(to, 0.0f), thickness, color);
	}
};