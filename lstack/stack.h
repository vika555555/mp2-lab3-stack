#pragma once

#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
struct Node {
	T val;
	Node<T>* pNext;
};

template <typename T>
class LStack {
private: 
	Node<T>* pFirst;
public:
	LStack() { pFirst = nullptr; }

	LStack(const LStack& ls) {
		if (ls.pFirst == nullptr) pFirst = nullptr;
		else {
			pFirst = new Node<T>;
			pFirst->val = ls.pFirst->val;
			pFirst->pNext = nullptr;

			Node<T>* prev = pFirst;
			Node<T>* curr = ls.pFirst->pNext;

			while (curr != nullptr) {
				Node<T>* pNew = new Node<T>;
				pNew->val = curr->val;
				pNew->pNext = nullptr;
				prev->pNext = pNew;
				curr = curr->pNext;
				prev = prev->pNext;
			}
		}
	}

	LStack(LStack&& ls) noexcept {
		pFirst = ls.pFirst;
		ls.pFirst = nullptr;
	}

	~LStack() {
		Node<T>* tmp = pFirst, *del = nullptr;
		while (tmp != nullptr) {
			del = tmp;
			tmp = tmp->pNext;
			delete del;
		} 
		pFirst = nullptr;
	}

	LStack& operator=(const LStack& ls) {
		if (this != &ls) {
			Clr();
			if (ls.pFirst != nullptr) {
				pFirst = new Node<T>;
				pFirst->val = ls.pFirst->val;
				pFirst->pNext = nullptr;

				Node<T>* prev = pFirst;
				Node<T>* curr = ls.pFirst->pNext;

				while (curr != nullptr) {
					Node<T>* pNew = new Node<T>;
					pNew->val = curr->val;
					pNew->pNext = nullptr;
					prev->pNext = pNew;
					curr = curr->pNext;
					prev = prev->pNext;
				}
			}
		}
		return *this;
	}

	LStack& operator=(LStack&& ls) noexcept {
		if (this != &ls) {
			Clr();
			pFirst = ls.pFirst;
			ls.pFirst = nullptr;
		}
		return *this;
	}

	bool operator==(const LStack& ls) const {
		Node<T>* u = pFirst;
		Node<T>* v = ls.pFirst;
		while (u != nullptr && v != nullptr) {
			if (u->val != v->val) return 0;
			u = u->pNext;
			v = v->pNext;
		}
		return u == nullptr && v == nullptr;
	}
	bool operator!=(const LStack& ls) const {
		return !(*this == ls);
	}

	bool IsEmpty() const { return pFirst == nullptr; }
	bool IsFull() const {
		Node<T>* p = new Node<T>;
		if (p != nullptr) {
			delete p;
			return 0;
		}
		else return 1;
	}

	T top() const {
		if (IsEmpty()) throw runtime_error("Stack is empty");
		return pFirst->val;
	}

	void push(T el) {
		Node<T>* pNew = new Node<T>;
		pNew->pNext = pFirst;
		pNew->val = el;
		pFirst = pNew;
	}

	T pop() {
		if (IsEmpty()) throw runtime_error("Stack is empty");
		Node<T>* tmp = pFirst;
		T res = tmp->val;
		pFirst = pFirst->pNext;
		delete tmp;
		return res;
	}

	void Clr() {
		while (pFirst != nullptr) {
			Node<T>* tmp = pFirst;
			pFirst = pFirst->pNext;
			delete tmp;
		}
	}
};