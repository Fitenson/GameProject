#include "HeavyMuzzleBrake.h"

float HeavyMuzzleBrake::length() const { return 8.0f; }

void HeavyMuzzleBrake::modify(GunStats& stats) const
{
	stats.recoil *= 0.7f;
	stats.flashScale *= 1.2f;
}

void HeavyMuzzleBrake::render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const
{
	const float from = mount.getOffset();
	drawSegment(renderer, mount, from, from + length(), 11.0f, Color{ 75, 78, 88, 255 });

	// Side vents.
	for (int i = 0; i < 2; ++i) {
		const float d = from + 2.0f + i * 3.0f;
		renderer.drawLine(mount.pointAt(d, -6.0f), mount.pointAt(d, 6.0f), 1.5f, BLACK);
	}
}