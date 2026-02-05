#ifndef SERVER_H
#define SERVER_H

#include <vector>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <arpa/inet.h>  // For inet_ntop
#include <mutex>
#include <atomic>
#include <thread>
#include "GameSystem.h"

class Server {
public:
	Server(int port);
	~Server();
	void start();
	
private:
	void handleClient(int client_socket, sockaddr_in client_addr);
	std::string receiveBytes(int client_socket, char buffer[]);
	void sendMessage(int client_socket, const std::string &message);
	void broadcastMessage(const std::string &message);						// Broadcast to all
	void broadcastMessageE(const std::string &message, int client_socket);	// Broadcast to all exluding 'client_socket'
	bool isAllJoined();
	void warning(const std::string& message);
	void critical(const std::string& message);
	void information(const std::string& message);
	void network(const std::string& message);
	
	int server_socket;
	int port;
	const int BUFFER_SIZE = 4096;
	GameSystem game;
	std::atomic<int> clients_connected;
	std::mutex players_mutex;
	//Player players[8];
	std::list<Player*>* players;
	std::vector<std::thread> client_threads;
	std::once_flag start_game_flag;
};

#endif