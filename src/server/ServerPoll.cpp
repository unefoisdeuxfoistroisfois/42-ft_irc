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
	 * J'ai pu tester la conenxion avec NetCat qui sera par ensuite détecté par le serveur
	 */
	int casseToi = 1;
	while (casseToi == 1){
		int resPoll = poll(&this->_vectPollFd[0], this->_vectPollFd.size(), -1);

		if (resPoll == -1){
			throw(std::runtime_error("Poll failed"));
		} else if (resPoll > 0){
			/**
			 * L'ia ma conseiller de rajoouté sa mais d'autre étudiant donc jsp
			 * mais c'est intéressant car c'est juste les cas d'erreur masi POLLIN c'est moi qui a fait
			 */
			// POLLERR : une erreur est survenue sur la socket pendant sa surveillance.
			if ((this->_vectPollFd[0].revents & POLLERR) == POLLERR){
				throw (std::runtime_error("Server socket error"));
			}
			// POLLHUP : le système signale une rupture de communication sur la socket.
			if ((this->_vectPollFd[0].revents & POLLHUP) == POLLHUP){
				throw (std::runtime_error("Server socket hang up"));
			}
			
			// POLLNVAL : le descripteur surveillé est invalide.
			if ((this->_vectPollFd[0].revents & POLLNVAL) == POLLNVAL){
				throw (std::runtime_error("Invalid file descriptor"));
			}

			// Isole le bit de POLLIN et vérifie s'il est activé dans revents, & sa vaut && et sa doit etre egale a POLLIN
			// et vérifie si une connexion est en attente
			if((this->_vectPollFd[0].revents & POLLIN) == POLLIN){ //& utliser poru les bit afin de comparer les bits. REVENT & POLLIN
				std::cout << "New connextion detected" << std::endl;
			}
			casseToi = 0;
		}
	}
}