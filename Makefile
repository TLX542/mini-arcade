##
## EPITECH PROJECT, 2025
## B-OOP-400-NCY-4-1-arcade-nathan.flachat
## File description:
## Makefile
##

all: core games graphicals

core:
	make -C core/ all
	make -C core/src/menu all

games:
	make -C games/ all

graphicals:
	make -C graphicals/ all

re:
	make -C core/ re
	make -C core/src/menu re
	make -C games/ re
	make -C graphicals/ re

clean:
	make -C core/ clean
	make -C core/src/menu clean
	make -C games/ clean
	make -C graphicals/ clean

fclean:
	make -C core/ fclean
	make -C core/src/menu fclean
	make -C games/ fclean
	make -C graphicals/ fclean

.PHONY: all clean re fclean core games graphicals
