#pragma once
#include "Engine/Graphics.h"

namespace Engine::Navigation {
	class NavigationStack;

	class Screen {
	protected:
		Engine::Graphics::Renderer& renderer;
		Engine::Navigation::NavigationStack& navigation;

	public:
		Screen(
			Engine::Graphics::Renderer& renderer,
			Engine::Navigation::NavigationStack& navigation
		): renderer(renderer), navigation(navigation) {}

		virtual ~Screen() = default;

		virtual void onEnter() {}    // pushed onto the stack
		virtual void onExit() {}     // popped or replaced
		virtual void onPause() {}    // another screen was pushed on top
		virtual void onResume() {}   // the screen above was popped

		Engine::Graphics::Renderer& getRenderer() const { return renderer; }
		Engine::Navigation::NavigationStack& getNavigation() { return navigation; }

		// Only the top screen is updated. Use `navigation` to push, pop or replace.
		virtual void update(float deltaTime) = 0;
		virtual void render() = 0;

		// A screen that is not opaque lets the screen below it draw first (overlays).
		virtual bool isOpaque() const { return true; }
	};
}