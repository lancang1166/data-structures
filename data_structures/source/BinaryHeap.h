#pragma once

#include <cassert>
#include <iostream>

#include "Array.h"

//目前BinaryHeap类还依赖 T 支持比较、复制和默认构造
template <typename T>
class BinaryHeap {
private:
	int size;
	int capacity;
	Array<T> a;

private:
	/// <summary>
	/// <para>交换a和b</para>
	/// </summary>
	/// <param name="a">第一个参数</param>
	/// <param name="b">第二个参数</param>
	void swap(T& a, T& b) {
		T temp = b;
		b = a;
		a = temp;
	}

	/// <summary>
	/// <para>获得给定下标对应左孩子的下标</para>
	/// </summary>
	/// <param name="index">给定下标</param>
	/// <returns>对应左孩子的下标</returns>
	int leftChild(int index) { return 2 * index + 1; }

	/// <summary>
	/// <para>获得给定下标对应右孩子的下标</para>
	/// </summary>
	/// <param name="index">给定下标</param>
	/// <returns>对应右孩子的下标</returns>
	int rightChild(int index) { return 2 * index + 2; }

	/// <summary>
	/// <para>获得给定下标对应母节点的下标</para>
	/// </summary>
	/// <param name="index">给定下标</param>
	/// <returns>对应母节点的下标</returns>
	int parent(int index) { return (index - 1) / 2; }

	/// <summary>
	/// <para>当前类持有的数组调整容量</para>
	/// </summary>
	void resize() {
		Array<T> b((2 * size > 1 ? 2 * size : 1));
		for (int i = 0; i < size; i++) {
			b[i] = a[i];
		}
		a = b;//转移数组所有权
		capacity = a.getLength();
	}

	/// <summary>
	/// <para>add的辅助函数,维护堆性质</para>
	/// <para>从给定节点不断和母节点比较与交换</para>
	/// </summary>
	/// <param name="nowIndex">给定节点下标</param>
	void bubbleUp(int nowIndex) {
		int parentIndex = parent(nowIndex);
		while (nowIndex > 0) {
			if (a[parentIndex] <= a[nowIndex]) { return; }
			swap(a[parentIndex], a[nowIndex]);
			nowIndex = parentIndex;
			parentIndex = parent(parentIndex);
		}
	}

	/// <summary>
	/// <para>remove的辅助函数,维护堆性质</para>
	/// <para>从给定节点不断和孩子节点比较与交换</para>
	/// </summary>
	/// <param name="nowIndex">给定节点下标</param>
	void trickleDown(int index) {
		assert(index >= 0 && index < size);

		while (index >= 0 && index < size) {
			int leftChildIndex = leftChild(index);
			int rightChildIndex = rightChild(index);

			if (leftChildIndex >= size && rightChildIndex >= size) { return; }
			else if (leftChildIndex >= size || rightChildIndex >= size) {
				int childIndex = (leftChildIndex >= size ? rightChildIndex : leftChildIndex);
				if (a[index] > a[childIndex]) { 
					swap(a[index], a[childIndex]); 
					index = childIndex;
				}
				else { return; }
			}
			else {
				int samllestIndex = smallestIndex(index, leftChildIndex, rightChildIndex);
				if (samllestIndex == index) { return; }
				else if (samllestIndex == leftChildIndex) { swap(a[index], a[leftChildIndex]); }
				else { swap(a[index], a[rightChildIndex]); }
				index = samllestIndex;
			}
		}
	}

	/// <summary>
	/// <para>给三个下标进去，返回其中最小元素的下标</para>
	/// </summary>
	/// <param name="index1">元素1下标</param>
	/// <param name="index2">元素2下标</param>
	/// <param name="index3">元素3下标</param>
	/// <returns>最小元素的下标</returns>
	int smallestIndex(int index1, int index2, int index3) {
		int smallIndex = index1;

		if (a[index2] < a[smallIndex]) {
			smallIndex = index2;
		}
		if (a[index3] < a[smallIndex]) {
			smallIndex = index3;
		}
		return smallIndex;
	}

public:
	BinaryHeap(int m_capacity = 1)
		: size(0),capacity(m_capacity > 0 ? m_capacity : 1),a(capacity) {}

	BinaryHeap(const BinaryHeap&) = delete;

	BinaryHeap& operator=(const BinaryHeap&) = delete;

	/// <summary>
	/// <para>获得当前数组大小</para>
	/// </summary>
	/// <returns>数组的大小</returns>
	int getSize() const { return size; }

	/// <summary>
	/// <para>判断当前数组是否为空</para>
	/// </summary>
	/// <returns>bool值，判断当前数组是否为空</returns>
	bool isEmpty() const { return size == 0; }

	/// <summary>
	/// <para>添加值x</para>
	/// </summary>
	/// <param name="x">值x</param>
	/// <returns>bool值，判断添加是否成功</returns>
	bool add(T x) {
		if (size + 1 > capacity) { resize(); }
		a[size] = x;
		size++;
		bubbleUp(size - 1);
		return true;
	}

	/// <summary>
	/// <para>删除当前最小元素并返回该元素</para>
	/// <para>约定:当前堆非空</para>
	/// </summary>
	/// <returns>当前最小元素</returns>
	T remove() {
		assert(size > 0);

		T y = a[0];
		size--;

		if (size > 0) {
			a[0] = a[size];
			trickleDown(0);
		}

		if (3 * size < capacity) resize();
		return y;
	}

	/// <summary>
	/// <para>chatGPT写的打印函数</para>
	/// </summary>
	void print() {

		std::cout << "\n========== BinaryHeap ==========\n";

		std::cout << "size: " << size
			<< "  capacity: " << capacity << '\n';

		if (size == 0) {
			std::cout << "<empty heap>\n";
			std::cout << "================================\n";
			return;
		}

		// 1. 数组视图
		std::cout << "\nArray representation:\n";

		for (int i = 0; i < size; ++i) {
			std::cout << "[" << i << "]=" << a[i] << "  ";
		}

		std::cout << "\n\n";

		// 2. 树形层序视图
		std::cout << "Tree by levels:\n";

		int levelStart = 0;
		int levelEnd = 1;
		int level = 0;

		while (levelStart < size) {

			std::cout << "Level " << level << ": ";

			int end = (levelEnd < size ? levelEnd : size);

			for (int i = levelStart; i < end; ++i) {
				std::cout << "[" << i << "] "
					<< a[i] << "  ";
			}

			std::cout << '\n';

			levelStart = levelEnd;
			levelEnd = levelEnd * 2 + 1;

			++level;
		}

		// 3. 节点父子关系
		std::cout << "\nNode relations:\n";

		for (int i = 0; i < size; ++i) {

			int left = leftChild(i);
			int right = rightChild(i);

			std::cout << "[" << i << "] " << a[i];

			// 父节点
			std::cout << "  parent=";

			if (i == 0) {
				std::cout << "null";
			}
			else {
				int p = parent(i);
				std::cout << "[" << p << "] " << a[p];
			}

			// 左孩子
			std::cout << "  left=";

			if (left < size) {
				std::cout << "[" << left << "] " << a[left];
			}
			else {
				std::cout << "null";
			}

			// 右孩子
			std::cout << "  right=";

			if (right < size) {
				std::cout << "[" << right << "] " << a[right];
			}
			else {
				std::cout << "null";
			}

			std::cout << '\n';
		}

		std::cout << "================================\n";
	}
};