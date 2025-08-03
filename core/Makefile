##
## EPITECH PROJECT, 2025
## B-OOP-400-NCY-4-1-arcade-nathan.flachat
## File description:
## Makefile
##

CXXFLAGS += -std=c++17 -W -Wall -Wextra -Wundef -pedantic -Wformat=2 \
	-Wunused-function

SRCDIR	= src
BINDIR  = .
OBJDIR  = obj

SRC = $(shell find $(SRCDIR) -name '*.cpp')

OBJ = $(SRC:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

NAME = arcade

all: $(BINDIR)/$(NAME)
	@mv $(NAME) ../

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(dir $@)
	g++ $(CXXFLAGS) -c -o $@ $<

$(BINDIR)/$(NAME): $(OBJDIR) $(BINDIR) $(OBJ)
	g++ $(CXXFLAGS) -o $@ $(OBJ) $(SFML_FLAGS)

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(BINDIR)/$(NAME)

re: fclean all

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

.PHONY: all clean fclean re
