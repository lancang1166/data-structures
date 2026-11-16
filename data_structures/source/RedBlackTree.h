#pragma once

#include <iostream>
#include <queue>
#include <unordered_set>
#include <cassert>

#include "BinarySearchTree.h"

enum class NodeColor {
    Red = 0,
    Black,
	DoubleBlack
};

template <typename T>
class RBBTNode : public BTNodeBase<T, RBBTNode<T>> {
public:
    NodeColor color;

public:
    RBBTNode()
        :BTNodeBase<T, RBBTNode<T>>(), color(NodeColor::Red){}

	RBBTNode(T m_data)
		:BTNodeBase<T, RBBTNode<T>>(m_data),color(NodeColor::Red){}
};

template <typename T>
class RedBlackTree : public BinarySearchTree<T, RBBTNode<T>> {
private:
	struct fixupNode
	{
	public:
		RBBTNode<T>* node;
		RBBTNode<T>* parent;
		NodeColor color;
		bool isLeftChild;
	};

private:
	/// <summary>
	/// <para>就是color++</para>
	/// <para>约定传入的color < 2</para>
	/// </summary>
	/// <param name="color"></param>
	/// <returns></returns>
	NodeColor increaseColor(NodeColor color) {
		int value = static_cast<int>(color);
		assert(value < 2);
		return static_cast<NodeColor>(value + 1);
	}

	/// <summary>
	/// <para>就是color--</para>
	/// <para>约定传入的color &gt; 0 </para>
	/// </summary>
	/// <param name="color"></param>
	/// <returns></returns>
	NodeColor decreaseColor(NodeColor color) {
		int value = static_cast<int>(color);
		assert(value > 0);
		return static_cast<NodeColor>(value - 1);
	}

	/// <summary>
	/// <para>就是 a+b </para>
	/// <para>约定传入的 a+b &lt; = 2 </para>
	/// </summary>
	/// <param name="a"></param>
	/// <param name="b"></param>
	/// <returns></returns>
	NodeColor combineColor(NodeColor a, NodeColor b) {
		int value = static_cast<int>(a) + static_cast<int>(b);
		assert(value <= 2);
		return static_cast<NodeColor>(value);
	}

	/// <summary>
	/// <para>主要是为了这个"colorOf(nullptr) == NodeColor::Black"</para>
	/// </summary>
	/// <param name="theNode"></param>
	/// <returns></returns>
	NodeColor colorOf(RBBTNode<T>* theNode) {
		return theNode == nullptr ? NodeColor::Black: theNode->color;
	}

	/// <summary>
	/// <para> 将"RBBTNode&lt;T&gt;*"类型转换成"fixupNode"类型 </para>
	/// </summary>
	/// <param name="theNode"></param>
	/// <returns></returns>
	fixupNode makeFixupState(RBBTNode<T>* theNode) {
		assert(theNode != nullptr);

		RBBTNode<T>* parent = theNode->parent;

		return {theNode,parent,theNode->color,parent != nullptr && parent->leftChild == theNode};
	}

	/// <summary>
	/// <para>左旋函数</para>
	/// <para>提升传进来的节点theNode</para>
	/// <para>传进来的节点theNode得是右孩子</para>
	/// </summary>
	/// <param name="theNode">要提升的节点</param>
	void rotateLeft(RBBTNode<T>* theNode) {

		if (theNode == nullptr) { return; }//theNode不能为空

		RBBTNode<T>* oldParent = theNode->parent;

		if (oldParent == nullptr) { return; }//说明theNode是根节点，左旋没有意义且会爆炸

		assert(oldParent->rightChild == theNode);//theNode得是右孩子

		RBBTNode<T>* oldChild = theNode->leftChild;

		theNode->parent = oldParent->parent;
		oldParent->parent = theNode;
		if (oldChild != nullptr) { oldChild->parent = oldParent; }

		if (theNode->parent != nullptr) {//oldParent原来不是根节点则更新theNode的父节点
			if (theNode->parent->leftChild == oldParent) { theNode->parent->leftChild = theNode; }
			else { theNode->parent->rightChild = theNode; }
		}
		else {
			this->rootNode = theNode;
		}

		oldParent->rightChild = oldChild;
		theNode->leftChild = oldParent;
	}

	/// <summary>
	/// <para>右旋函数</para>
	/// <para>提升传进来的节点theNode</para>
	/// <para>传进来的节点theNode得是左孩子</para>
	/// </summary>
	/// <param name="theNode">要提升的节点</param>
	void rotateRight(RBBTNode<T>* theNode) {

		if (theNode == nullptr) { return; }//theNode不能为空

		RBBTNode<T>* oldParent = theNode->parent;

		if (oldParent == nullptr) { return; }//说明theNode是根节点，右旋没有意义且会爆炸

		assert(oldParent->leftChild == theNode);//theNode得是左孩子z

		RBBTNode<T>* oldChild = theNode->rightChild;

		theNode->parent = oldParent->parent;
		oldParent->parent = theNode;
		if (oldChild != nullptr) { oldChild->parent = oldParent; }

		if (theNode->parent != nullptr) {//oldParent原来不是根节点则更新theNode的父节点
			if (theNode->parent->leftChild == oldParent) { theNode->parent->leftChild = theNode; }
			else { theNode->parent->rightChild = theNode; }
		}
		else {
			this->rootNode = theNode;
		}

		oldParent->leftChild = oldChild;
		theNode->rightChild = oldParent;
	}

    /// <summary>
    /// <para>给定一个有着两个红色子节点的黑节点，将其变为一个有着两个黑色子节点的红节点</para>
    /// <para>注意约定:给定一个有着两个红色子节点的黑节点</para>
    /// </summary>
    /// <param name="theNode">给定的节点</param>
	void pushBlack(RBBTNode<T>* theNode) {
		assert(theNode != nullptr);
		assert(theNode->leftChild != nullptr &&theNode->rightChild != nullptr);

		theNode->color = decreaseColor(theNode->color);
		theNode->leftChild->color =increaseColor(theNode->leftChild->color);
		theNode->rightChild->color =increaseColor(theNode->rightChild->color);
	}

    /// <summary>
    /// <para>给定一个有着两个黑色子节点的红节点，将其变为一个有着两个红色子节点的黑节点</para>
    /// <para>注意约定:给定一个有着两个黑色子节点的红节点</para>
    /// </summary>
    /// <param name="theNode">给定的节点</param>
	void pullBlack(RBBTNode<T>* theNode) {
		assert(theNode != nullptr);
		assert(theNode->leftChild != nullptr &&theNode->rightChild != nullptr);

		theNode->color = increaseColor(theNode->color);
		theNode->leftChild->color =decreaseColor(theNode->leftChild->color);
		theNode->rightChild->color =decreaseColor(theNode->rightChild->color);
	}

	/// <summary>
	/// <para>就是parent++,sibling--,state--</para>
	/// </summary>
	/// <param name="state"></param>
	/// <param name="parent"></param>
	/// <param name="sibling"></param>
	void pullBlackFixup(fixupNode& state,RBBTNode<T>* parent,RBBTNode<T>* sibling) {
		assert(state.color == NodeColor::DoubleBlack);
		assert(parent != nullptr && sibling != nullptr);

		// 父节点增加一个黑色
		parent->color = increaseColor(parent->color);

		// 兄弟节点减少一个黑色
		sibling->color = decreaseColor(sibling->color);

		// 当前双黑位置减少一个黑色
		state.color = decreaseColor(state.color);

		// 如果当前位置有真实节点，同步修改它的颜色
		if (state.node != nullptr) { state.node->color = state.color; }
	}

    /// <summary>
	/// <para>左旋+交换颜色(提升节点和其原母节点)</para>
    /// <para>原文:This method reverses the colours of these two nodes as well as their parent-child relationship</para>
    /// </summary>
    /// <param name="theNode">给定节点</param>
    void flipLeft(RBBTNode<T>* theNode) {
		assert(theNode != nullptr && theNode->rightChild != nullptr);

		//交换颜色
		NodeColor temp = theNode->color;
		theNode->color = theNode->rightChild->color;
		theNode->rightChild->color = temp;

		//左旋
        rotateLeft(theNode->rightChild);
    }

	/// <summary>
	/// <para>右旋+交换颜色(提升节点和其原母节点)</para>
	/// <para>原文:This method reverses the colours of these two nodes as well as their parent-child relationship</para>
	/// </summary>
	/// <param name="theNode">给定节点</param>
	void flipRight(RBBTNode<T>* theNode) {
		assert(theNode != nullptr && theNode->leftChild != nullptr);

		//交换颜色
		NodeColor temp = theNode->color;
		theNode->color = theNode->leftChild->color;
		theNode->leftChild->color = temp;

		//左旋
		rotateRight(theNode->leftChild);
	}

	void addFixup(RBBTNode<T>* theNode) {
		assert(theNode != nullptr);

		//情况一，现在就是符合约定的
		//a.此时只有一个节点;出来的有父节点
		if (theNode->parent == nullptr) { 
			theNode->color = NodeColor::Black;
			return; 
		}

		//左倾处理
		if (colorOf(theNode->parent->leftChild) == NodeColor::Black) {
			RBBTNode<T>* oldParent = theNode->parent;
			flipLeft(theNode->parent);
			theNode = oldParent;
		}

		//b.新节点是右节点且父节点为黑色且兄弟节点为红色(左倾要求)
		if (theNode->parent->color == NodeColor::Black && theNode == theNode->parent->rightChild) {
			if (theNode->parent->leftChild != nullptr && theNode->parent->leftChild->color == NodeColor::Red)//这里的两个条件不能交换顺序
			{ 
				return; 
			}
		}


		//c.新节点是左节点且父节点为黑色(没有连续的红节点);出来的必然是左倾且父节点为红色
		if (theNode->parent->color == NodeColor::Black && theNode == theNode->parent->leftChild) { return; }

		//处理剩下的，接下来有两种情况
		RBBTNode<T>* doubleParentNode = theNode->parent->parent;//此时theNode父节点为红色，意味着必然存在祖父节点
		//1.兄弟节点为黑色
		if (doubleParentNode->rightChild == nullptr || doubleParentNode->rightChild->color == NodeColor::Black) {
			flipRight(doubleParentNode);
			return;
		}

		//2.兄弟节点为红色
		if (doubleParentNode->leftChild != nullptr && doubleParentNode->rightChild != nullptr) {
			if (doubleParentNode->leftChild->color == NodeColor::Red && doubleParentNode->rightChild->color == NodeColor::Red) {
				pushBlack(doubleParentNode);

				addFixup(doubleParentNode);
			}
		}
	}

	void removeFixup(fixupNode theNode) {
		while ( theNode.color == NodeColor::DoubleBlack ) {
			//情况1:双黑节点就是根节点
			if (theNode.node == this->rootNode) {
				if (theNode.node != nullptr) {
					theNode.node->color = NodeColor::Black;
				}
				theNode.color = NodeColor::Black;
				break;
			}

			assert(theNode.parent != nullptr);

			//情况2:兄弟节点是红色(由于左倾性质，必然是左边的兄弟是红色)
			if (colorOf(theNode.parent->leftChild) == NodeColor::Red) { theNode = removeFixupCase1(theNode); }

			//情况3:双黑位置在左边(此时兄弟是黑色，自身(双黑)在左边)
			else if (theNode.isLeftChild) { theNode = removeFixupCase2(theNode); }

			//情况4:双黑位置在右边(此时兄弟是黑色，自身(双黑)在右边)
			else{ theNode = removeFixupCase3(theNode); }//兄弟是黑色，自身在右边
		}

		if (theNode.node != this->rootNode) {
			RBBTNode<T>* w = theNode.parent;

			if (colorOf(w->rightChild) == NodeColor::Red && colorOf(w->leftChild) == NodeColor::Black) {
				flipLeft(w);
			}
		}

		// 确保根节点是黑色
		if (this->rootNode != nullptr) {
			this->rootNode->color = NodeColor::Black;
		}
	}

	fixupNode removeFixupCase1(fixupNode theNode) {
		flipRight(theNode.parent);
		return theNode;
	}

	fixupNode removeFixupCase2(fixupNode theNode) {
		assert(theNode.parent != nullptr);
		assert(theNode.isLeftChild);

		RBBTNode<T>* w = theNode.parent;
		RBBTNode<T>* v = w->rightChild;//v就是初始右兄弟

		assert(v != nullptr);
		assert(v->color == NodeColor::Black);

		// 1. 黑色往上推,处理后v为红色，theNode为黑色，w为黑色或双黑
		pullBlackFixup(theNode, w, v);

		// 2. 左翻转，让v上升
		flipLeft(w);

		// q 是 w 的新右孩子
		RBBTNode<T>* q = w->rightChild;

		// 3. q 是红色(因为v是红色,可以凑一个pushBlack出来消掉v可能的双黑)
		if (colorOf(q) == NodeColor::Red) {
			rotateLeft(q);// 先让 q 上升，成为 v 的左孩子
			flipRight(v);// 再让 q 上升到最上面
			pushBlack(q);// 分配黑色，消除双黑

			// 修复可能出现的右红连接
			if (colorOf(v->rightChild) == NodeColor::Red) { flipLeft(v); }
			return makeFixupState(q);
		}
		// 4. q 是黑色，没办法简单消掉v可能的双黑，丢回去
		return makeFixupState(v);
	}

	fixupNode removeFixupCase3(fixupNode theNode) {
		RBBTNode<T>* u = theNode.node;
		RBBTNode<T>* w = theNode.parent;
		RBBTNode<T>* v = w->leftChild;
		RBBTNode<T>* a = v->leftChild;
		RBBTNode<T>* q = v->rightChild;

		pullBlackFixup(theNode, w, v);
		flipRight(w);

		if (colorOf(q) == NodeColor::Red) {
			rotateRight(q);
			flipLeft(v);
			pushBlack(q);
			return makeFixupState(q);
		}
		else {
			if (colorOf(a) == NodeColor::Red) {
				pushBlack(v);
				return makeFixupState(v);
			}
		}
		flipLeft(v);
		return makeFixupState(w);
	}

private:
	/// <summary>
	/// chatGPT写的调试输出的print需要的辅助函数
	/// </summary>
	/// <param name="color"></param>
	/// <returns></returns>
	static char colorSymbol(NodeColor color) {
		switch (color) {
		case NodeColor::Red:
			return 'R';

		case NodeColor::Black:
			return 'B';

		case NodeColor::DoubleBlack:
			return 'D';

		default:
			return '?';
		}
	}

	/// <summary>
	/// chatGPT写的调试输出的print需要的辅助函数
	/// </summary>
	/// <param name="node"></param>
	static void printNodeInfo(RBBTNode<T>* node) {
		if (node == nullptr) {
			std::cout << "null";
			return;
		}

		std::cout << node->data
			<< "(" << colorSymbol(node->color) << ")";
	}

public:
	/// <summary>
	/// 找等于x的元素
	/// </summary>
	/// <param name="x">参数x</param>
	/// <returns>bool值判断找到没</returns>
	bool find(const T& x) { 
		RBBTNode<T>* temp = BinarySearchTree<T>::findEQ(x); 
		if (temp == nullptr) { return false; }
		return true;
	}

	/// <summary>
	/// 字面意思，将以给定x为值的新节点加入树
	/// </summary>
	/// <param name="x">给定值</param>
	/// <returns>bool值，判断是否添加成功</returns>
	bool add(T x) override {
		if (BinarySearchTree<T, RBBTNode<T>>::findEQ(x) != nullptr) { return false; }//已经存在x就不用插入了

		RBBTNode<T>* theNewNode = new RBBTNode<T>(x);
		RBBTNode<T>* theParentNode = BinarySearchTree<T, RBBTNode<T>>::findLastNode(x);

		//空树则直接成为根节点
		if (theParentNode == nullptr) {
			theNewNode->color = NodeColor::Black;
			this->rootNode = theNewNode;
			this->size++;
			return true;
		}

		//更新节点间关系
		theNewNode->parent = theParentNode;
		if (x < theParentNode->data) {
			theParentNode->leftChild = theNewNode;
		}
		else {
			theParentNode->rightChild = theNewNode;
		}
		
		//修复可能的对约定的损坏
		addFixup(theNewNode);

		this->size++;
		
		return true;
	}

	/// <summary>
	/// 字面意思，将以给定x为值的节点从树中删除
	/// </summary>
	/// <param name="x">给定值</param>
	/// <returns>bool值，判断是否删除成功</returns>
	bool remove(T x) override {
		RBBTNode<T>* theNode = BinarySearchTree<T, RBBTNode<T>>::findEQ(x);

		if (theNode == nullptr) { return false; }//不存在x就不用删除了

		RBBTNode<T>* fixNode;
		RBBTNode<T>* deleteNode;

		if (!(theNode->leftChild != nullptr && theNode->rightChild != nullptr)) { deleteNode = theNode; }
		else {
			RBBTNode<T>* successor = theNode->rightChild;
			while (successor->leftChild != nullptr) {
				successor = successor->leftChild;
			}
			theNode->data = successor->data;
			deleteNode = successor;
		}
		fixNode = deleteNode->leftChild != nullptr ? deleteNode->leftChild: deleteNode->rightChild;

		RBBTNode<T>* fixParent = deleteNode->parent;
		bool fixNodeIsLeft = (fixParent != nullptr && fixParent->leftChild == deleteNode);
		NodeColor deleteColor = deleteNode->color;

		NodeColor fixColor = combineColor(deleteColor, colorOf(fixNode));
		BinarySearchTree<T, RBBTNode<T>>::splice(deleteNode);
		delete deleteNode;
		this->size--;

		// 如果替代节点真实存在，同步它的颜色
		if (fixNode != nullptr) { fixNode->color = fixColor; }

		fixupNode state{ fixNode,fixParent,fixColor,fixNodeIsLeft };
		removeFixup(state);

		return true;
	}

	/// <summary>
	/// chatGPT写的调试输出函数
	/// </summary>
	void print() const {

		using Node = RBBTNode<T>;

		std::cout << "\n========== RedBlackTree ==========\n";
		std::cout << "size: " << this->size << '\n';

		if (this->rootNode == nullptr) {
			std::cout << "<empty tree>\n";
			std::cout << "==================================\n";
			return;
		}

		std::queue<std::pair<Node*, int>> sequence;
		std::unordered_set<Node*> discovered;

		sequence.push({ this->rootNode, 0 });
		discovered.insert(this->rootNode);

		int currentLevel = -1;

		while (!sequence.empty()) {

			Node* temp = sequence.front().first;
			int level = sequence.front().second;
			sequence.pop();

			if (level != currentLevel) {
				currentLevel = level;
				std::cout << "\nLevel " << currentLevel << ":\n";
			}

			std::cout << "  ";

			printNodeInfo(temp);

			std::cout << "  @"
				<< static_cast<const void*>(temp);

			std::cout << "  parent=";
			printNodeInfo(temp->parent);

			std::cout << "  left=";
			printNodeInfo(temp->leftChild);

			std::cout << "  right=";
			printNodeInfo(temp->rightChild);

			std::cout << '\n';

			// 防止调试输出在树指针损坏时无限循环
			if (temp->leftChild != nullptr &&
				discovered.insert(temp->leftChild).second) {

				sequence.push({ temp->leftChild, level + 1 });
			}

			if (temp->rightChild != nullptr &&
				discovered.insert(temp->rightChild).second) {

				sequence.push({ temp->rightChild, level + 1 });
			}
		}

		std::cout << "\n==================================\n";
	}
};