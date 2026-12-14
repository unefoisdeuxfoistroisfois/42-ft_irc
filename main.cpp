#include "ft_irc.hpp"

int	main(int argc, char **argv){

	try{
		int port = ftPars(argc, argv);
		std::cout << "The port is good : " << port << std::endl;

	} catch(const std::exception& e){
		std::cerr << e.what() << std::endl;
		std::exit(EXIT_FAILURE);
	}

	return (0);
}