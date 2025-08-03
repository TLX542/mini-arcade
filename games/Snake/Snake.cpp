/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** main
*/

#include "Snake.hpp"
#include <fstream>
#include "../../core/src/IGames.hpp"
#include <ctime>
#include <cstdlib>


extern "C" arcade::IGames* snake()
{
    return new snakeGame();
}

snakeGame::snakeGame():
head_u({"./games/Nibbler/assets/head_up.png", arcade::Color::Green, "o", arcade::Color::Black}), 
head_d({"./games/Nibbler/assets/head_down.png", arcade::Color::Green, "o", arcade::Color::Black}), 
head_l({"./games/Nibbler/assets/head_left.png", arcade::Color::Green, "o", arcade::Color::Black}), 
head_r({"./games/Nibbler/assets/head_right.png", arcade::Color::Green, "o", arcade::Color::Black}), 
tail_u({"./games/Nibbler/assets/tail_up.png", arcade::Color::Green, "V", arcade::Color::Black}),
tail_d({"./games/Nibbler/assets/tail_down.png", arcade::Color::Green, "^", arcade::Color::Black}),
tail_l({"./games/Nibbler/assets/tail_left.png", arcade::Color::Green, ">", arcade::Color::Black}),
tail_r({"./games/Nibbler/assets/tail_right.png", arcade::Color::Green, "<", arcade::Color::Black}),
body_b_ld({"./games/Nibbler/assets/body_bend_ld.png", arcade::Color::Green, "\\", arcade::Color::Black}),
body_b_lu({"./games/Nibbler/assets/body_bend_lu.png", arcade::Color::Green, "/", arcade::Color::Black}),
body_b_rd({"./games/Nibbler/assets/body_bend_rd.png", arcade::Color::Green, "/", arcade::Color::Black}),
body_b_ur({"./games/Nibbler/assets/body_bend_ur.png", arcade::Color::Green, "\\", arcade::Color::Black}),
body_h({"./games/Nibbler/assets/body_horizon.png", arcade::Color::Green, "-", arcade::Color::Black}),
body_v({"./games/Nibbler/assets/body_vertical.png", arcade::Color::Green, "|", arcade::Color::Black}),
wall({"./games/Nibbler/assets/brick.png", arcade::Color::Yellow, "#", arcade::Color::Black}),
none({"./games/Nibbler/assets/none.png", arcade::Color::Black, " ", arcade::Color::Black}),
item({"./games/Nibbler/assets/pom.png", arcade::Color::Red, "@", arcade::Color::Black}),
currentDirection(arcade::Direction::RIGHT)
{
    std::srand(std::time(nullptr));
    std::string line;
    std::ifstream file;
    std::string path = "./games/Snake/map.txt"; 

    file.open(path);
    if (file.is_open()) {
        while (std::getline(file, line))
            map.push_back(line);
    file.close(); 
    } else {
        std::cerr << path << ": No such file or directory" << std::endl;
        return;
    }
    arcade::Vector<unsigned short> boardSize(map[0].size(), map.size());
    mx = map[0].size();
    my = map.size();
    board = new arcade::Board(boardSize, none);
    for (short unsigned int i = 0; i < static_cast<short unsigned int>(map.size()); i++) {
        for (short unsigned int j = 0; j < static_cast<short unsigned int>(map[0].size()); j++) {
            switch (map[i][j])
            {
            case ' ':
                board->setTile({i, j}, none);
                break;
            case '#':
                board->setTile({i, j}, wall);
                break;
            default:
                break;
            }
        }
    }
    createSnake();
    score = 0;
}

arcade::Board* snakeGame::getBoard()
{
    return board;
}

void snakeGame::createSnake()
{
    int y = 9;
    int x = 5;

    b.push_back(body{x, y, 270, &tail_l});
    b.push_back(body{x + 1, y, 0, &body_h});
    b.push_back(body{x + 2, y, 0, &head_l});
    board->setTile({static_cast<short unsigned int>(y), static_cast<short unsigned int>(x)}, tail_l);
    board->setTile({static_cast<short unsigned int>(y), static_cast<short unsigned int>(x + 1)}, body_h);
    board->setTile({static_cast<short unsigned int>(y), static_cast<short unsigned int>(x + 2)}, head_l);
    genApple();
}

bool snakeGame::checkAppleSpawn(short unsigned int x, short unsigned int y)
{
    if (board->getTile({y, x}).getAsset().getCharacters() != " ")
        return true;
    for (int i = 0; static_cast<long unsigned int>(i) < b.size() - 1; i++) {
        if (b[i].x == x && b[i].y == y)
            return true;
    }
    return false;
}

void snakeGame::genApple()
{
    short unsigned int x = rand()% mx;
    short unsigned int y = rand()% my;

    while (checkAppleSpawn(x, y))
    {
        x = rand()% mx;
        y = rand()% my;
    }
    appl = apple{x, y, &item};
    board->setTile({x,y}, item);
}

void snakeGame::displaySnake()
{
    for (long unsigned int i = b.size()-1; i != 0; i--) {
        if (i == b.size()-1) {
            if (b[1].x == b[0].x) {
                if (b[1].y > b[0].y)
                    b[0].tile = &tail_d;
                else
                    b[0].tile = &tail_u;
            } else {
                if (b[1].x > b[0].x)
                    b[0].tile = &tail_r;
                else
                    b[0].tile = &tail_l;
            }
        } else {
            if (b[i].x == b[i-1].x && b[i].x == b[i+1].x) {
                b[i].tile = &body_v;
            } else if (b[i].y == b[i-1].y && b[i].y == b[i+1].y) {
                b[i].tile = &body_h;
            } else if ((b[i].y - 1 == b[i-1].y && b[i].x == b[i-1].x && b[i].x + 1 == b[i+1].x && b[i].y == b[i+1].y) || (b[i].y - 1 == b[i+1].y && b[i].x == b[i+1].x && b[i].x + 1 == b[i-1].x && b[i].y == b[i-1].y)) {
                b[i].tile = &body_b_ur;
            } else if ((b[i].y + 1 == b[i-1].y && b[i].x == b[i-1].x && b[i].x + 1 == b[i+1].x && b[i].y == b[i+1].y) || (b[i].y + 1 == b[i+1].y && b[i].x == b[i+1].x && b[i].x + 1 == b[i-1].x && b[i].y == b[i-1].y)) {
                b[i].tile = &body_b_rd;
            } else if ((b[i].y - 1 == b[i-1].y && b[i].x == b[i-1].x && b[i].x - 1 == b[i+1].x && b[i].y == b[i+1].y) || (b[i].y - 1 == b[i+1].y && b[i].x == b[i+1].x && b[i].x - 1 == b[i-1].x && b[i].y == b[i-1].y)) {
                b[i].tile = &body_b_lu;
            } else if ((b[i].y + 1 == b[i-1].y && b[i].x == b[i-1].x && b[i].x - 1 == b[i+1].x && b[i].y == b[i+1].y) || (b[i].y + 1 == b[i+1].y && b[i].x == b[i+1].x && b[i].x - 1 == b[i-1].x && b[i].y == b[i-1].y)) {
                b[i].tile = &body_b_ld;
            }
        }
    }
    if (b[b.size()-1].angle == 0) {
        b[b.size()-1].tile = &head_u;
    } else if (b[b.size()-1].angle == 90) {
        b[b.size()-1].tile = &head_r;
    } else if (b[b.size()-1].angle == 180) {
        b[b.size()-1].tile = &head_d;
    } else if (b[b.size()-1].angle == 270) {
        b[b.size()-1].tile = &head_l;
    }
    for (auto it = b.begin(); it != b.end(); ++it) {
        board->setTile({static_cast<short unsigned int>(it->y), static_cast<short unsigned int>(it->x)}, *it->tile);
    }
    board->setTile({static_cast<short unsigned int>(appl.x),static_cast<short unsigned int>(appl.y)}, item);
}

void snakeGame::clearBoard()
{
    for (short unsigned int i = 0; i < static_cast<short unsigned int>(my); i++) {
        for (short unsigned int j = 0; j < static_cast<short unsigned int>(mx); j++) {
            switch (map[i][j])
            {
            case ' ':
                board->setTile({i, j}, none);
                break;
            case '#':
                board->setTile({i, j}, wall);
                break;
            case '@':
                board->setTile({i, j}, item);
                break;
            default:
                board->setTile({i, j}, none);
                break;
            }
        }
    }
}

void snakeGame::update(std::vector<arcade::Key> &inputs)
{
    if (!inputs.empty()) {
        arcade::Key newKey = inputs.back();
        if (newKey == arcade::Key::Q && currentDirection != arcade::Direction::RIGHT)
        currentDirection = arcade::Direction::LEFT;
        else if (newKey == arcade::Key::D && currentDirection != arcade::Direction::LEFT)
        currentDirection = arcade::Direction::RIGHT;
        else if (newKey == arcade::Key::Z && currentDirection != arcade::Direction::DOWN)
        currentDirection = arcade::Direction::UP;
        else if (newKey == arcade::Key::S && currentDirection != arcade::Direction::UP)
        currentDirection = arcade::Direction::DOWN;
        else if (newKey == arcade::R) {
            b.clear();
            clearBoard();
            createSnake();
            score = 0;
            currentDirection = arcade::Direction::RIGHT;
        }
    }
    
    int newX = b.back().x;
    int newY = b.back().y;
    int newAngle = 0;
    
    switch (currentDirection) {
        case arcade::Direction::UP:
            newY--;
            break;
        case arcade::Direction::DOWN:  
            newY++;
            break;
        case arcade::Direction::LEFT:  
            newX--;
            break;
        case arcade::Direction::RIGHT: 
            newX++;
            break;
    }

    if (newX < 0 || newX >= mx || newY < 0 || newY >= my) {
        gameOver = true;
        return;
    }

    const arcade::Tile &newTile = board->getTile({ 
        static_cast<unsigned short>(newX), 
        static_cast<unsigned short>(newY) 
    });
    std::string cellContent = newTile.getAsset().getCharacters();
    bool appleEaten = (cellContent == item.getAsset().getCharacters());
    bool collision = ((cellContent != none.getAsset().getCharacters() && cellContent != tail_l.getAsset().getCharacters() && cellContent != tail_d.getAsset().getCharacters() && cellContent != tail_u.getAsset().getCharacters() && cellContent != tail_r.getAsset().getCharacters()) && !appleEaten);
    if (collision) {
        gameOver = true;
        return;
    }
    
    clearBoard();
    switch (currentDirection) {
        case arcade::Direction::UP:
            newAngle = 0;
            break;
        case arcade::Direction::RIGHT:
            newAngle = 90;
            break;
        case arcade::Direction::DOWN:
            newAngle = 180;
            break;
        case arcade::Direction::LEFT:
            newAngle = 270;
            break;
    }

    b.push_back(body{ newX, newY, newAngle, &head_l});
    board->setTile({ static_cast<unsigned short>(newY), static_cast<unsigned short>(newX)}, head_l);

    if (!appleEaten) {
        if (b.size() > 1)
            b.erase(b.begin());
    } else {
        genApple();
        score += 100;
    }
    for (auto it = b.begin(); it != b.end(); ++it) {
        if (it != std::prev(b.end()))
            it->tile = &body_h;
    }
    displaySnake();
}

int snakeGame::getScore() {return score;}

bool snakeGame::isGameOver() const
{
    return gameOver;
}
