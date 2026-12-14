#pragma once


template <typename T>
struct Node {
	T val;
	Node<T>* pNext = nullptr;
};


template <typename T>
class LStack {
	Node<T>* pFirst;
public:
	LStack() : pFirst(nullptr) {}
	LStack(int) : pFirst(nullptr) {}
	~LStack() {
		this->clear();
	}

	void clear() {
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

	bool IsEmpty() const noexcept { return !(bool)pFirst; }
	bool IsFull() {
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
		this->clear();
		if (ls.pFirst == nullptr) {
			this->pFirst = nullptr;
			return *this;
		}
		LStack<T> ls_res;
		ls_res.pFirst = new Node<T>;
		ls_res.pFirst->val = ls.pFirst->val;
		ls_res.pFirst->pNext = nullptr;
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

