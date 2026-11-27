#pragma once

namespace Engine::DataStructure {
	class TreeVisitor;

	class TreeNode {
	public:
		TreeNode() = default;

		virtual void accept(TreeVisitor& visitor) {}
	};
}