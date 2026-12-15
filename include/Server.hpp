#ifndef SERVER_HPP
#define SERVER_HPP
#include "Config.hpp"

class Server{
	private : 
		Config _config;
	 	int	_socket;

	public : 
		Server(const Config &config);
		~Server();
};

#endif