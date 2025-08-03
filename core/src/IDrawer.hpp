/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** IDrawer
*/

#ifndef ARCADE_DRAWER_INTERFACE_HPP
    #define ARCADE_DRAWER_INTERFACE_HPP

    #include "Board.hpp"
    #include "Key.hpp"

    #include <vector>

namespace arcade {
    class IDrawer {
      public:
        virtual ~IDrawer()                              = default;

        virtual void                                    drawBoard(const Board &, int) = 0;
        virtual std::vector<Key>                 getInputs() = 0;
        virtual void                                    closeBoard() = 0;
        virtual void drawText(const std::string &text, const int &position, const Color &color) = 0;
        virtual void clear() = 0;
        virtual void display() = 0;
    };
    
}

namespace arcade
{
    enum Direction
    {
        UP,
        RIGHT,
        DOWN,
        LEFT
    };
}

#endif /* !ARCADE_DRAWER_INTERFACE_HPP */
