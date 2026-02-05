#pragma once
#include "Cards.h"
#include <stack>
#include <list>

class Deck
{
public:
	Deck();
	~Deck();
	void GenerateStockPile();
	void GenerateUsedPile(Card *card);
	void RegenerateStockPile();

	Card* GiveCard();
private:
	Card *card;
	std::list<Card*>* stockpile;
	std::stack<Card*>* usedpile;

};

