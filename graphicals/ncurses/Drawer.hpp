/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Drawer
*/

#ifndef GRAPHICS_NCURSES_DRAWER_HPP
    #define GRAPHICS_NCURSES_DRAWER_HPP

#include "../../core/src/IDrawer.hpp"

#include <ncurses.h>

namespace graphics::ncurses {
    class Drawer : public arcade::IDrawer {
      public:
      Drawer(const std::string &);
      ~Drawer()                                       = default;
      
      void                                            drawBoard(const arcade::Board &, int);
      std::vector<arcade::Key>                 getInputs();
      void                                            closeBoard();
      void drawText(const std::string &text, const int &position, const arcade::Color &color);
      void clear();
      void display(){};

      private:
        WINDOW                                          *window;    
        const std::string                               _windowName;
        int getColorPair(short, short);
    };
}

#endif /* !GRAPHICS_NCURSES_DRAWER_HPP */
