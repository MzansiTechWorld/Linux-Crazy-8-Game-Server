#pragma once
#include "Player.h"
#include "Deck.h"

class GameSystem
{
public:
	GameSystem();
	GameSystem(int player_count);
	void Start();
	void Start(std::list<Player*>*&);
	void DisplayPlayerCards();
	std::string getPlayerCards();
	void RemovePlayer(Player *p);

	bool PlayerMove(std::list<Player*>::iterator, Card*);
	bool PlayerDraw(std::list<Player*>::iterator, Card*);

private:
	Deck* deck;
	int number_of_players;
	std::list<Player*>* players;
};

