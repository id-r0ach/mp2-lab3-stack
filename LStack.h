#pragma once


template <typename T>
struct Node {
	T val;
	Node<T>* pNext;
};


template <typename T>
class LStack {
	Node<T>* pFirst;
public:
	LStack() : pFirst(nullptr) {}
	~LStack() {
		Node<T>* tmp = pFirst;
		Node<T>* del = nullptr;
		while (tmp != nullptr) {
			del = tmp;
			tmp = tmp->pNext;
			delete del;
		}
		pFirst = nullptr;
	}

	T top() {
		if (pFirst == nullptr) { throw "Error"; }
		return pFirst->val;
	}
	void push(const T& elem) {
		Node<T>* pNew = new Node<T>;
		pNew->val = elem;
		pNew->pNext = pFirst;
		pFirst = pNew;
	}
	T pop() {
		if (pFirst == nullptr) { throw "Error"; }
		Node<T>* tmp = pFirst;
		T res = pFirst->val;
		pFirst = pFirst->pNext;
		delete tmp;
		return res;
	}

	bool isEmpty() const noexcept { return !(bool)pFirst; }
	bool isFull() {
		Node<T>* p = new Node<T>;
		if (p != nullptr) {
			delete p;
			return false;
		}
		else { return true; }
	}

	LStack (const LStack<T>& ls) {
		if (ls.pFirst == nullptr) {
			pFirst = nullptr;
		}
		else {
			pFirst = new Node<T>;
			pFirst->val = ls.pFirst->val;
			pFirst->pNext = nullptr;
			Node<T>* prev = pFirst;
			Node<T>* pcur = ls.pFirst->pNext;
			Node<T>* pNew;
			while (pcur != nullptr) {
				pNew = new Node<T>;
				pNew->val = pcur->val;
				pNew->pNext = nullptr;
				prev->pNext = pNew;
				pcur = pcur->pNext;
				prev = prev->pNext;
			}
		}
	}

	LStack& operator=(const LStack<T>& ls) {
		if (this == &ls) {
			return *this;
		}
		// Удаление списка от this
		Node<T>* tmp = pFirst;
		Node<T>* del = nullptr;
		while (tmp != nullptr) {
			del = tmp;
			tmp = tmp->pNext;
			delete del;
		}
		LStack<T> ls_res;
		if (ls.pFirst == nullptr) {
			this->pFirst = nullptr;
			return *this;
		}
		ls_res.pFirst = new Node<T>;
		ls_res.pFirst->val = ls.pFirst->val;
		Node<T>* prev = ls_res.pFirst;
		Node<T>* pcur = ls.pFirst->pNext;
		Node<T>* pNew;
		while (pcur != nullptr) {
			pNew = new Node<T>;
			pNew->val = pcur->val;
			pNew->pNext = nullptr;
			prev->pNext = pNew;
			pcur = pcur->pNext;
			prev = prev->pNext;
		}

		pFirst = ls_res.pFirst;
		ls_res.pFirst = nullptr;
		return *this;
	}


};

