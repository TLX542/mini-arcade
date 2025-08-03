##
## EPITECH PROJECT, 2025
## B-OOP-400-NCY-4-1-arcade-nathan.flachat
## File description:
## Makefile
##

NAME 	=   	arcade_nibbler.so

SRC		=		$(wildcard *.cpp)

OBJ		=		$(SRC:.cpp=.o)

CXXFLAGS=       -std=c++17 -W -Wall -Wextra -Wundef -pedantic \
	-Wformat=2 -Wunused-function -O -fPIC -I ../../core/src/

all:	$(NAME)

$(NAME):	$(OBJ)
		g++ $(CXXFLAGS) -shared $(OBJ) -o $(NAME)
		mkdir -p ../../lib
		mv $(NAME) ../../lib/

clean:
	rm -rf $(OBJ)

fclean: 	clean
	rm -rf ../../lib/$(NAME)

re: fclean all

.PHONY: all $(NAME) clean fclean re
