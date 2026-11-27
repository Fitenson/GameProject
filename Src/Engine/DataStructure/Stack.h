#pragma once
#include <utility>
#include "Engine/Core.h"
#include "Engine/DataStructure.h"

namespace Engine::DataStructure {
    template<typename Type>
    class Stack {
    private:
        typedef Engine::DataStructure::List<
            Type,
            Engine::DataStructure::ListType::Singly
        > List;

        List list;

    public:
        Stack() = default;
        ~Stack() { clear(); }

        bool push(Type value)
        {
            return list.pushFront(std::move(value));
        }

        bool pop()
        {
            return list.popFront();
        }

        bool replace(Type value)
        {
            if (!list.isEmpty()) {
                list.popFront();
            }

            return push(std::move(value));
        }

        void clear()
        {
            list.clear();
        }

        Type* getTop()
        {
            return list.isEmpty()
                ? nullptr
                : &list.getHead()->getValue();
        }

        const Type* getTop() const
        {
            return list.isEmpty()
                ? nullptr
                : &list.getHead()->getValue();
        }

        template<typename Function>
        void forEachUntil(Function&& function)
        {
            for (auto* node = list.getHead();
                node != nullptr;
                node = node->getNext()) {

                if (!function(node->getValue())) {
                    break;
                }
            }
        }

        bool isEmpty() const
        {
            return list.isEmpty();
        }

        int size() const
        {
            return list.size();
        }
    };

}