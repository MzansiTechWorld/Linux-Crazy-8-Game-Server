#pragma once
#include "Cards.h"

class CardFactory
{
public:
	Card* Create(int n, Type type);
};

