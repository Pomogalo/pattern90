#include <iostream>
#include <time.h>
#include <string>
using namespace std;


class Burger
{
private:
	string bun;
	int countBun = 0;
	string patty;
	int countPatty = 0;
	string chees;
	int countChees = 0;
	string veggies;
	int countVaggies = 0;
	string sause;
	int countSause = 0;
	string drink;
	int countDrink = 0;

public:
	void setBun(const string& bun)
	{
		countBun++;
		this->bun = bun;
	}
	void setPatty(const string& patty)
	{
		countPatty++;
		this->patty = patty;
	}
	void setChees(const string& chees)
	{
		countChees++;
		this->chees = chees;
	}
	void setVeggies(const string& veggies)
	{
		countVaggies++;
		this->veggies = veggies;
	}
	void setSause(const string& sause)
	{
		countSause++;
		this->sause = sause;
	}
	void setDrink(const string& drink)
	{
		countDrink++;
		this->drink = drink;
	}


	void showOrder() const {
		cout << "Состав бургера: " << endl;
		cout << "\t- Булочка: " << "x" << countBun << " " << bun << endl;
		cout << "\t- Котлета: " << "x" << countPatty << " " << patty << endl;
		cout << "\t- Сыр: " << "x" << countChees << " " << chees << endl;
		cout << "\t- Овощи: " << "x" << countVaggies << " " << veggies << endl;
		cout << "\t- Соус: " << "x" << countSause << " " << sause << endl;
		cout << "\t- Напиток: " << "x" << countDrink << " " << drink << endl;
	}
};

class BurgerBuilder
{
protected:
	Burger* burger = nullptr;
public:
	virtual ~BurgerBuilder() {}
	void createBurger() { if (burger == nullptr) burger = new Burger(); }

	Burger* getBurger() { return burger; }
	virtual void buildBun() = 0;
	virtual void buildPatty() = 0;
	virtual void buildChees() = 0;
	virtual void buildVeggies() = 0;
	virtual void buildSause() = 0;
	virtual void buildDrink() = 0;
};

class ClassicBurger : public BurgerBuilder
{
public:
	void buildBun() override { burger->setBun(" Классическая булка с кунжутом"); }
	void buildPatty() override { burger->setPatty(" Говяжья котлета"); }
	void buildChees() override { burger->setChees(" Чеддер"); }
	void buildVeggies() override { burger->setVeggies(" Салат, помидор, огурец"); }
	void buildSause() override { burger->setSause(" Кетчуп и майонез"); }
	void buildDrink() override { burger->setDrink(" Кола"); }
};

class VeganBurger : public BurgerBuilder
{
public:
	void buildBun() override { burger->setBun(" Цельнозерновая булка"); }
	void buildPatty() override { burger->setPatty(" Котлета из сои"); }
	void buildChees() override { burger->setChees(" Веганский сыр"); }
	void buildVeggies() override { burger->setVeggies("Авокадо, шпинат, грибы"); }
	void buildSause() override { burger->setSause(" Веганский майонез и горчица"); }
	void buildDrink() override { burger->setDrink(" Зеленый чай"); }
};

class SpicyBurger : public BurgerBuilder
{
public:
	void buildBun() override { burger->setBun(" Острая булка с перцем"); }
	void buildPatty() override { burger->setPatty(" Куриная котлета с чили"); }
	void buildChees() override { burger->setChees(" Пеппер джек"); }
	void buildVeggies() override { burger->setVeggies(" Салат, халапенью, лук"); }
	void buildSause() override { burger->setSause(" Острый соус"); }
	void buildDrink() override { burger->setDrink(" Водка 0.5л"); }
};

class Cashier
{
private:
	BurgerBuilder* builder;
public:
	void setBurger(BurgerBuilder* builder) { this->builder = builder; }
	Burger* assemble()
	{
		builder->createBurger();
		builder->buildBun();
		builder->buildPatty();
		builder->buildChees();
		builder->buildVeggies();
		builder->buildSause();
		builder->buildDrink();
		return builder->getBurger();
	}
};

int main()
{
	setlocale(LC_ALL, "ru");
	srand(time(0));
	Cashier cashier;

	ClassicBurger classicBurger;
	cashier.setBurger(&classicBurger);
	Burger* classicBuilder = cashier.assemble();
	classicBuilder->showOrder();

	VeganBurger veganBurger;
	cashier.setBurger(&veganBurger);
	Burger* veganBuilder = cashier.assemble();
	veganBuilder->showOrder();

	SpicyBurger spicyBurger;
	cashier.setBurger(&spicyBurger);
	Burger* spicyBuilder = cashier.assemble();
	spicyBuilder->showOrder();

	delete classicBuilder, veganBuilder;

}
