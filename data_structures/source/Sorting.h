#pragma once

#include <cassert>
#include <random>

#include "Array.h"
#include "BinaryHeap.h"


namespace sorting {

	/// <summary>
	/// <para>交换a和b的值</para>
	/// </summary>
	/// <typeparam name="T">a和b的数据类型</typeparam>
	/// <param name="a">第一个参数a</param>
	/// <param name="b">第二个参数b</param>
	template <typename T>
	void swap(T& a, T& b) {
		T temp = a;
		a = b;
		b = temp;
	}

	/// <summary>
	/// <para>从[a,b]中获得一个随机数</para>
	/// </summary>
	/// <param name="min">下界a</param>
	/// <param name="max">上界b</param>
	/// <returns>一个int随机数</returns>
	inline int getRandomNumber(int min, int max) {
		static std::mt19937 gen(std::random_device{}());// 使用 static 第一次调用时初始化，之后复用
		std::uniform_int_distribution<int> dist(min, max);
		return dist(gen);
	}

	/// <summary>
	/// <para>比较函数</para>
	/// <para>a &lt; b返回-1，a=b返回0，a &gt; b返回1</para>
	/// <para>比较的两个对象之间需要定义"&lt;"运算符</para>
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="a">第一个比较参数a</param>
	/// <param name="b">第二个比较参数b</param>
	/// <returns>一个int数值确定a与b之间的比较结果</returns>
	template <typename T>
	int compare(const T& a, const T& b) {
		if (b < a) { return 1; }
		else if (a < b) { return -1; }
		else { return 0; }
	}

	namespace mergeSorting {

		/// <summary>
		/// <para>将一个数组的一部分按顺序复制到另一个数组去，[start,end)</para>
		/// </summary>
		/// <typeparam name="T">数组内部元素类型</typeparam>
		/// <param name="start">复制的起始下标</param>
		/// <param name="end">复制的终止下标</param>
		/// <param name="sourceArray">源数组</param>
		/// <param name="targetArray">目标数组</param>
		template <typename T>
		void copyOfRange(int start, int end, const Array<T>& sourceArray, Array<T>& targetArray) {
			int targetIndex = 0;
			for (int i = start; i < end; i++) {
				targetArray[targetIndex] = sourceArray[i];
				targetIndex++;
			}
		}

		/// <summary>
		/// <para>将数组a1与a2合并到数组a中去</para>
		/// <para>由于使用了compare,要求数组元素间定义了 &lt; 运算符</para>
		/// </summary>
		/// <typeparam name="T">数组元素类型</typeparam>
		/// <param name="a1">第一个数组</param>
		/// <param name="a2">第二个数组</param>
		/// <param name="a">合并后的数组</param>
		template <typename T>
		void merge(Array<T>& a1, Array<T>& a2, Array<T>& a) {
			int a1Index = 0;
			int a2Index = 0;
			for (int i = 0; i < a.getLength(); i++) {
				if (a1Index == a1.getLength()) {
					a[i] = a2[a2Index];
					a2Index++;
				}
				else if (a2Index == a2.getLength()) {
					a[i] = a1[a1Index];
					a1Index++;
				}
				else if (compare(a1[a1Index], a2[a2Index]) <= 0) {
					a[i] = a1[a1Index];//升序排列
					a1Index++;
				}
				else {
					a[i] = a2[a2Index];
					a2Index++;
				}
			}
		}

		/// <summary>
		/// <para>归并排序函数</para>
		/// <para>将给定的数组升序排列</para>
		/// <para>由于使用了compare,要求数组元素间定义了 &lt; 运算符</para>
		/// </summary>
		/// <typeparam name="T">数组元素的数据类型</typeparam>
		/// <param name="a">给定的数组a</param>
		template <typename T>
		void mergeSort(Array<T>& a) {
			if (a.getLength() <= 1) { return; }
			Array<T> a1(a.getLength() / 2);
			Array<T> a2(a.getLength() - a.getLength() / 2);
			copyOfRange(0, a.getLength() / 2, a, a1);
			copyOfRange(a.getLength() / 2, a.getLength(), a, a2);
			mergeSort(a1);
			mergeSort(a2);
			merge(a1, a2, a);
		}
	};

	namespace quickSorting {
		/// <summary>
		/// <para>快速排序[start , end)</para>
		/// </summary>
		/// <typeparam name="T">数组元素的数据类型</typeparam>
		/// <param name="a">数组</param>
		/// <param name="start">开始下标start</param>
		/// <param name="end">结束下标end</param>
		template <typename T>
		void quickSortHelper(Array<T>& a , int start , int end) {
			if (end - start <= 1) { return; }

			int lt = start - 1;
			int now = start;
			int gt = end;

			assert(start <= end - 1);

			T x = a[getRandomNumber(start, end - 1)];

			//区域划分 [start,lt+1)小于x , [lt+1,now)等于x,[now,gt)未确定,[gt , end)大于x
			//a[now]<x,则lt++扩大小于区域，然后交换a[now]和a[lt](就是now与原来的小于区域右边第一个元素交换，然后扩展区域)
			//同理得其他
			while (now < gt) {
				if (compare(a[now], x) < 0) {
					lt++;
					swap(a[lt], a[now]);
					now++;
				}
				else if (compare(a[now], x) == 0) { now++; }
				else{
					gt--;
					swap(a[gt], a[now]);
				}
			}
			quickSortHelper(a, start, lt + 1);
			quickSortHelper(a, gt, end);
			return;
		}

		/// <summary>
		/// <para>快速排序[start , end)</para>
		/// <para>说到底只是包了一层，省略重复需要的数组范围参数</para>
		/// </summary>
		/// <typeparam name="T">数组内元素的数据类型</typeparam>
		/// <param name="a">数组a</param>
		template <typename T>
		void quickSort(Array<T>& a) {
			quickSortHelper(a, 0, a.getLength());
		}
	};

	namespace heapSorting {
		template <typename T>
		void heapSort(Array<T>& a) {
			BinaryHeap<T> heap;
			for (int i = 0; i < a.getLength(); i++) {
				heap.add(a[i]);
			}
			for (int i = 0; i < a.getLength(); i++) {
				a[i] = heap.remove();
			}
		}
	};
};