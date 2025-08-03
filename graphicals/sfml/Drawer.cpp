/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Drawer
*/

#include "Drawer.hpp"
#include <iostream>


namespace graphics::sfml
{
    Drawer::Drawer(const std::string &name)
    : window(sf::VideoMode(760, 910), name, 7U, sf::ContextSettings()){
        window.setFramerateLimit(60);
        hasQuit = false;
        text.setFillColor(sf::Color::White);
        if (!game_font.loadFromFile("graphicals/sfml/gameFont.ttf"))
            throw std::runtime_error("SFML: Could not load font");
        text.setFont(game_font);
        text.setOrigin({0, 0});
        text.setScale({2, 2});
        text.setCharacterSize(24);
    }

    void Drawer::drawBoard(const arcade::Board &board, int score)
    {
        auto boardSize = board.getSize();
    
        for (unsigned short y = 0; y < boardSize.y; y++) {
            for (unsigned short x = 0; x < boardSize.x; x++) {
                try {
                    const auto &tile = board.getTile({x, y});
                    if (textures.find(&tile) == textures.end()) {
                        sf::Texture tempture;
                        if (!tempture.loadFromFile(tile.getAsset().getFilePath()))
                            throw std::runtime_error("SFML: Could not load texture");
                        textures.insert({&tile, tempture});
                    }
                    } catch (const std::exception &e) {
                    exit(84);
                }
            }
        }
        window.clear();
        for (unsigned short y = 0; y < boardSize.y; y++) {
            for (unsigned short x = 0; x < boardSize.x; x++) {
                arcade::Vector<unsigned short> coords{x, y};
                try {
                    const auto &tile = board.getTile(coords);
                    sprite.setTexture(textures[&tile]);
                    sprite.setScale({0.64, 0.64});
                    sprite.setPosition(sf::Vector2f({static_cast<float>(x * 40), static_cast<float>(y * 40 + 150)}));
                    window.draw(sprite);
                } catch (const std::exception &e) {
                    exit(84);
                }
            }
        }
        text.setScale({2.5, 2.5});
        text.setString("Score:");
        text.setPosition({100, 70});
        window.draw(text);
        text.setString(std::to_string(score));
        text.setPosition({225, 70});
        window.draw(text);
        window.display();
    }

    std::vector<arcade::Key> Drawer::getInputs()
    {
        std::vector<arcade::Key> inputs;
        sf::Event event;

        if (hasQuit)
            inputs.push_back(arcade::Escape);
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                closeBoard();
            if (event.type == sf::Event::KeyPressed)
                if (mappedKeys.find(event.key.code) != mappedKeys.end()) {
                    inputs.push_back(mappedKeys.at(event.key.code));
                }

            }
        return inputs;
    }

    void Drawer::closeBoard()
    {
        window.close();
        hasQuit = true;
    }

    void Drawer::drawText(const std::string &info, const int &position, const arcade::Color &color)
    {
        text.setScale({2, 2});
        auto it = mappedColors.find(color);
        if(it != mappedColors.end())
            text.setFillColor(it->second);
        else
            text.setFillColor(sf::Color::White);
        text.setString(info);
        int temp = position;
        if (info.compare("=== Choisissez un jeu ===") == 0)
            temp += 1;
        float x = (760 - text.getGlobalBounds().width - 35) / 2;
        float y = (910 / 2 - 910 * 0.30) + (temp * 50);
        text.setPosition({x, y});
        window.draw(text);
    }
    
    void Drawer::clear()
    {
        window.clear(sf::Color::Black);
    }

    void Drawer::display()
    {
        window.display();
    }
}
