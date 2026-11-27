#include <utility>
#include <vector>
#include "NavigationStack.h"

namespace Engine::Navigation {
    void NavigationStack::push(UniquePtr<Screen> screen)
    {
        if (!screen) {
            return;
        }

        Screen* current = getCurrent();

        if (current) {
            current->onPause();
        }

        Screen* newScreen = screen.get();

        if (screens.push(std::move(screen))) {
            newScreen->onEnter();
        }
    }

    void NavigationStack::pop()
    {
        Screen* current = getCurrent();

        if (!current) {
            return;
        }

        current->onExit();
        screens.pop();

        Screen* previous = getCurrent();

        if (previous) {
            previous->onResume();
        }
    }

    void NavigationStack::replace(UniquePtr<Screen> screen)
    {
        if (!screen) {
            return;
        }

        Screen* current = getCurrent();

        if (current) {
            current->onExit();
        }

        screens.replace(std::move(screen));

        Screen* newScreen = getCurrent();

        if (newScreen) {
            newScreen->onEnter();
        }
    }

    void NavigationStack::clear()
    {
        while (!screens.isEmpty()) {
            Screen* current = getCurrent();

            if (current) {
                current->onExit();
            }

            screens.pop();
        }
    }

    Screen* NavigationStack::getCurrent()
    {
        UniquePtr<Screen>* current = screens.getTop();

        return current ? current->get() : nullptr;
    }

    bool NavigationStack::isEmpty() const
    {
        return screens.isEmpty();
    }

    int NavigationStack::size() const
    {
        return screens.size();
    }

    void NavigationStack::update(float deltaTime)
    {
        Screen* current = getCurrent();

        if (current) {
            current->update(deltaTime);
        }
    }

    void NavigationStack::render(
        Engine::Graphics::Renderer& renderer)
    {
        std::vector<Screen*> visible;

        screens.forEachUntil(
            [&visible](UniquePtr<Screen>& screen) {
                if (!screen) {
                    return true;
                }

                visible.push_back(screen.get());

                return !screen->isOpaque();
            }
        );

        // Render from bottom to top.
        for (auto it = visible.rbegin();
            it != visible.rend();
            ++it) {
            (*it)->render();
        }
    }

}