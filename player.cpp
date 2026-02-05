#include "Player.h"
#include <iterator>
#include <iostream>

Player::Player()
	: username("")
	, cards_on_hand(0)
{}

Player::Player(std::string n)
	: username(n)
	, cards_on_hand(0)
{}

Player::Player(std::string _id, std::string usr, int socket)
	: id(_id)
	, username(usr)
	, Client_Socket(socket)
	, cards_on_hand(0)
{}

void Player::DrawCard(Card *card)
{
	player_cards.push_back(card);
	cards_on_hand++;
}

void Player::DisplayInformation()
{
	std::cout << "Player username: " << username << std::endl;
	std::cout << "Cards in possession: " << cards_on_hand << std::endl;
	std::cout << "Cards: ";
	for (auto& cd : player_cards)
	{
		std::cout << "\t" << cd->getName() << " of ";
		switch (cd->shape)
		{
			case 0: std::cout << "Spade";
				break;
			case 1: std::cout << "Clover";
				break;
			case 2: std::cout << "Diamond";
				break;
			case 3: std::cout << "Heart";
				break;
		}
	}
	std::cout << std::endl;
}

std::string Player::getInformation()
{
	
	std::string information = "Player username: " + username + "\n";
	information += "Cards in possession: " + std::to_string(cards_on_hand) + "\n";
	information += "Cards: ";
	for (auto& cd : player_cards)
	{
		information += "\t" + cd->getName() + " of ";
		switch (cd->shape)
		{
			case 0: information += "Spade\n";
				break;
			case 1: information += "Clove\n";
				break;
			case 2: information += "Diamond\n";
				break;
			case 3: information += "Heart\n";
				break;
		}
	}
	information +="\n";
	return information;
}

void Player::Join(bool b)
{
    joined = b;
    //std::cout << username << " status changed to `Ready`\n";
}

bool Player::isJoined() const
{
    return joined;
}

bool Player::operator==(const Player& other) const
{
	return this->id == other.id;
}

Card* Player::PlayCard(int pos)
{
	auto it = player_cards.begin();
	std::advance(it, pos);
	Card *cd = *it;
	player_cards.erase(it);
	return cd;
}

void Player::setUsername(std::string usr)
{
	username = usr;
}

std::string Player::getID() const { return id; }

std::string Player::getUsername() const { return username; }

std::string Player::getCards() const
{
	// Format
	// {`Shape` `Number`}
	std::string cards = "";
	for (auto& cd : player_cards)
	{
		cards += "{" + cd->getName() + ",";
		switch (cd->shape)
		{
			case 0: cards += "Spade}";
				break;
			case 1: cards += "Clover}";
				break;
			case 2: cards += "Diamond}";
				break;
			case 3: cards += "Heart}";
				break;
		}
	}
	cards += "\n";
	return cards;
}

int Player::getClientSocket() const { return Client_Socket; }








