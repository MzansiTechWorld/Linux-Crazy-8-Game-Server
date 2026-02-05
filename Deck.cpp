#include "Deck.h"
#include "CardFactory.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

int getRandomNumber(int max) {
	if (max == 0)
		return 0;
	// Seed the random number generator with the current time
	std::srand(static_cast<unsigned int>(std::time(0)));

	// Generate a random number between 0 and max
	return std::rand() % (max);
}

Deck::Deck()
	: card(nullptr)
	, stockpile(new std::list<Card*>())
	, usedpile(new std::stack<Card*>())
{}

Deck::~Deck()
{
	stockpile->clear();
}

void Deck::GenerateStockPile()
{
	int card_number = 0;
	CardFactory produceCard;
	Type type;
	int number = 0;
	stockpile->clear();
	int a = 0, b = 0, c = 0, d = 0;
	while (card_number < 13)
	{
		for (int i = 0; i < 4; i++)
		{
			if (i == 0)
				type = Spade;
			else if (i == 1)
				type = Clover;
			else if (i == 2)
				type = Diamond;
			else
				type = Heart;
			card = produceCard.Create(card_number, type);
			if (card == nullptr) {
				std::cout << "nullptr!";
			}
			
			int max = int(stockpile->size());
			// TODO - randomize insertions
			int random = getRandomNumber(max);
			auto it = stockpile->begin();
			std::advance(it, random);
			if(card != nullptr)
				stockpile->insert(it, card);
		}
		card_number++;
	}
	std::cout << "\'Deck.cpp\': Line 52 - Success!\n";
}

void Deck::GenerateUsedPile(Card* card)
{
	usedpile->push(card);
}
// Function for adding cards from used pile to stock pile
void Deck::RegenerateStockPile()
{
	Card *top_card = usedpile->top();
	usedpile->pop();
	int const cards_used = int(usedpile->size());
	for (int i = 0; i < cards_used; i++)
	{
		int max = int(stockpile->size());
		int random = getRandomNumber(max);
		auto it = stockpile->begin();
		std::advance(it, random);
		card = usedpile->top();
		usedpile->pop();
		stockpile->insert(it, card);
	}
	usedpile->push(top_card);
	std::cout << "\'Deck.cpp\': Line 76 - Success!";
}

// Function to return top card from stock pile
Card* Deck::GiveCard()
{
	Card *top_card = stockpile->front();
	stockpile->pop_front();
	return top_card;
}