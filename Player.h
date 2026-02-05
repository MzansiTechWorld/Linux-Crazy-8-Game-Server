#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <cstring>

class Player
{
private:
	std::string IP;
	std::string username;
	int Client_Socket;
public:
	Player();
	Player(std::string ip, std::string usr, int socket);
	
	// Setters
	void setUsername(std::string usr);
	
	// Getters
	std::string getIP() const;
	std::string getUsername() const;
	int getClientSocket() const;
	
};

#endif