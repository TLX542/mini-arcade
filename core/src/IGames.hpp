/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** IGames
*/

#pragma once
#include <unordered_set>
#include "Board.hpp"
#include "Key.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

namespace arcade {
    class IGames {
        public:
            virtual ~IGames() = default;
            virtual void update(std::vector<arcade::Key> &) = 0; // main game loop, called at every frame
            virtual arcade::Board *getBoard() = 0; // sends the board to be printed
            virtual int getScore() = 0;
            virtual bool isGameOver() const = 0;
        protected:
            arcade::Board *board;
            int score;
        private:
    };
}
