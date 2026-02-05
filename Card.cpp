#include "Card.h"

Card::Card()
{
	shape = Clover;
}

Card::Card(Type type)
{
	shape = type;
}

void Card::setName(std::string cn)
{
	name = cn;
}

std::string Card::getName()
{
	return name;
}
