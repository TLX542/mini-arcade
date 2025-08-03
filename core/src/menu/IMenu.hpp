/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** IMenu
*/

#ifndef IMENU_HPP_
#define IMENU_HPP_

#include <string>
#include "Handler.hpp"
#include "../IDrawer.hpp"

namespace arcade
{
    class IMenu
    {
      public:
        virtual ~IMenu() = default;
        virtual std::string run(Handler&) = 0;
    };
}

#endif /* !IMENU_HPP_ */
