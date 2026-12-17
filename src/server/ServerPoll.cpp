#include "Server.hpp"

void Server::run(){

	/**
	 * Gestion de la strucutre pollfd
	 */
	this->_pollFd.fd = this->_serverSocket;
	this->_pollFd.events = POLLIN;
	this->_pollFd.revents = 0;

	/**
	 * implementaiton du poll() vu que on a les element 
	 */
	this->_vectPollFd.push_back(this->_pollFd);

	/**
	 * int poll(struct pollfd *fds, nfds_t nfds, int timeout);
	 * 
	 * -1 -> attend infefiniment
	 * 0 -> verfiier les elem et les retounes instante
	 * 1000 attend max 1 seconde
	 * 5000 attend max 5 seconde
	 * pas oublier que poll attend pour tout le monde mais notre socket bloqué elle bloque qeu un client en particulier
	 */
	int casseToi = 1;
	while (casseToi == 1){
		int resPoll = poll(&this->_vectPollFd[0], this->_vectPollFd.size(), -1);
		if (resPoll == -1){
			throw(std::runtime_error("Poll failed"));
		} else if (resPoll > 0){
			std::cout << "Event detected" << std::endl;
			casseToi = 0;
		}
	}
}