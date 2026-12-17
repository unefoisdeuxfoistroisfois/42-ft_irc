.PHONY: all clean fclean re 
.SILENT:

NAME = ircserv
CPP = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++98 -I./include
SRC = src/main.cpp\
			src/pars.cpp\
			src/server/Server.cpp\
			src/server/ServerSocket.cpp\
			src/server/ServerPoll.cpp
OBJ = $(SRC:.cpp=.o)
RM = rm -rf

NC  	= \033[0m
GREEN	= \033[1;32m
RED		= \033[1;31m
ORANGE = \033[1;38;5;208m

define LOGO
▄▄▄▄▄▄▄▄   ▄▄▄▄▄▄▄▄▄           ▄▄▄▄▄ ▄▄▄▄▄▄▄▄     ▄▄▄▄▄▄  
█▓▒░    ▀▄ █▓▒░    ▒           █▓▒░▓ █▓▒░    ▀▄ ▄▀▒░    ▀▄
█▒░ ▓▀░  ░ ▀▀█   █▀▀           █▒░ ▒ █▒░ ▓▀░  ▓ █▒░ █▀▄  ▓
█░  ▒ ▀▀▀▀   █   █             █░  ░ █░  ▒ ░  ▒ █░  ▓ ▒  ▒
█   ▀▀▀▓     █   █             █   █ █   ▀▀▀ ▄▀ █   ▒ ░▄▄█
▓   ▄▄▄░     ▓   █             ▓   █ ▓   ▄▄ ▀▄  ▓   ░     
▒   ░        ▒   ▓             ▒   ▓ ▒   ░ █  █ ▒   ▓ ▀▀▀▓
░   ▒        ░   ▒             ░   ▒ ░   ▒ █  ▓ ░   ▒ ▒  ▒
█  ░░        █  ░░   ▄▄▄▄▄▄▄▄▄ █  ░░ █  ░░ █ ░▒ █   ░▄░ ░░
█ ░▓█        █ ░▒    ░█▓▒░   ▒ █ ░▒  █ ░▓█ █░▓░ ▀▄     ░▓▀
▀▀▀▀▀        ▀▀▀▀▀   ▀▀▀▀▀▀▀▀▀ ▀▀▀▀▀ ▀▀▀▀▀ ▀▀▀▀   ▀▀▀▀▀▀  
endef
export LOGO

all: $(NAME)

$(NAME): $(OBJ)
	@printf '$(ORANGE)%s$(NC)\n' "$$LOGO"
	$(CPP) $(CPPFLAGS) $(OBJ) -o $(NAME)
	@printf "$(GREEN)COMPILATION SUCCESSFUL$(NC)\n"

%.o: %.cpp
	$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	@printf "$(RED)REMOVING .O FILES$(NC)\n"
	$(RM) $(OBJ)

fclean: clean
	@printf "$(RED)REMOVING BINARY$(NC)\n"
	$(RM) $(NAME)

re: fclean all