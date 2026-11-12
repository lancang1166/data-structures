#pragma once

#include <cassert>

#include "ArrayQueue.h"

template <typename T, typename NodeType>
struct BTNodeBase {
public:
	T data;
	NodeType* parent;
	NodeType* leftChild;
	NodeType* rightChild;

public:
	BTNodeBase()
		: data{}, parent(nullptr),leftChild(nullptr), rightChild(nullptr) {}

	BTNodeBase(const T& m_data)
		: data(m_data), parent(nullptr),leftChild(nullptr), rightChild(nullptr) {}
};

template <typename T>
struct BTNode : public BTNodeBase<T, BTNode<T>> {
public:
	BTNode() 
		: BTNodeBase<T, BTNode<T>>() {}

	BTNode(const T& m_data)
		: BTNodeBase<T, BTNode<T>>(m_data) {}
};


template <typename T, typename NodeType = BTNode<T>>
class BinarySearchTree {
protected:
	NodeType* rootNode;
	int size;//记录有多少个节点(每个节点只有一个数据)

protected:
	/// <summary>
	/// <para>将给定的节点删掉</para>
	/// <para>要求:给定的节点属于当前的这棵树</para>
	/// </summary>
	/// <param name="theNode">给定节点的指针</param>
	void removeNode(NodeType* theNode) {
		assert(theNode != nullptr);

		if (!(theNode->leftChild != nullptr && theNode->rightChild != nullptr)) {
			splice(theNode);
			delete theNode;
			size--;
			return;
		}

		//首先找到比theNode大的数里的最小的节点
		NodeType* successor = theNode->rightChild;

		while (successor->leftChild != nullptr) {
			successor = successor->leftChild;
		}

		NodeType* theSmallest_butAboveTheNode = successor;

		//theSmallest_butAboveTheNode只有两种情况
		//要么是叶子，要么有一个有孩子，均可以依靠splice解决
		splice(theSmallest_butAboveTheNode);
		theNode->data = theSmallest_butAboveTheNode->data;
		delete theSmallest_butAboveTheNode;
		size--;
	}

	/// <summary>
	/// <para>将给定节点从树上摘下来</para>
	/// <para>注意: 只适用于没孩子或只有一个孩子的节点</para>
	/// <para>要求:给定的节点属于当前的这棵树</para>
	/// <para>不负责释放节点，也不修改 size。</para>
	/// </summary>
	/// <param name="theNode">给定节点</param>
	void splice(NodeType* theNode) {
		assert(theNode != nullptr);
		assert(!(theNode->leftChild != nullptr && theNode->rightChild != nullptr));


		NodeType* child = (theNode->leftChild != nullptr) ? theNode->leftChild : theNode->rightChild;

		NodeType* parent = theNode->parent;

		// 更新父节点或根节点
		if (parent == nullptr) {//此时theNode就是rootNode
			rootNode = child;
		}
		else if (parent->leftChild == theNode) {
			parent->leftChild = child;
		}
		else {
			assert(parent->rightChild == theNode);
			parent->rightChild = child;
		}

		// 更新孩子的父指针
		if (child != nullptr) {
			child->parent = parent;
		}

		theNode->parent = nullptr;
		theNode->leftChild = nullptr;
		theNode->rightChild = nullptr;
	}

	/// <summary>
	///<para>如果树为空，返回 nullptr。</para>
	///<para>如果 x 不存在，返回搜索路径上最后一个非空节点，也就是准备插入位置的父节点。</para>
	///<para>如果 x 已经存在，返回该节点本身。</para>
	/// </summary>
	/// <param name="x">节点编号</param>
	/// <returns>找到的节点指针</returns>
	NodeType* findLastNode(T x) {
		NodeType* temp = rootNode;
		NodeType* previous = nullptr;

		while (temp != nullptr) {
			previous = temp;
			if (x < temp->data) { temp = temp->leftChild; }
			else if (x > temp->data) { temp = temp->rightChild; }
			else { break; }//按理说这个不会触发
		}
		return previous;
	}

public:

	int getSize() const { return size; }

	///<summary>
	///<para>从整棵树的根节点到该节点的路径长度。</para>
	///<para>注意: depth只接受本树中有效的非空节点</para>
	///</summary>
	int depth(NodeType* theNode) {

		if (theNode == nullptr) { return 0; };//theNode为空

		int step = 0;
		NodeType* temp = theNode;
		while (temp != rootNode) {
			temp = temp->parent;
			step++;
		}
		return step;
	}

	int size_recursion(NodeType* theNode) {
		if (theNode == nullptr) { return 0; }
		else { return 1 + size_recursion(theNode->leftChild) + size_recursion(theNode->rightChild); }
	}

	//同函数preorderTraverse_iteration的思路
	int size_iteration(NodeType* theNode) {
		int count = 0;

		if (theNode == nullptr) { return count; }

		NodeType* temp = theNode;
		NodeType* come_from = theNode->parent;
		NodeType* next_target;

		while (temp != theNode->parent) {
			if (come_from == temp->parent) {
				if (temp->leftChild != nullptr) { next_target = temp->leftChild; }
				else if (temp->rightChild != nullptr) { next_target = temp->rightChild; }
				else { next_target = temp->parent; }
			}
			else if (come_from == temp->leftChild) {
				if (temp->rightChild != nullptr) { next_target = temp->rightChild; }
				else { next_target = temp->parent; }
			}
			else {//come_from = temp->rightChild
				next_target = temp->parent;
			}

			if (come_from == temp->parent) {//只有从父母来的才访问，这才是前序
				count++;
			}

			come_from = temp;
			temp = next_target;
		}

		return count;
	}

	///<summary>
	/// <para>从该节点到其子树最深叶节点的路径长度。</para>
	/// <para>注意: 这本教材把树的 height（高度）定义为从当前节点到最深叶节点的路径所包含的边数</para>
	///</summary>
	int height(NodeType* theNode) {
		if (theNode == nullptr) { return -1; }//-1,因为这样叶节点高度才是 1+ (-1) = 0
		else {
			int leftHeight = height(theNode->leftChild);
			int rightHeight = height(theNode->rightChild);
			return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);//1+max(左子树高,右子树高)
		}
	}

	template <typename Visitor>
	void preorderTraverse_recursion(NodeType* theNode , Visitor visit) {
		if (theNode == nullptr) { return; }

		visit(theNode);
		preorderTraverse_recursion(theNode->leftChild , visit);
		preorderTraverse_recursion(theNode->rightChild, visit);
	}

	template <typename Visitor>
	void inorderTraverse_recursion(NodeType* theNode, Visitor visit) {
		if (theNode == nullptr) { return; }

		inorderTraverse_recursion(theNode->leftChild , visit);
		visit(theNode);
		inorderTraverse_recursion(theNode->rightChild, visit);
	}

	template <typename Visitor>
	void preorderTraverse_iteration(NodeType* theNode , Visitor visit) {

		if (theNode == nullptr) { return; }

		NodeType* temp = theNode;
		NodeType* come_from = theNode->parent;
		NodeType* next_target;

		while (temp != theNode->parent) {
			if (come_from == temp->parent) {
				if (temp->leftChild != nullptr) { next_target = temp->leftChild; }
				else if (temp->rightChild != nullptr) { next_target = temp->rightChild; }
				else { next_target = temp->parent; }
			}
			else if (come_from == temp->leftChild) {
				if (temp->rightChild != nullptr) { next_target = temp->rightChild; }
				else { next_target = temp->parent; }
			}
			else {//come_from = temp->rightChild
				next_target = temp->parent;
			}

			if (come_from == temp->parent) {//只有从父母来的才访问，这才是前序
				visit(temp);
			}

			come_from = temp;
			temp = next_target;
		}
	}

	///<summary>广度优先遍历</summary>
	template <typename Visitor>
	void breadthFirstTraverse(NodeType* theNode , Visitor visit) {
		if (theNode == nullptr) { return; }

		ArrayQueue<NodeType*> sequence;
		sequence.add(theNode);

		while (!sequence.isEmpty()) {
			NodeType* temp = sequence.remove();
			if (temp->leftChild != nullptr) { sequence.add(temp->leftChild); }
			if (temp->rightChild != nullptr) { sequence.add(temp->rightChild); }
			visit(temp);
		}
	}

public:
	BinarySearchTree()
			: rootNode(nullptr), size(0) {}

	virtual ~BinarySearchTree() {

			if (rootNode == nullptr) { return; }

			ArrayQueue<NodeType*> sequence;
			sequence.add(rootNode);

			while (!sequence.isEmpty()) {
				NodeType* temp = sequence.remove();
				if (temp->leftChild != nullptr) { sequence.add(temp->leftChild); }
				if (temp->rightChild != nullptr) { sequence.add(temp->rightChild); }
				delete temp;
			}
		}

	BinarySearchTree(const BinarySearchTree&) = delete;
	BinarySearchTree& operator=(const BinarySearchTree&) = delete;

	NodeType* getRoot() const { return rootNode; }

	/// <summary>
	///找相等的元素
	/// </summary>
	/// <param name="x">要找的数</param>
	/// <returns>指向找到的数所在节点的指针,没找到就是nullptr</returns>
	NodeType* findEQ(const T& x) {
			NodeType* temp = rootNode;
			while (temp != nullptr) {
				if (x == temp->data) { break; }
				else if (x < temp->data) { temp = temp->leftChild; }
				else{ temp = temp->rightChild; }//(x > temp->data) 
			}
			return temp;
		}

	/// <summary>
	/// 找大于等于x的元素
	/// </summary>
	/// <param name="x">参数x</param>
	/// <returns>指向找到的数所在节点的指针,没找到就是nullptr</returns>
	NodeType* find(const T& x) {
			NodeType* temp = rootNode;
			NodeType* targetNode = nullptr;
			while (temp != nullptr) {
				if (x <= temp->data) { 
					targetNode = temp;
					temp = temp->leftChild; 
				}
				else { temp = temp->rightChild; }//(x > temp->data) 
			}
			return targetNode;
		}

	/// <summary>
	/// 在y(y>=x)后面添加x
	/// </summary>
	virtual bool add(T x) {
			if (findEQ(x) != nullptr) { return false; }//已经存在x就不用插入了

			NodeType* theNewNode = new NodeType(x);
			NodeType* lastNode = findLastNode(x);

			if (lastNode == nullptr) {
				rootNode = theNewNode;//空树则直接成为根节点
				size++;
				return true;
			}

			theNewNode->parent = lastNode;
			if (x < lastNode->data) {
				lastNode->leftChild = theNewNode;
			}
			else {
				lastNode->rightChild = theNewNode;
			}

			size++;

			return true;
		}

	/// <summary>
	/// <para>删除值为x的节点</para>
	/// </summary>
	/// <param name="x">提供的值</param>
	/// <returns>删除成功与否的bool值</returns>
	virtual bool remove(T x) {
		NodeType* theNode = findEQ(x);
		if (theNode == nullptr) { return false; }

		removeNode(theNode);
		return true;
	}
};