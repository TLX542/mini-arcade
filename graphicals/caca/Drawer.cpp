/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** drawer
*/

#include "Drawer.hpp"
#include <stdexcept>
#include <sstream>
#include <cstdlib>
#include <cstring>

namespace graphics::caca {

    void Drawer::initKeyMap()
    {
        keyMap[CACA_KEY_ESCAPE]  = arcade::Key::Escape;
        keyMap[CACA_KEY_RETURN]  = arcade::Key::Enter;
        keyMap[int('z')] = arcade::Key::Z;
        keyMap[int('s')] = arcade::Key::S;
        keyMap[int('q')] = arcade::Key::Q;
        keyMap[int('d')] = arcade::Key::D;
        keyMap[int('p')] = arcade::Key::P;
        keyMap[int(' ')] = arcade::Key::Space;
        keyMap[int('n')] = arcade::Key::NextGraphics;
    }

    void Drawer::initColorMap() {
        colorMap[arcade::Color::Black]   = CACA_BLACK;
        colorMap[arcade::Color::White]   = CACA_WHITE;
        colorMap[arcade::Color::Red]     = CACA_RED;
        colorMap[arcade::Color::Green]   = CACA_GREEN;
        colorMap[arcade::Color::Blue]    = CACA_BLUE;
        colorMap[arcade::Color::Yellow]  = CACA_YELLOW;
        colorMap[arcade::Color::Magenta] = CACA_MAGENTA;
        colorMap[arcade::Color::Cyan]    = CACA_CYAN;
    }

    Drawer::Drawer(const std::string &title) : hasQuit(false)
    {
        canvas = caca_create_canvas(0, 0);
        if (!canvas)
            throw std::runtime_error("error");
        cacaDisplay = caca_create_display(canvas);
        if (!cacaDisplay)
            throw std::runtime_error("error");
        caca_set_display_title(cacaDisplay, title.c_str());
        initKeyMap();
        initColorMap();
    }

    Drawer::~Drawer()
    {
        caca_free_display(cacaDisplay);
        caca_free_canvas(canvas);
    }

    void Drawer::drawBoard(const arcade::Board &board, int score)
    {
        for (unsigned short y = 0; y < board.getSize().y; ++y) {
            for (unsigned short x = 0; x < board.getSize().x; ++x) {
                const arcade::Tile &tile = board.getTile({ x, y });
                std::string cellContent = tile.getAsset().getCharacters();
                arcade::Color col = arcade::Color::White;
                caca_set_color_ansi(canvas, colorMap[col], CACA_BLACK);
                caca_put_str(canvas, x, y, cellContent.c_str());
            }
        }
        std::stringstream ss;
        ss << "Score: " << score;
        caca_put_str(canvas, 1, 0, ss.str().c_str());
        display();
    }

    std::vector<arcade::Key> Drawer::getInputs()
    {
        std::vector<arcade::Key> keys;
        caca_event_t event;
        if (caca_get_event(cacaDisplay, CACA_EVENT_KEY_PRESS, &event, 0)) {
            int key = caca_get_event_key_ch(&event);
            if (keyMap.find(key) != keyMap.end()) {
                keys.push_back(keyMap[key]);
            }
        }
        return keys;
    }

    void Drawer::drawText(const std::string &text, const int &position, const arcade::Color &color)
    {
        int x = 2;
        int y = position;
        caca_set_color_ansi(canvas, colorMap[color], CACA_BLACK);
        caca_put_str(canvas, x, y, text.c_str());
    }

    void Drawer::clear()
    {
        caca_clear_canvas(canvas);
    }

    void Drawer::display()
    {
        caca_refresh_display(cacaDisplay);
    }

    void Drawer::closeBoard()
    {
        hasQuit = true;
    }

}
