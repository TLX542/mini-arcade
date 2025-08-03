/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** caca
*/

#ifndef GRAPHICS_CACA_DRAWER_HPP
#define GRAPHICS_CACA_DRAWER_HPP

#include "../../core/src/IDrawer.hpp"
#include <caca.h>
#include <string>
#include <unordered_map>

namespace graphics::caca
{
    class Drawer : public arcade::IDrawer
    {
      public:
        Drawer(const std::string &title);
        ~Drawer();

        void drawBoard(const arcade::Board &, int score);
        std::vector<arcade::Key> getInputs();
        void closeBoard();
        void drawText(const std::string &text, const int &position, const arcade::Color &color);
        void clear();
        void display();

      private:
        void initKeyMap();
        void initColorMap();
        caca_canvas_t *canvas;
        caca_display_t *cacaDisplay;
        std::unordered_map<int, arcade::Key> keyMap;
        std::unordered_map<arcade::Color, uint32_t> colorMap;
        bool hasQuit;
    };
}

#endif