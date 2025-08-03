/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Entrypoint
*/

#include "Drawer.hpp"


extern "C" {
    arcade::IDrawer *ncurses()
    {
        return new graphics::ncurses::Drawer("ncurses");
    }
}
