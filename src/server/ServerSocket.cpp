#include "Server.hpp"

void Server::ftCreateSocket(){
	//socket(AF_INET, SOCK_STREAM, 0);
	this->_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); //IPPROTO_UDP

	if (this->_serverSocket == -1){
		throw (std::runtime_error("Socket creation failed"));
	}
	std::cout << "Socket created, fd: " << this->_serverSocket << std::endl;
}

void Server::ftSetSocket(){
	int opt = 1;

	/** 
	 * SOL_SOCKET -> Configuration générale de la socket
	 * IPPROTO_TCP -> Configuration de TCP
	 * IPPROTO_IP -> Configuration d'IPv4
	 * IPPROTO_IPV6 -> Configuration d'IPv6
	 */
	opt = setsockopt(this->_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	if (opt == -1){
		throw(std::runtime_error("setsockopt failed"));
	}
	
	std::cout << "SO_REUSEADDR enabled successfully" << std::endl; // permet d'utlsier l'adresse sans attendre la disparition on l'active avant bind()
}

void Server::ftBindSocket(){
	this->_address.sin_family = AF_INET; //ipv4
	this->_address.sin_port = htons(this->_config.port);
	this->_address.sin_addr.s_addr = htonl(INADDR_ANY); // par defaut on donne cette adresse 0.0.0.0

	int resbind = bind(this->_serverSocket, reinterpret_cast<struct sockaddr *>(&this->_address), sizeof(this->_address));
	if (resbind == -1){
		throw (std::runtime_error("Bind failed"));
	}

	std::cout << "Socket bound to port " << this->_config.port << std::endl;
}

/**
 * appel d'un system pour rendre notre socket passive a fin qu'il puisse recevoir des connexions entrant.
 * SOMAXCONN Limite le nombre de connextion en attente d'etre accepté celon l'os utlisé 
 */
void Server::ftListenSocket(){

	int resListen = listen(this->_serverSocket, SOMAXCONN);
	if (resListen == -1){
		throw(std::runtime_error("Listen failed"));
	}

	std::cout << "Sever listen on port " << this->_config.port << std::endl;
}

/**
 * Le but de la focntione sera de rendre le socket pas bloquant comme sa le client pourra lui envoyer
 * F_GETFL = File GET FLags
 * F_SETFL = File SET FLAGS
 * O_NONBLOCK = mode non bloquant
 */
void Server::ftSetNonBlock(int fd){
	//int flags = fcntl(fd, F_GETFL);
	//if (flags != -1){
	// fcntl(fd, F_SETFL, O_NONBLOCK);

	int resFlags = fcntl(fd, F_SETFL, O_NONBLOCK);
	if (resFlags == -1){
		throw (std::runtime_error("fcntl failed"));
	}
}