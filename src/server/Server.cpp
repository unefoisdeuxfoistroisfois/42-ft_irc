#include "Config.hpp"
#include "Server.hpp"

Server::Server(const Config &config){
	this->_config = config;
	this->_serverSocket = -1;
	this->_address = sockaddr_in();

	try {
		ftCreateSocket();
		ftSetNonBlock(this->_serverSocket);
		ftSetSocket();
		ftBindSocket();
		ftListenSocket();
	} catch(const std::exception& e) {
		if (this->_serverSocket != -1){
			close(this->_serverSocket);
		}
		throw;
	}
}

Server::~Server(){
	if (this->_serverSocket != -1){
		close(this->_serverSocket);
		std::cout << "Socket closed" << std::endl;
	}
}