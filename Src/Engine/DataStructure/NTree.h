#pragma once
#include "../Core.h"
#include <vector>
#include <utility>
#include <stdexcept>

namespace Engine::DataStructure {
    template<class Type, int N>
    class NTree
    {
    private:
        typedef NTree<Type, N> Node;

        Type value;
        Type* root;
        std::vector<UniquePtr<Node>> nodes;

        NTree(Type value, Type root): value(std::move(value)), root(&this->value) {}

        void setRoot(Type* root)
        {
            this->root = root;

            for (UniquePtr<Node>& node : nodes) {
                node->setRoot(root);
            }
        }

    public:
        static UniquePtr<Node> create(Type value)
        {
            return UniquePtr<Node>(new Node(std::move(value), Type{}));
        }

        NTree(const NTree&) = delete;
        NTree& operator=(const NTree&) = delete;

        Type& getValue()
        {
            return value;
        }

        const Type& getValue() const
        {
            return value;
        }

        Type& getRoot() { return *root; }
        const Type& getRoot() const { return *root; }

        int getChildCount() const
        {
            return static_cast<int>(nodes.size());
        }

        Node& operator[](int index)
        {
            if (index < 0 || index >= static_cast<int>(nodes.size())) {
                throw std::out_of_range("NTree index out of range");
            }

            return *nodes[index];
        }

        const Node& operator[](int index) const
        {
            if (index < 0 || index >= static_cast<int>(nodes.size())) {
                throw std::out_of_range("NTree index out of range");
            }

            return *nodes[index];
        }

        void attachNTree(UniquePtr<Node>&& tree)
        {
            if (tree == nullptr || tree.get() == this) {
                throw std::invalid_argument("Cannot attach an invalid tree");
            }

            if (nodes.size() >= N) {
                throw std::length_error("Maximum number of children reached");
            }

            tree->setRoot(root);
            nodes.push_back(std::move(tree));
        }

        UniquePtr<Node> detachNTree(int index)
        {
            if (index < 0 || index >= static_cast<int>(nodes.size())) {
                throw std::out_of_range("NTree index out of range");
            }

            UniquePtr<Node> tree = std::move(nodes[index]);
            nodes.erase(nodes.begin() + index);

            return tree;
        }

        int getSize() const
        {
            int size = 1;

            for (const UniquePtr<Node>& node : nodes) {
                size += node->getSize();
            }

            return size;
        }

        Node* search(const Type& target)
        {
            if (value == target) {
                return this;
            }

            for (UniquePtr<Node>& node : nodes) {
                Node* result = node->search(target);

                if (result != nullptr) {
                    return result;
                }
            }

            return nullptr;
        }

        const Node* search(const Type& target) const
        {
            if (value == target) {
                return this;
            }

            for (const UniquePtr<Node>& node : nodes) {
                const Node* result = node->search(target);

                if (result != nullptr) {
                    return result;
                }
            }

            return nullptr;
        }
    };
}