#pragma once

#include <cassert>
#include <cmath>
#include <iostream>

#include "BinarySearchTree.h"

template <typename T >
class ScapegoatTree : public BinarySearchTree<T , BTNode<T>>
{
private:
	int maxNodeCount;//树的历史节点上限

private:

	/// <summary>
	/// <para>给定一个母节点和一堆待重排节点，将那一堆节点重排成平衡的子树挂在母节点下面</para>
	/// </summary>
	/// <param name="theNodeParent">给定母节点</param>
	/// <param name="subtree">重排节点数组的指针</param>
	/// <param name="subtreeSize">数组大小</param>
	/// <returns>返回重排后的子树的根节点</returns>
	BTNode<T>* buildBalanced(BTNode<T>* theNodeParent, BTNode<T>** subtree, int subtreeSize) {

		if (subtreeSize == 0) { return nullptr; }//当前待构建区间为空，说明当前方向不存在子树。


		BTNode<T>* subtreeRoot = subtree[subtreeSize / 2];//新子树根节点

		//更新子母节点之间的关系
		subtreeRoot->parent = theNodeParent;
		
		subtreeRoot->leftChild = buildBalanced(subtreeRoot, subtree, subtreeSize/2);
		subtreeRoot->rightChild = buildBalanced(subtreeRoot, subtree + subtreeSize / 2 + 1, subtreeSize - subtreeSize / 2 - 1);

		return subtreeRoot;
	}

	/// <summary>
	/// <para>给定一个节点，将以这个节点为根节点的子树重排成平衡的子树再挂回去</para>
	/// </summary>
	/// <param name="theNode">给定的节点</param>
	void rebuild(BTNode<T>* theNode) {
		if (theNode == nullptr) { return; }

		int theNodeSize = this->size_iteration(theNode);
		BTNode<T>* theNodeParent = theNode->parent;
		BTNode<T>** subtree = new BTNode<T>*[theNodeSize];

		int cnt = 0;
		this->inorderTraverse_recursion(theNode, [&](BTNode<T>* temp) {
			subtree[cnt] = temp;
			cnt++;
		});
		assert(cnt == theNodeSize);//一个检查

		if (theNodeParent == nullptr) {//意味着theNode就是根节点
			this->rootNode = buildBalanced(theNodeParent, subtree, theNodeSize);
			this->rootNode->parent = nullptr;
		}
		else if (theNode == theNodeParent->rightChild) {
			theNodeParent->rightChild = buildBalanced(theNodeParent, subtree, theNodeSize);
			theNodeParent->rightChild->parent = theNodeParent;
		}
		else {
			theNodeParent->leftChild = buildBalanced(theNodeParent, subtree, theNodeSize);
			theNodeParent->leftChild->parent = theNodeParent;
		}

		delete[] subtree;
	}

	/// <summary>
	/// <para>从给定节点一路往上找到替罪羊节点</para>
	/// </summary>
	/// <param name="theNode">给定节点</param>
	/// <returns>替罪羊节点</returns>
	BTNode<T>* findScapegoatNode(BTNode<T>* theNode) {
		while (theNode->parent != nullptr) {
			BTNode<T>* parent = theNode->parent;

			int childSize =BinarySearchTree<T , BTNode<T>>::size_iteration(theNode);
			int parentSize =BinarySearchTree<T , BTNode<T>>::size_iteration(parent);

			if (3LL * childSize > 2LL * parentSize) {
				return parent;
			}
			theNode = parent;
		}
		return nullptr;
	}

public:

	ScapegoatTree() 
		: BinarySearchTree<T,BTNode<T>>(), maxNodeCount(0) {}

	~ScapegoatTree() override = default;

	ScapegoatTree(const ScapegoatTree<T>&) = delete;
	ScapegoatTree<T>& operator=(const ScapegoatTree<T>&) = delete;
		
	int getMaxNodeCount() const {
		return maxNodeCount;
	}

	/// <summary>
	/// <para>chatGPT写的，不是我写的，因为我懒且调整打印格式是真折磨</para>
	/// <para>广度优先打印整棵树，显示节点层数、位置、数据和父子节点信息。</para>
	/// </summary>
	void print(std::ostream& out = std::cout) const {

		out << "\n========== ScapegoatTree ==========\n";
		out << "size(n) = " << this->size
			<< ", maxNodeCount(q) = " << maxNodeCount << '\n';

		if (this->rootNode == nullptr) {
			out << "Tree is empty.\n";
			out << "height = -1\n";
			out << "===================================\n";
			return;
		}

		// BFS 队列中除了节点指针，还记录层数和节点相对父节点的位置
		struct PrintItem {
			BTNode<T>* node;
			int level;
			const char* position;
		};

		ArrayQueue<PrintItem> sequence;

		sequence.add(PrintItem{ this->rootNode, 0, "ROOT" });

		int actualHeight = 0;

		// 打印节点引用：数据值 + 地址
		auto printNodeRef = [&out](const char* label, BTNode<T>* node) {
			out << label << "=";

			if (node == nullptr) {
				out << "null";
			}
			else {
				out << node->data
					<< "@" << static_cast<const void*>(node);
			}
			};

		while (!sequence.isEmpty()) {

			PrintItem item = sequence.remove();
			BTNode<T>* node = item.node;

			if (item.level > actualHeight) {
				actualHeight = item.level;
			}

			out << "[Level " << item.level
				<< " | " << item.position << "] ";

			out << "data=" << node->data
				<< " @ " << static_cast<const void*>(node)
				<< " | ";

			printNodeRef("parent", node->parent);
			out << " | ";

			printNodeRef("left", node->leftChild);
			out << " | ";

			printNodeRef("right", node->rightChild);

			out << '\n';

			if (node->leftChild != nullptr) {
				sequence.add(PrintItem{
					node->leftChild,
					item.level + 1,
					"LEFT"
					});
			}

			if (node->rightChild != nullptr) {
				sequence.add(PrintItem{
					node->rightChild,
					item.level + 1,
					"RIGHT"
					});
			}
		}

		out << "height = " << actualHeight << '\n';

		if (maxNodeCount > 0) {
			double heightLimit =
				std::log(static_cast<double>(maxNodeCount)) /
				std::log(1.5);

			out << "height limit = " << heightLimit << '\n';
		}

		out << "===================================\n";
	}

	/// <summary>
	/// <para>字面意思，增加值为x的节点进树</para>
	/// </summary>
	/// <param name="x">给定的值</param>
	/// <returns>成功与否的bool值</returns>
	bool add(T x) override {
		bool result = BinarySearchTree<T , BTNode<T>>::add(x);
		if (result == false) { return false; }

		this->maxNodeCount++;
		BTNode<T>* theNewNode = BinarySearchTree<T , BTNode<T>>::findEQ(x);
		if (BinarySearchTree<T , BTNode<T>>::depth(theNewNode) <= std::log(this->maxNodeCount) / std::log(1.5)) {
			return true;
		}

		BTNode<T>* theScapegoatNode = findScapegoatNode(theNewNode);

		assert(theScapegoatNode != nullptr);
		rebuild(theScapegoatNode);

		return true;
	}

	/// <summary>
	/// <para>删除值为x的节点</para>
	/// </summary>
	/// <param name="x">提供的值</param>
	/// <returns>删除成功与否的bool值</returns>
	bool remove (T x) override {
		bool result = BinarySearchTree<T , BTNode<T>>::remove(x);
		if (result == false) { return false; }

		if (2LL * this->size < this->maxNodeCount) { 
			rebuild(this->rootNode);
			this->maxNodeCount = this->size;
		}

		return true;
	}
};