#pragma once
#include <iostream>

enum Type
{
	Spade,
	Clover,
	Diamond,
	Heart
};

class Card
{
public:
	Card();
	Card(Type type);
	virtual void setName(std::string);
	virtual std::string getName();

	Type shape;
private:
	std::string name;
};

