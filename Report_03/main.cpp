#include <iostream>
#include <vector>
#include "Inventory.h"

using namespace std;

class Item 
{
protected:
	std::string name;
	int value;
public:

	Item(std::string s, int v) : name(s), value(v) {}
	virtual void PrintInfo() = 0;
	virtual Item* clone() const = 0; // 깊은 복사를 위해 clone 순수 가상 함수 생성
	virtual ~Item() {}
	int getValue()
	{
		return value;
	}
};

class Weapon : public Item
{
public:
	Weapon(std::string s, int v) : Item(s, v) {}
	void PrintInfo() override
	{
		cout << "[무기 이름 :" << this->name << ", 가격 : " << this->value << "G]" << endl;
	}
	Weapon* clone() const override
	{
		return new Weapon(*this);
	}
};

class Potion : public Item
{
public:
	Potion(string s, int v) : Item(s, v) {}
	void PrintInfo() override
	{
		cout << "[포션 이름 :" << this->name << ", 가격 : " << this->value << "G]" << endl;
	}
	Potion* clone() const override
	{
		return new Potion(*this);
	}
};

int main()
{
	Inventory<Item*> a;
	cout << "초기 최대 용량 :" << a.getCap() << endl;
	cout << "현재 가진 아이템 : " << a.getSize() << endl;
	a.AddItem(new Weapon("Bronze Sword", 1));	// 1
	a.AddItem(new Weapon("Bronze Sword", 5));	// 2
	a.AddItem(new Weapon("Bronze Sword", 3));	// 3
	a.AddItem(new Potion("HP Potion", 2));		// 4
	a.AddItem(new Weapon("Bronze Sword", 4));	// 5
	a.AddItem(new Potion("HP Potion", 9));		// 6
	a.AddItem(new Weapon("Bronze Sword", 7));	// 7
	a.AddItem(new Potion("MP Potion", 8));		// 8
	a.AddItem(new Weapon("Bronze Sword", 6));	// 9
	a.AddItem(new Weapon("Bronze Sword", 100));	// 10
	a.AddItem(new Weapon("Bronze Sword", 100));	// 11 <-- RESIZE 발생!
	a.AddItem(new Weapon("Bronze Sword", 100));	// 12
	a.AddItem(new Weapon("Bronze Sword", 100));	// 13
	a.RemoveLastItem();							// 가장 뒤 아이템 삭제되나 확인용
	a.RemoveLastItem();							// 가장 뒤 아이템 삭제되나 확인용
	a.PrintAllItems();							// 첫 출력 총 11개의 아이템이 출력 됨
	cout << a.getSize() << endl;				// 현재 사이즈가 11이 맞나 보여주는 용
	a.sortItem();								// 가격순 Sort 시작
	cout << " ---------가격 정렬--------- " << endl;
	a.PrintAllItems();							// 가격순 정렬이 제대로 이뤄졌는지 확인
	cout << " --------------------------- " << endl;
	Inventory<Item*> b(a);						// 복사 생성자 확인
	b.PrintAllItems();

	Inventory<Item*> c;
	cout << "대입 생성자 정상 동작 확인 시작! 인벤토리 C 새로 생성\n";
	cout << "C의 현재 최대 용량 : " << c.getCap() << endl;
	cout << "C가 가진 아이템 갯수 : " << c.getSize() << endl;
	c.AddItem(new Weapon("C에 아이템을 하나 추가했습니다", 100));
	c.PrintAllItems(); // 현재 C가 가진 아이템이 하나인것을 보여주는 용도
	cout << "대입 시작!!!!!!!!!!!\n";
	c.Assign(b);
	cout << "인벤토리 C에 A를 복사한 B를 대입한 결과" << endl;
	c.PrintAllItems();
	return 0;
}