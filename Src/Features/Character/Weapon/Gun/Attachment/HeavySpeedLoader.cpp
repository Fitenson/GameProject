#include "HeavySpeedLoader.h"

float HeavySpeedLoader::length() const { return 0.0f; }

void HeavySpeedLoader::modify(GunStats& stats) const
{
	stats.reloadSpeed *= 1.35f;
}

void HeavySpeedLoader::render(Engine::Graphics::Renderer& renderer, const GunMount& mount) const
{
	const float at = mount.getOffset();

	// Ammo box with a short belt running to the receiver.
	drawSegment(renderer, mount, at - 12.0f, at - 4.0f, 7.0f, Color{ 70, 80, 60, 255 }, -9.0f);
	drawSegment(renderer, mount, at - 12.0f, at - 4.0f, 2.0f, Color{ 215, 175, 60, 255 }, -9.0f);
	renderer.drawLine(mount.pointAt(at - 6.0f, -6.0f), mount.pointAt(at - 6.0f, -3.0f), 2.0f, Color{ 215, 175, 60, 255 });
}