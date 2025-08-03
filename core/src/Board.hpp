/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Board
*/

#ifndef ARCADE_BOARD_HPP
    #define ARCADE_BOARD_HPP

    #include "Vector.hpp"
    #include "Tile.hpp"

    #include <stdexcept>
    #include <map>

namespace arcade {
    class Board {
      private:
        std::map<unsigned short, const Tile &>          board;
        const Vector<unsigned short>                    size;
      public:
        Board(const arcade::Vector<unsigned short> &boardSize, const Tile &tile)
            :   size(boardSize)
        {
            for (unsigned short iterator = 0; iterator < (size.x * size.y); iterator++) {
                this->board.emplace(iterator, tile);
            }
        };
        Board(const Board &)                            = delete;
        ~Board()                                        = default;

        const std::map<unsigned short, const Tile &>    &getBoard() const
        {
            return this->board;
        };
        const Vector<unsigned short>                    &getSize() const
        {
            return this->size;
        };
        const Tile                                      &getTile(Vector<unsigned short> coordinates) const
        {
            const auto &iterator = this->board.find((coordinates.x * this->size.x) + coordinates.y);

            if (iterator == this->board.end()) {
                throw std::out_of_range("Supplied coordinates are out of bound of this board");
            }
            return iterator->second;
        };

        void                                            setTile(const Vector<unsigned short> &coordinates, const Tile &tile)
        {
            const auto &iterator = this->board.find((coordinates.y * this->size.x) + coordinates.x);

            // THIS 'if' statement is PURE optimization holy shi
            if (&iterator->second == &tile) {
                return;
            }
            if (iterator == this->board.end()) {
                throw std::out_of_range("Supplied coordinates are out of bound of this board");
            }
            this->board.erase(iterator);
            this->board.emplace((coordinates.y * this->size.x) + coordinates.x, tile);
        };
    };
};

#endif /* ARCADE_BOARD_HPP */
