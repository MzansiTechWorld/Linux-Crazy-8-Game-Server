#include "CardFactory.h"

Card* CardFactory::Create(int n, Type type)
{
	Card* card;
	switch (n)
	{
		case 0: 
			card = new Ace(type);
			card->setName("Ace");
			break;

		case 1:
			card = new Two(type);
			card->setName("Two");
			break;

		case 2:
			card = new Three(type);
			card->setName("Three");
			break;

		case 3:
			card = new Four(type);
			card->setName("Four");
			break;

		case 4:
			card = new Five(type);
			card->setName("Five");
			break;

		case 5:
			card = new Six(type);
			card->setName("Six");
			break;

		case 6:
			card = new Seven(type);
			card->setName("Seven");
			break;

		case 7:
			card = new Eight(type);
			card->setName("Eight");
			break;

		case 8:
			card = new Nine(type);
			card->setName("Nine");
			break;

		case 9:
			card = new Ten(type);
			card->setName("Ten");
			break;

		case 10:
			card = new Jack(type);
			card->setName("Jack");
			break;

		case 11:
			card = new Queen(type);
			card->setName("Queen");
			break;

		case 12:
			card = new King(type);
			card->setName("King");
			break;

		default:
			card = nullptr;
	}
	return card;
}
