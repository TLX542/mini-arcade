/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Asset
*/


#ifndef ARCADE_ASSET_HPP
    #define ARCADE_ASSET_HPP

    #include "Color.hpp"

    #include <string>

namespace arcade {
    class Asset {
      private:
        std::string                                     filePath;
        Color                                           background;
        std::string                                     placeholder;
        Color                                           foreground;
      public:
        Asset(const std::string &filePath, Color background, const std::string &characters, Color foreground = arcade::Color::Black)
            :   filePath(filePath), background(background), placeholder(characters), foreground(foreground) {};
        Asset(const Asset &)                            = default;
        ~Asset()                                        = default;

        const std::string                               &getFilePath() const
        {
            return this->filePath;
        }
        Color                                           getBackground() const
        {
            return this->background;
        };
        Color                                           getForeground() const
        {
            return this->foreground;
        };
        const std::string                               &getCharacters() const
        {
            return this->placeholder;
        };

        void                                            setColor(Color background, Color foreground)
        {
            this->background = background;
            this->foreground = foreground;
        };
    };
}

#endif /* !ARCADE_ASSET_HPP */
