#include "Config.hpp"
#include "Server.hpp"

Server::Server(const Config &config){
	this->_config = config;
	this->_socket = -1;
}

Server::~Server(){

}