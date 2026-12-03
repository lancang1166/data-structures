#pragma once

#include <random>
#include <cassert>

#include <iostream>
#include <string>

template <typename T>
struct MelHeapNode
{
public:
	T data;

	MelHeapNode* parent;
	MelHeapNode* leftChild;
	MelHeapNode* rightChild;

public:
	MelHeapNode()
		:data{},parent(nullptr), leftChild(nullptr), rightChild(nullptr) {}

	MelHeapNode(const T& m_data)
		: data(m_data), parent(nullptr), leftChild(nullptr), rightChild(nullptr) {}
};

/// <summary>
/// <para>最小堆，约束:母节点 <= 子节点</para>
/// </summary>
/// <typeparam name="T">节点内部的数据类型</typeparam>
template <typename T>
class MeldableHeap {
private:
	MelHeapNode<T>* rootNode;
	int size;

private:
	std::mt19937 gen{ std::random_device{}() };
	std::uniform_int_distribution<int> dist{ 0, 1 };

private:
	/// <summary>
	/// <para>删除给定的子树</para>
	/// </summary>
	/// <param name="theNode">给定的子树根节点</param>
	void destroy(MelHeapNode<T>* theNode) {
		if (theNode == nullptr) { return; }

		destroy(theNode->leftChild);
		destroy(theNode->rightChild);

		delete theNode;
	}

	/// <summary>
	/// <para>生成一个随机的int数据，范围{0,1}</para>
	/// </summary>
	/// <returns>一个随机的int数据</returns>
	int generateNumber() { return dist(gen); }

	/// <summary>
	/// <para>前序遍历给定的子树，且进行visit操作 visit(theNode) </para>
	/// </summary>
	/// <typeparam name="Visitor">模板参数推导</typeparam>
	/// <param name="theNode">遍历的子树根节点</param>
	/// <param name="visit">接受函数指针，lambda表达式等</param>
	template<typename Visitor>
	void preorderTraverse_recursion(MelHeapNode<T>* theNode, Visitor visit) {
		if (theNode == nullptr) { return; }

		visit(theNode);
		preorderTraverse_recursion(theNode->leftChild, visit);
		preorderTraverse_recursion(theNode->rightChild, visit);
	}

	/// <summary>
	/// <para>合并给的两个堆</para>
	/// </summary>
	/// <param name="r1">第一个堆</param>
	/// <param name="r2">第二个堆</param>
	/// <returns>合并后的堆的根节点</returns>
	MelHeapNode<T>* merge(MelHeapNode<T>* r1, MelHeapNode<T>* r2) {
		if (r1 == nullptr) { return r2; }
		if (r2 == nullptr) { return r1; }
		if (r1->data > r2->data) { return merge(r2, r1); }//保证r1<r2
		
		if (generateNumber() % 2) {
			r1->leftChild = merge(r1->leftChild, r2);
			if (r1->leftChild != nullptr) { r1->leftChild->parent = r1; }
		}
		else {
			r1->rightChild = merge(r1->rightChild, r2);
			if (r1->rightChild != nullptr) { r1->rightChild->parent = r1; }
		}

		return r1;
	}

private:
	/// <summary>
	/// <para>chatGPT写的print辅助函数</para>
	/// </summary>
	/// <param name="theNode">从给定节点theNode遍历输出</param>
	/// <param name="prefix">输出前缀，这里是为了输出空格制造缩进</param>
	/// <param name="relation">其实也是前缀，不过专门输出关系，当前是左孩子还是右孩子</param>
	void print_recursion(MelHeapNode<T>* theNode,const std::string& prefix,const char* relation) const {
		if (theNode == nullptr) {
			return;
		}

		std::cout << prefix << relation << theNode->data;

		if (theNode->parent == nullptr) {
			std::cout << " [parent = null]";
		}
		else {
			std::cout << " [parent = "
				<< theNode->parent->data << "]";
		}

		std::cout << '\n';

		print_recursion(theNode->leftChild, prefix + "  ", "L-- ");
		print_recursion(theNode->rightChild, prefix + "  ", "R-- ");
	}

public:
	MeldableHeap()
		:rootNode(nullptr), size(0){ }

	~MeldableHeap() { destroy(rootNode); }

	MeldableHeap(const MeldableHeap& other) 
		:rootNode(nullptr),size(0){
		preorderTraverse_recursion(other.rootNode, [this](MelHeapNode<T>* Node) {this->add(Node->data); });
	}

	MeldableHeap& operator=(const MeldableHeap& other) {
		if (&other == this) { return *this; }

		destroy(rootNode);
		rootNode = nullptr;
		size = 0;

		preorderTraverse_recursion(other.rootNode, [this](MelHeapNode<T>* Node) {this->add(Node->data); });
		return *this;
	}

	/// <summary>
	/// <para>往堆里添加元素x</para>
	/// </summary>
	/// <param name="x">添加的元素x</param>
	/// <returns>bool值，判断添加是否成功</returns>
	bool add(T x) {
		MelHeapNode<T>* theNewNode = new MelHeapNode<T>(x);
		rootNode = merge(rootNode, theNewNode);
		rootNode->parent = nullptr;
		size++;
		return true;
	}

	/// <summary>
	/// <para>从堆里删除最小元素</para>
	/// </summary>
	/// <returns>删除的最小元素</returns>
	T remove() {
		assert(rootNode != nullptr);

		T y = rootNode->data;
		MelHeapNode<T>* temp = rootNode;
		rootNode = merge(rootNode->leftChild, rootNode->rightChild);
		delete temp;

		if (rootNode != nullptr) { rootNode->parent = nullptr; }
		size--;

		return y;
	}

	/// <summary>
	/// <para>获得当前堆存储的数据数量</para>
	/// </summary>
	/// <returns>当前堆存储的数据数量</returns>
	int getSize() const { return size; }

	/// <summary>
	/// <para>判断当前堆是否为空</para>
	/// </summary>
	/// <returns>bool值，判断当前堆是否为空</returns>
	bool isEmpty() const { return size == 0; }

	/// <summary>
	/// <para>获得当前堆中的最小元素</para>
	/// </summary>
	/// <returns>当前堆中的最小元素</returns>
	const T& findMin() const {
		assert(rootNode != nullptr);
		return rootNode->data;
	}

public:
	/// <summary>
	/// <para>chatGPT写的print公共接口，遍历输出当前堆</para>
	/// <para>小限制:由于 std::cout &lt;&lt;，所以只有支持流输出运算符 &lt;&lt; 的 T 才能使用这个调试接口</para>
	/// </summary>
	void print() const {
		std::cout << "MeldableHeap (size = " << size << ")\n";

		if (rootNode == nullptr) {
			std::cout << "  <empty>\n";
			return;
		}

		print_recursion(rootNode, "  ", "ROOT: ");
	}
};