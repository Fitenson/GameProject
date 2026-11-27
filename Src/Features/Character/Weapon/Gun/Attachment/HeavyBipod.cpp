#include "HeavyBipod.h"

float HeavyBipod::length() const { return 0.0f; }

void HeavyBipod::modify(GunStats& stats) const
{
	stats.recoil *= 0.6f;
}

void HeavyBipod::render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const
{
	const float at = mount.getOffset();
	const Color metal{ 95, 100, 112, 255 };

	// Two legs splayed out to each side of the barrel.
	renderer.drawLine(mount.pointAt(at - 4.0f, 3.0f), mount.pointAt(at + 4.0f, 9.0f), 2.5f, metal);
	renderer.drawLine(mount.pointAt(at - 4.0f, -3.0f), mount.pointAt(at + 4.0f, -9.0f), 2.5f, metal);
	renderer.drawCircle(mount.pointAt(at + 4.0f, 9.0f), 2.0f, DARKGRAY);
	renderer.drawCircle(mount.pointAt(at + 4.0f, -9.0f), 2.0f, DARKGRAY);
}