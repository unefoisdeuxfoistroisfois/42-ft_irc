#ifndef SERVER_HPP
#define SERVER_HPP
#include "Config.hpp"
#include <sys/socket.h>
#include <sys/types.h> // listen
#include <unistd.h>
#include <netinet/in.h> //IPPROTO_TCP
#include <fcntl.h> //IPPROTO_TCP

class Server{
	private : 
		Config _config;
	 	int	_serverSocket;
		struct sockaddr_in _address;

		void ftCreateSocket();
		void ftSetSocket();
		void ftBindSocket();
		void ftListenSocket();
		void ftSetNonBlock(int fd);

	public : 
		Server(const Config &config);
		~Server();
};

#endif