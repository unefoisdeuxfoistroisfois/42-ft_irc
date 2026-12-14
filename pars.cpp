#include "Config.hpp"

std::string ftPassword(const char *argv){
	std::string password = argv;

	if (password.empty()){
		throw (std::invalid_argument("Empty password args"));
	}

	for (std::size_t i = 0; i < password.size(); i++){
		if (std::isspace(static_cast<unsigned char>(password[i]))
			|| (std::iscntrl(static_cast<unsigned char>(password[i])))){
			throw (std::invalid_argument("Password must not contain any spaces"));
		}
	}

	return (password);
}

int ftPort(const char *argv){
	// cast en stdstring pour avec acces au fonction
	std::string port = argv;

	if (port.empty()){
		throw (std::invalid_argument("Empty port args"));
	}

	for (std::size_t i = 0; i < port.size(); i++){
		if (!std::isdigit(static_cast<unsigned char>(port[i]))){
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

Config ftPars(int argc, char **argv){

	if (argc != 3){
		throw (std::invalid_argument("Usage : ./ircserv <port> <password>"));
	}
	Config config;

	config.port = ftPort(argv[1]);
	config.password = ftPassword(argv[2]);

	return (config);
}