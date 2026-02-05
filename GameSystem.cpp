#include "GameSystem.h"

GameSystem::GameSystem()
	: deck(new Deck())
	, players(new std::list<Player*>())
{}

GameSystem::GameSystem(int player_count)
	: deck(new Deck())
	, number_of_players(player_count)
	, players(new std::list<Player*>())
{}

void GameSystem::Start()
{
	// Set player names
	for (int i = 0; i < number_of_players; i++)
	{
		std::string name;
		std::cout << "Player " << i + 1 << " name: ";
		std::cin >> name;
		Player *player = new Player(name);
		players->push_back(player);
	}

	// Create cards
	try {
		deck->GenerateStockPile();
	}
	catch (std::exception e)
	{
		// Catch and handle the exception
		std::cerr << "Exception caught: " << e.what() << std::endl;
		return;
	}

	// Deal cards
	try {
		std::list<Player*>::iterator it = players->begin();
		while (it != players->end())
		{
			Player *p = *it;
			for (int i = 0; i < 8; i++)
			{
				p->DrawCard(deck->GiveCard());
			}
			//std::advance(it, 1);
			it++;
		}
		DisplayPlayerCards();
	}
	catch (std::exception e)
	{
		// Catch and handle the exception
		std::cerr << "Exception caught: " << e.what() << std::endl;
		return;
	}


}

void GameSystem::Start(std::list<Player*>*& p)
{
	players = p;
	number_of_players = players->size();
	//std::cout << "Number of players: " << number_of_players << std::endl;
	// Create cards
	try {
		deck->GenerateStockPile();
	}
	catch (std::exception e)
	{
		// Catch and handle the exception
		std::cerr << "Exception caught: " << e.what() << std::endl;
		return;
	}

	// Deal cards
	try {
		std::list<Player*>::iterator it = players->begin();
		while (it != players->end())
		{
			Player *p = *it;
			for (int i = 0; i < 8; i++)
			{
				p->DrawCard(deck->GiveCard());
			}
			//std::advance(it, 1);
			it++;
		}
		// DisplayPlayerCards();
	}
	catch (std::exception e)
	{
		// Catch and handle the exception
		std::cerr << "Exception caught: " << e.what() << std::endl;
		return;
	}
}

void GameSystem::DisplayPlayerCards()
{
	// Display each card held by each player
	for (auto& player : *players) {
		player->DisplayInformation();
	}
}

std::string GameSystem::getPlayerCards()
{
	std::string cards = "";
	// Display each card held by each player
	for (auto& player : *players) {
		cards += player->getInformation();
	}
	return cards;
}

void GameSystem::RemovePlayer(Player *p)
{
	// Find and remove player2
	for (auto it = players->begin(); it != players->end(); ++it) {
		if (*it == p)
		{
			// TODO - IF PLAYER HAS ANY CARDS, ADD THEM TO THE DECK, RESHUFFLE AND THEN REMOVE THE PLAYER
			players->erase(it);
			break;  // Exit the loop once player2 is found and removed
		}
	}
}

bool GameSystem::PlayerMove(std::list<Player*>::iterator, Card*)
{
	return true;
}

bool GameSystem::PlayerDraw(std::list<Player*>::iterator, Card*)
{
	return true;
}


