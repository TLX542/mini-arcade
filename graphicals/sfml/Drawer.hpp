/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Drawer
*/

#ifndef GRAPHICS_SFML_DRAWER_HPP
    #define GRAPHICS_SFML_DRAWER_HPP

    #define TILE_SIZE                                   (unsigned int) 40

    #include "../../core/src/IDrawer.hpp"
    #include "../../core/src/Color.hpp"

    #include <SFML/Graphics.hpp>

    #include <unordered_map>
    #include <iostream>
    #include <stdexcept>
    #include <sstream>

namespace graphics::sfml {
    class Drawer : public arcade::IDrawer {
      private:
        sf::RenderWindow                                window;
        sf::Font font;
        std::map<const arcade::Tile *, sf::Texture>     textures;
        const std::unordered_map<sf::Keyboard::Key, arcade::Key> mappedKeys = {
            {sf::Keyboard::Key::Escape, arcade::Key::Escape},
            {sf::Keyboard::Key::Space, arcade::Key::Space},
            {sf::Keyboard::Key::A, arcade::Key::A},
            {sf::Keyboard::Key::B, arcade::Key::B},
            {sf::Keyboard::Key::C, arcade::Key::C},
            {sf::Keyboard::Key::D, arcade::Key::D},
            {sf::Keyboard::Key::E, arcade::Key::E},
            {sf::Keyboard::Key::F, arcade::Key::F},
            {sf::Keyboard::Key::G, arcade::Key::G},
            {sf::Keyboard::Key::H, arcade::Key::H},
            {sf::Keyboard::Key::I, arcade::Key::I},
            {sf::Keyboard::Key::J, arcade::Key::J},
            {sf::Keyboard::Key::K, arcade::Key::K},
            {sf::Keyboard::Key::L, arcade::Key::L},
            {sf::Keyboard::Key::M, arcade::Key::M},
            {sf::Keyboard::Key::N, arcade::Key::N},
            {sf::Keyboard::Key::O, arcade::Key::O},
            {sf::Keyboard::Key::P, arcade::Key::P},
            {sf::Keyboard::Key::Q, arcade::Key::Q},
            {sf::Keyboard::Key::R, arcade::Key::R},
            {sf::Keyboard::Key::S, arcade::Key::S},
            {sf::Keyboard::Key::T, arcade::Key::T},
            {sf::Keyboard::Key::U, arcade::Key::U},
            {sf::Keyboard::Key::V, arcade::Key::V},
            {sf::Keyboard::Key::W, arcade::Key::W},
            {sf::Keyboard::Key::X, arcade::Key::X},
            {sf::Keyboard::Key::Y, arcade::Key::Y},
            {sf::Keyboard::Key::Z, arcade::Key::Z},
            {sf::Keyboard::Key::Enter, arcade::Key::Enter},
            {sf::Keyboard::Backspace, arcade::Key::Backspace},
        };
        const std::unordered_map<arcade::Color, sf::Color> mappedColors = {
            {arcade::Color::Black, sf::Color::Black},
            {arcade::Color::White, sf::Color::White},
            {arcade::Color::Red, sf::Color::Red},
            {arcade::Color::Green, sf::Color::Green},
            {arcade::Color::Blue, sf::Color::Blue},
            {arcade::Color::Yellow, sf::Color::Yellow},
            {arcade::Color::Magenta, sf::Color::Magenta},
            {arcade::Color::Cyan, sf::Color::Cyan},
        };
        bool hasQuit;
        sf::Text text;
        sf::Font game_font;
        sf::Sprite sprite;
        public:
        Drawer(const std::string &);
        ~Drawer()                                       = default;

        void                                            drawBoard(const arcade::Board &, int);
        std::vector<arcade::Key>                 getInputs();
        void                                            closeBoard();
        void drawText(const std::string &text, const int &position, const arcade::Color &color);
        void clear();
        void display();
    };
}

#endif /* !GRAPHICS_SFML_DRAWER_HPP */
