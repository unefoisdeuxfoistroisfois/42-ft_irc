#include "ft_irc.hpp"

int ftPort(const char *argv){

	// cast en stdstring pour avec acces au fonction
	std::string port = argv;

	if (port.empty()){
		throw (std::invalid_argument("Empty port args"));
	}

	for (size_t i = 0; i < port.size(); i++){
		if (!isdigit(static_cast<unsigned char>(port[i]))){
			throw (std::invalid_argument("Port must contain only digits"));
		}	
	}

	errno = 0;
	long number = std::strtol(port.c_str(), NULL, 10);

	if (number < 1 || number > 65535 || errno == ERANGE){
		throw (std::invalid_argument("Value out of the range"));
	}

	int value = static_cast<int>(number);
	return (value);
}

int ftPars(int argc, char **argv){

	if (argc != 3){
		throw (std::invalid_argument("Usage : ./ircserv <port> <password>"));
	}

	int resPort = ftPort(argv[1]);
	return (resPort);

}