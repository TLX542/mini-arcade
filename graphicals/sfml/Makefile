##
## EPITECH PROJECT, 2025
## B-OOP-400-NCY-4-1-arcade-nathan.flachat
## File description:
## Makefile
##

CC = g++

CPPFLAGS += -std=c++17 -W -Wall -Wextra -Wundef -pedantic -Wformat=2 \
	-Wunused-function -O -fPIC

LDFLAGS += -lsfml-graphics -lsfml-window -lsfml-system

NAME 	= arcade_sfml.so

SRC		=	$(wildcard *.cpp)

OBJ		=	$(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CPPFLAGS) -shared $(OBJ) -o $(NAME) $(LDFLAGS)
	mkdir -p ../../lib
	mv $(NAME) ../../lib/

clean:
	  rm -rf $(OBJ)

fclean: clean
	rm -rf ../../lib/$(NAME)

re: fclean all

.PHONY: all clean fclean re
