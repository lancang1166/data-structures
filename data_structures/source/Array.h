#pragma once
#include <iostream>
#include <cassert>
#include <initializer_list>

template <typename T>
class Array {
private:
	T* point;
	int length;

private:
	T* begin() { return point; }

	void swap(T& a, T& b) {
		T temp = a;
		a = b;
		b = temp;
	}

public:
	Array(int m_length) 
		:length(m_length) { 
		assert(length >= 0);
		point = new T[length]();//这里的"()"就是将值初始化了
	}

	Array(std::initializer_list<T> init) 
		:length((int)init.size()){
		point = new T[init.size()];
		int arrayIndex = 0;
		for (auto x:init) {
			point[arrayIndex] = x;
			arrayIndex++;
		}
	}

	~Array() { delete[] point; }

	T& operator[] (const int number) {
		assert(number >= 0 && number < length);
		return point[number];
	}

	const T& operator[] (const int number) const {
		assert(number >= 0 && number < length);
		return point[number];
	}

	Array<T>& operator=(Array<T>& other) {
		if (this == &other) {
			return *this;
		}

		if (point != nullptr) {delete[] point;}
		point = other.point;
		other.point = nullptr;
		length = other.length;
		return *this;
	}

	void reverse() {
		for (int i = 0; i < length / 2; i++) {
			swap(point[i], point[length - 1 - i]);
		}
	}

	int getLength() { return length; }
	int getLength() const { return length; }

	void print(bool haveSize = false , bool haveHead = false, int size = 0, int head = 0) {
		if (haveHead&&!haveSize) {
			for (int i = 0; i < head; i++) {
				std::cout << point[i] << "  ";
			}
			std::cout << " -> ";
			for (int i = head; i < length; i++) {
				std::cout << point[i] << "  ";
			}
		}

		if (haveSize&&!haveHead) {
			for (int i = 0; i < size; i++) {
				std::cout << point[i] << "  ";
			}
			std::cout << "| ";
			for (int i = size; i < length; i++) {
				std::cout << point[i] << "  ";
			}
		}

		if (!haveHead && !haveSize) {
			for (int i = 0; i < length; i++) {
				std::cout << point[i] << "  ";
			}
		}

		if (haveHead && haveSize) {
			if (head + size > length) {
				for (int i = 0; i < size - (length - head); i++) {
					std::cout << point[i] << "  ";
				}
				std::cout << "| ";
				for (int i = size - (length - head); i < head; i++) {
					std::cout << point[i] << "  ";
				}
				std::cout << " -> ";
				for (int i = head; i < length; i++) {
					std::cout << point[i] << "  ";
				}
			}
			else {
				for (int i = 0; i < head; i++) {
					std::cout << point[i] << "  ";
				}
				std::cout << " -> ";
				for (int i = head; i < head + size; i++) {
					std::cout << point[i] << "  ";
				}
				std::cout << "| ";
				for (int i = head + size; i < length; i++) {
					std::cout << point[i] << "  ";
				}
			}
		}
	}
};
