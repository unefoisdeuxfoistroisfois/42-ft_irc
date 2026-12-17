#include "Config.hpp"
#include "Server.hpp"

int	main(int argc, char **argv){

	try{
		Config config = ftPars(argc, argv);
		std::cout << "The port is good : " << config.port << std::endl;
		std::cout << "The password is : " << config.password << std::endl;

		Server server(config);
		std::cin.get();

	} catch(const std::exception& e) {
		std::cerr << e.what() << std::endl;
		std::exit(EXIT_FAILURE);
	}

	return (0);
}