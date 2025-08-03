/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Tile
*/

#ifndef ARCADE_TILE_HPP
    #define ARCADE_TILE_HPP

    #include "Asset.hpp"

namespace arcade {
    class Tile {
      private:
        Asset                                           asset;
      public:
        Tile(const Asset &asset)
            :   asset(asset)                            {};
        Tile(const Tile &)                              = delete;
        ~Tile()                                         = default;

        const Asset                                     &getAsset() const
        {
            return this->asset;
        }
    };
};

#endif /* !ARCADE_TILE_HPP */
