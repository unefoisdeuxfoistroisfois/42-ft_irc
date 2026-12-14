#ifndef FT_IRC
#define FT_IRC

#include <iostream>
#include <stdexcept> // invalid argument
#include <cerrno> // error range
#include <cctype> // is digit
//#include <cstlib> // std::strtlo

struct Config{
	int port;
	std::string password;
};

Config ftPars(int argc, char **argv);

#endif