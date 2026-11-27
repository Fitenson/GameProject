#pragma once

namespace Engine::DataStructure {
	class TreeNode;

	class TreeVisitor {
	public:
		TreeVisitor() = default;
		virtual ~TreeVisitor() = default;

		virtual void visit(TreeNode& element) {}
	};
}