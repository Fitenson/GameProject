#pragma once

#include "Engine/Core.h"
#include "Engine/Graphics.h"
#include "Engine/DataStructure.h"
#include "Screen.h"

namespace Engine::Navigation {
    class NavigationStack {
    public:
        NavigationStack() = default;
        ~NavigationStack() { clear(); }

        NavigationStack(const NavigationStack&) = delete;
        NavigationStack& operator=(const NavigationStack&) = delete;

        void push(UniquePtr<Screen> screen);
        void pop();
        void replace(UniquePtr<Screen> screen);
        void clear();

        Screen* getCurrent();

        bool isEmpty() const;
        int size() const;

        void update(float deltaTime);
        void render(Engine::Graphics::Renderer& renderer);

    private:
        Engine::DataStructure::Stack<UniquePtr<Screen>> screens;
    };

}