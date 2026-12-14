#pragma once

#include <iostream>
using namespace std;

const int MAX_CONT_SIZE = 100000000;

template <typename T>
class Container {
	int size, count;
	T* ms;
public:
	Container(int _size = 100) {
		if (_size <= 0) throw out_of_range("Size less than 0");
		if (_size >= MAX_CONT_SIZE) throw out_of_range("Size exceeds maximum limit");
		size = _size;
		count = 0;
		ms = new T[size];
	}
	~Container() {
		if (ms) delete[] ms; count = 0; size = 0;
	}
	Container(const Container& c) :size(c.size), count(c.count) {
		ms = new T[size];
		for (int i = 0; i < count; i++) ms[i] = c.ms[i];
	}
	Container(Container&& c) noexcept {
		size = c.size; ms = c.ms; count = c.count;
		c.size = 0; c.ms = nullptr; c.count = 0;
	}

	friend ostream& operator<<(ostream& out, const Container<T>& c) {
		for (int i = 0; i < c.count; i++) {
			out << c.ms[i] << " ";
		}return out;
	}
	friend istream& operator>>(istream& in, Container<T>& c) {
		for (int i = 0; i < c.count; i++) {
			in >> c.ms[i];
		}return in;
	}

	Container<T>& operator=(const Container<T>& c) {
		if (this != &c) {
			if (size != c.size) {
				size = c.size;
				delete[] ms;
				ms = new T[size];
			}
			count = c.count;
			for (int i = 0; i < count; i++) ms[i] = c.ms[i];
		} return *this;
	}

	Container<T>& operator=(Container&& c) noexcept {
		if (this != &c) {
			size = c.size;
			count = c.count;
			delete[] ms;
			ms = c.ms;
			c.ms = nullptr;
			c.size = 0;
			c.count = 0;
		}return *this;
	}

	bool operator==(const Container& c) const {
		if (count != c.count) return 0;
		for (int i = 0; i < count; i++) {
			if (ms[i] != c.ms[i]) return 0;
		}
		return 1;
	}

	bool operator !=(const Container& c) const {
		return !(*this == c);
	}
	
	T& operator[](const int a) {
		if (a < 0 || a >= count) throw "Index out of range";
		return ms[a];
	}

	const T& operator[](const int a) const {
		if (a < 0 || a >= count) throw "Index out of range";
		return ms[a];
	}

	void pushback(const T& a) {
		if (size == count) {
			int new_s = (size == 0) ? 1 : size * 2;
			T* m = new T[new_s];
			for (int i = 0; i < count; i++) m[i] = ms[i];
			delete[] ms;
			ms = m;
			size = new_s;
		}
		ms[count] = a;
		count++;
	}

	T& back() {
		if (count == 0) throw "Container is Empty";
		return ms[count - 1];
	}

	const T& back() const {
		if (count == 0) throw "Container is Empty";
		return ms[count - 1];
	}

	void Clr() noexcept {
		count = 0;
	}

	bool IsEmpty() const { return count == 0; }
	int get_count() const { return count; }
};
