/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Drawer
*/

#include "Drawer.hpp"

namespace graphics::ncurses
{

    Drawer::Drawer(const std::string &name) : _windowName(name)
    {
        initscr();
        start_color();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        curs_set(0);
        window = stdscr;
    }

    void Drawer::drawBoard(const arcade::Board &board, int score)
    {
        auto boardSize = board.getSize();

        attron(getColorPair(COLOR_WHITE, COLOR_BLACK));
        mvprintw(1, 0, "%s", (std::string("Score: ") += std::to_string(score)).c_str());
        attron(getColorPair(COLOR_WHITE, COLOR_BLACK));
        for (unsigned short y = 3; y < boardSize.y + 3; y++) {
            for (unsigned short x = 0; x < boardSize.x * 2; x+=2) {
                arcade::Vector<unsigned short> coords{static_cast<short unsigned int>(x / 2), static_cast<short unsigned int>(y - 3)};
                try {
                    const auto &tile = board.getTile(coords);
                    attron(getColorPair(tile.getAsset().getForeground(), tile.getAsset().getBackground()));
                    const char* str = (tile.getAsset().getCharacters() + tile.getAsset().getCharacters()).c_str();
                    if (str[0] == '-')
                        str = "==";
                    else if (str[0] == 'V')
                        str = "\\/";
                    else if (str[0] == '>')
                        str = "=>";
                    else if (str[0] == '^')
                        str = "/\\";
                    else if (str[0] == '<')
                        str = "<=";
                    else if (str[0] == '@')
                        str = "()";
                    mvprintw(y, x, "%s", str);
                    attroff(getColorPair(tile.getAsset().getForeground(), tile.getAsset().getBackground()));
                    } catch (const std::exception &e) {
                    exit(84);
                }
            }
        }
        refresh();
    }
    
    std::vector<arcade::Key> Drawer::getInputs()
    {
        std::vector<arcade::Key> inputs;
        int ch;
        while ((ch = getch()) != ERR)
        {
            if (ch == KEY_BACKSPACE || ch == 127 || ch == 8)
                inputs.push_back(arcade::Key::Backspace);
            else if (ch == 27)
                inputs.push_back(arcade::Key::Escape);
            else if (ch == '\n' || ch == KEY_ENTER)
                inputs.push_back(arcade::Enter);
            else if (ch == 'a')
                inputs.push_back(arcade::A);
            else if (ch == 'b')
                inputs.push_back(arcade::B);
            else if (ch == 'c')
                inputs.push_back(arcade::C);
            else if (ch == 'd')
                inputs.push_back(arcade::D);
            else if (ch == 'e')
                inputs.push_back(arcade::E);
            else if (ch == 'f')
                inputs.push_back(arcade::F);
            else if (ch == 'g')
                inputs.push_back(arcade::G);
            else if (ch == 'h')
                inputs.push_back(arcade::H);
            else if (ch == 'i')
                inputs.push_back(arcade::I);
            else if (ch == 'j')
                inputs.push_back(arcade::J);
            else if (ch == 'k')
                inputs.push_back(arcade::K);
            else if (ch == 'l')
                inputs.push_back(arcade::L);
            else if (ch == 'm')
                inputs.push_back(arcade::M);
            else if (ch == 'n')
                inputs.push_back(arcade::N);
            else if (ch == 'o')
                inputs.push_back(arcade::O);
            else if (ch == 'p')
                inputs.push_back(arcade::P);
            else if (ch == 'q')
                inputs.push_back(arcade::Q);
            else if (ch == 'r')
                inputs.push_back(arcade::R);
            else if (ch == 's')
                inputs.push_back(arcade::S);
            else if (ch == 't')
                inputs.push_back(arcade::T);
            else if (ch == 'u')
                inputs.push_back(arcade::U);
            else if (ch == 'v')
                inputs.push_back(arcade::V);
            else if (ch == 'w')
                inputs.push_back(arcade::W);
            else if (ch == 'x')
                inputs.push_back(arcade::X);
            else if (ch == 'y')
                inputs.push_back(arcade::Y);
            else if (ch == 'z')
                inputs.push_back(arcade::Z);
            else if (ch == 'A')
                inputs.push_back(arcade::A);
            else if (ch == 'B')
                inputs.push_back(arcade::B);
            else if (ch == 'C')
                inputs.push_back(arcade::C);
            else if (ch == 'D')
                inputs.push_back(arcade::D);
            else if (ch == 'E')
                inputs.push_back(arcade::E);
            else if (ch == 'F')
                inputs.push_back(arcade::F);
            else if (ch == 'G')
                inputs.push_back(arcade::G);
            else if (ch == 'H')
                inputs.push_back(arcade::H);
            else if (ch == 'I')
                inputs.push_back(arcade::I);
            else if (ch == 'J')
                inputs.push_back(arcade::J);
            else if (ch == 'K')
                inputs.push_back(arcade::K);
            else if (ch == 'L')
                inputs.push_back(arcade::L);
            else if (ch == 'M')
                inputs.push_back(arcade::M);
            else if (ch == 'N')
                inputs.push_back(arcade::N);
            else if (ch == 'O')
                inputs.push_back(arcade::O);
            else if (ch == 'P')
                inputs.push_back(arcade::P);
            else if (ch == 'Q')
                inputs.push_back(arcade::Q);
            else if (ch == 'R')
                inputs.push_back(arcade::R);
            else if (ch == 'S')
                inputs.push_back(arcade::S);
            else if (ch == 'T')
                inputs.push_back(arcade::T);
            else if (ch == 'U')
                inputs.push_back(arcade::U);
            else if (ch == 'V')
                inputs.push_back(arcade::V);
            else if (ch == 'W')
                inputs.push_back(arcade::W);
            else if (ch == 'X')
                inputs.push_back(arcade::X);
            else if (ch == 'Y')
                inputs.push_back(arcade::Y);
            else if (ch == 'Z')
                inputs.push_back(arcade::Z);
        }
        return inputs;
    }
    
    void Drawer::closeBoard()
    {
        endwin();
    }
    
    void Drawer::drawText(const std::string &text, const int &position, const arcade::Color &)
    {
        // mvprintw(position.y, position.x, "%s", text.c_str());
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        if (text.compare("==== Modes graphique ====") == 0)
            mvprintw(rows / 2 - rows * 0.15, (cols - 25) / 2, "%s", text.c_str());
        else
            mvprintw(rows / 2 - rows * 0.15 + position + 1, (cols - text.length()) / 2, "%s", text.c_str());
        }

    void Drawer::clear()
    {
        ::clear();
        refresh();
    }

    int Drawer::getColorPair(short fg, short bg) {
        static int nextPair = 1;
        static std::map<std::pair<short, short>, int> pairMap;
    
        auto key = std::make_pair(fg, bg);
        if (pairMap.count(key) == 0) {
            init_pair(nextPair, fg, bg);
            pairMap[key] = nextPair++;
        }
        return COLOR_PAIR(pairMap[key]);
    }

}
