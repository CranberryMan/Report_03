#pragma once
#include <iostream>
#include <algorithm>

using namespace std;

class Item;

template <typename T>
class Inventory
{
public:
	Inventory();
	Inventory(int cap);
	Inventory(const Inventory<T>& other);
	~Inventory();

	void AddItem(const T& item);
	void RemoveLastItem();
	void Assign(const Inventory<T>& other);

public: // getter setter
	int getCap() const;
	int getSize() const;
	void setCap(int _n);
	void setSize(int _n);

	void PrintAllItems() const;
	void sortItem();

private:
	T* pItems_ = nullptr;
	int capacity_ = 0;
	int size_ = 0;

private : // private 함수
	void resize();
	bool compareValue(T a, T b);
};


template <typename T>
Inventory<T>::Inventory()
{
	this->setCap(10);
	pItems_ = new T[this->getCap()];
}

template <typename T>
Inventory<T>::Inventory(int _cap)
{
	_cap > 0 ? this->setCap(_cap) : this->setCap(1);
	pItems_ = new T[this->getCap()];
}

template <typename T>
Inventory<T>::Inventory(const Inventory<T>& other)
{
	setCap(other.getCap());
	setSize(other.getSize());
	pItems_ = new T[getSize()];

	for (int i = 0; i < getSize(); ++i) {
		pItems_[i] = other.pItems_[i]->clone();
	}
	cout << "인벤토리 복사 완료" << endl;
}

template <typename T>
void Inventory<T>::Assign(const Inventory<T>& other)
{
	if (pItems_ != nullptr)
	{
		for (int i = 0; i < getSize(); i++) {
			delete pItems_[i];
			pItems_[i] = nullptr;
		}
		delete[] pItems_;
		pItems_ = nullptr;
	}

	setCap(other.getCap());
	setSize(other.getSize());
	pItems_ = new T[getSize()];
	for (int i = 0; i < getSize(); ++i) {
		pItems_[i] = other.pItems_[i]->clone();
	}
	cout << "인벤토리 대입 완료" << endl;
}

template <typename T>
Inventory<T>::~Inventory()
{
	if (pItems_ != nullptr)
	{
		for (int i = 0; i < getSize(); i++) {
			delete pItems_[i];
			pItems_[i] = nullptr;
		}
		delete[] pItems_;
		pItems_ = nullptr;
	}
}

template <typename T>
int Inventory<T>::getCap() const
{
	return this->capacity_;
}

template <typename T>
int Inventory<T>::getSize() const
{
	return this->size_;
}

template <typename T>
void Inventory<T>::setSize(int _n)
{
	this->size_ = _n;
}

template <typename T>
void Inventory<T>::setCap(int _n)
{
	this->capacity_ = _n;
}

template <typename T>
void Inventory<T>::AddItem(const T& item)
{
	if (getSize() != getCap())
	{
		pItems_[getSize()] = item;
		setSize(getSize() + 1);
	}
	else
	{
		cout << "Inventory Full go to the resize!" << endl;
		resize();
		pItems_[getSize()] = item;
		setSize(getSize() + 1);
	}
}

template <typename T>
void Inventory<T>::RemoveLastItem()
{
	pItems_[getSize()-1] = nullptr;
	setSize(getSize() - 1);
}

template <typename T>
void Inventory<T>::PrintAllItems() const
{
	if (getSize() == 0)
	{
		cout << "비어있음" << endl;
		return;
	}
	for (int i = 0; i < getSize(); i++)
	{
		// Item의 PrintInfo()를 출력해야 함
	}
	for (int i = 0; i < size_; i++)
	{
		if (pItems_[i] != nullptr) {
			pItems_[i]->PrintInfo();
		}
	}
}

template <typename T>
void Inventory<T>::resize()
{
	int newCap = this->getCap() * 2;
	T* pTempItems_ = new T[newCap];
	setCap(newCap);

	for (int i = 0; i < getSize(); ++i) {
		pTempItems_[i] = pItems_[i]->clone();
	}

	if (pItems_ != nullptr)
	{
		for (int i = 0; i < getSize(); i++) {
			delete pItems_[i];
			pItems_[i] = nullptr;
		}
		delete[] pItems_;
		pItems_ = nullptr;
	}
	pItems_ = pTempItems_;
	cout << "리사이즈 완료 현재 최대 저장 공간 : " << this->getCap() << endl;
}

/// 아이템 가격순으로 정렬
template <typename T>
void Inventory<T>::sortItem()
{
	std::sort(this->pItems_, this->pItems_ + getSize(), [](T a, T b) {
		if (a && b) {
			return a->getValue() < b->getValue();
		}
	return false;
		});
}