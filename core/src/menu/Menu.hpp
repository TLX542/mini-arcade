/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include "IMenu.hpp"
#include "../IDrawer.hpp"
#include "../Key.hpp"
#include "../Vector.hpp"
#include "../Color.hpp"
#include <iostream>
#include <dirent.h>
#include <vector>
#include <string>
#include <algorithm>
#include <thread>
#include <chrono>
#include <cstdlib>

namespace arcade {

    class MenuGame : public IMenu {
        public:
            MenuGame(IDrawer *d);
            ~MenuGame() override = default;
            std::string run(Handler&) override;
            
        private:
            IDrawer *drawer;
            std::vector<std::string> availableGames;
            std::vector<std::string> availableGraphs;
            int selectedGame;
            int selectedGraph;
            void renderMenu(int, int, std::string &, bool);
            std::string keyToChar(arcade::Key);
    };
}
#endif /* ARCADE_MENU_HPP */
