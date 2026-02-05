#include "Server.h"
#include "Output.h"

Server::Server(int port)
    : port(port)
    , clients_connected(0) 
    , players(new std::list<Player*> ())
{
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) 
    {
        throw std::runtime_error("Can't create socket!");
    }

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == -1) 
    {
        throw std::runtime_error("Can't bind to IP/port");
    }

    if (listen(server_socket, SOMAXCONN) == -1) 
    {
        throw std::runtime_error("Can't listen!");
    }

    Output::information("Listening on port " + std::to_string(port) + "...\n");
}

Server::~Server()
{
    for (auto& t : client_threads) 
    {
        if (t.joinable()) 
        {
            t.join();
        }
    }
    close(server_socket);
}

void Server::start() 
{
    Output::information("Clients connected: " + std::to_string(clients_connected) + "\n");

    while (true) 
    {
        sockaddr_in client_addr;
        socklen_t client_size = sizeof(client_addr);
        int client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_size);

        if (client_socket == -1) 
        {
            std::cerr << "Problem with client connecting!" << std::endl;
            continue;
        }

        Output::network("Client connected!\n");
        client_threads.emplace_back(&Server::handleClient, this, client_socket, client_addr);
    }
}

void Server::handleClient(int client_socket, sockaddr_in client_addr) 
{
    clients_connected++;
    // Check if maximum number of players exceeded
    if (clients_connected > 8) 
    {
        clients_connected--;
        close(client_socket);
        return;
    }
    
    // Get client IP address
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);

    // Receive client username
    char buffer[BUFFER_SIZE];
    std::string Usr = receiveBytes(client_socket, buffer);
    Player *player = new Player(client_ip, Usr, client_socket);
    
    // Send a welcome message to the client
    sendMessage(client_socket, "Welcome to the server, " + player->getUsername() + "!\n");
    
    // Send list of players in lobby to new client
	{
		std::lock_guard<std::mutex> guard(players_mutex);
		for (const auto& player : *players)
		{
		    std::string str = player->getUsername() + "\tstatus: ";
		    if (player->isJoined())
		    {
		        sendMessage(client_socket, player->getUsername() + " joined\n");
		    	Output::information(str + "Ready\n");
		    }
		    else
		    {
		        sendMessage(client_socket, player->getUsername() + " idle\n");
		    	Output::information(str + "Ready\n");
			}
		}
	}
    // Safely add client to list of players
    {
        std::lock_guard<std::mutex> guard(players_mutex);
        players->push_back(player);
    }
    
	// Send new player information to players
	broadcastMessageE(player->getUsername() + " idle\n", client_socket);
	
    // If minimum players joined
    if(clients_connected == 2)
    {
        // Alert all players in server to start game
        broadcastMessage("Start\n");
    }
	else if(clients_connected > 2) {
		sendMessage(client_socket, "Start\n");
	}
	while (true) 
	{
		memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) 
        {
        	{
				std::lock_guard<std::mutex> guard(players_mutex);
				players->remove(player);
			}
			break;
        }
        // If 'start' button clicked on client side
        if (std::string(buffer, 0, bytes_received) == "Start!")
        {
			// Change player status to 'joined'
			if (!player->isJoined())
				player->Join(true);
			else
				continue;
			Output::information(Usr + ": Ready." + "\n");
			// Alert all players
			{
				broadcastMessage(player->getUsername() + " joined\n");
			}
            Output::information("Checking if everyone joined...\n");
			// CHECK IF EVERYONE JOINED
			if (isAllJoined())
			{
				std::call_once(start_game_flag, [this]() {
						// TODO - START GAME
						Output::information("Everyone joined!\nStarting game...\n");
						game.Start(players);
						Output::information("Game started!\nDisplaying cards held by every player...\n");
						Output::information(game.getPlayerCards());
						Output::information("All player cards displayed!\n");
						// Send each player their cards
						{
						    std::lock_guard<std::mutex> guard(players_mutex);
						    for (Player* player : *players) 
							{
								sendMessage(player->getClientSocket(), player->getCards());
						    }
						}
					});
					
			}
        }
        // std::cout << player->getUsername() << ": " << std::string(buffer, 0, bytes_received) << std::endl;
        //send(client_socket, buffer, bytes_received, 0);
    }

    clients_connected--;
    Output::network(Usr + " disconnected.\t" + std::to_string(clients_connected) + " remaining" + "\n");
    close(client_socket);
    // TODO - remove player from players
}

std::string Server::receiveBytes(int client_socket, char buffer[]) 
{
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) 
    {
        std::cout << "Client disconnected.\r\n";
        return "unknown";
    }
    return std::string(buffer, 0, bytes_received);
}

void Server::sendMessage(int client_socket, const std::string &message) 
{
    send(client_socket, message.c_str(), message.size(), 0);
}

void Server::broadcastMessage(const std::string& message)
{
    std::lock_guard<std::mutex> guard(players_mutex);
    for (const auto& player : *players)
    {
        // std::cout << "Player socket: " << player->getClientSocket() << "\tMessage: " << message << std::endl;
        sendMessage(player->getClientSocket(), message);
    }
}

// Broadcasts message to every client excluding one
void Server::broadcastMessageE(const std::string &message, int client_socket)
{
	std::lock_guard<std::mutex> guard(players_mutex);
	for (const auto& player : *players)
	{
		if (player->getClientSocket() == client_socket)
			continue;
		sendMessage(player->getClientSocket(), message);
	}
}

bool Server::isAllJoined()
{
    // std::lock_guard<std::mutex> guard(players_mutex);
    std::string waiting_list = "";
    bool is_all_joined = true;
    for (const auto& player : *players)
    {
        std::string str = "Player: " + player->getUsername() + "\tjoined? ";
        if (!player->isJoined())
        {
            is_all_joined = false;
            waiting_list += player->getUsername() + "\n";
            str += "No\n";
            Output::information(str);
            continue;
        }
            str += "Yes\n";
            Output::information(str);
    }
    if (!is_all_joined)
        broadcastMessage("Waiting for: \n" + waiting_list);
    return is_all_joined;
}

void Server::warning(const std::string& message) { std::cout << Colors::YELLOW    << "WARNING:  " << Colors::RESET << message; }
void Server::critical(const std::string& message) { std::cout << Colors::RED      << "CRITICAL: " << Colors::RESET << message;  }
void Server::information(const std::string& message) { std::cout << Colors::GREEN << "INFO:     " << Colors::RESET << message; }
void Server::network(const std::string& message) { std::cout << Colors::BLUE      << "NETWORK:  " << Colors::RESET << message; }









