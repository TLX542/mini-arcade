##
## EPITECH PROJECT, 2025
## B-OOP-400-NCY-4-1-arcade-nathan.flachat
## File description:
## Makefile
##

all: ncurses sfml sdl

ncurses:
	make -C ncurses/ all

sfml:
	make -C sfml/ all

sdl:
	make -C sdl/ all

caca:
	make -C caca/ all

re:
	make -C ncurses/ re
	make -C sfml/ re
	make -C sdl/ re

clean:
	make -C ncurses/ clean
	make -C sfml/ clean
	make -C sdl/ clean

fclean:
	make -C ncurses/ fclean
	make -C sfml/ fclean
	make -C sdl/ fclean
	rm -rf ../lib/

.PHONY: all ncurses sfml sdl caca re clean fclean
