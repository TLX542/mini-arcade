/*
** EPITECH PROJECT, 2#25
** arcade
** File description:
** nibbler
*/

#include "Nibbler.hpp"

extern "C" arcade::IGames* nibbler()
{
    return new Nibbler();
}

Nibbler::Nibbler():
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
item({"./games/Nibbler/assets/pom.png", arcade::Color::Red, "@", arcade::Color::Black})
{
    std::string line;
    std::ifstream file;
    std::string path = "./games/Nibbler/map.txt"; 

    file.open(path);
    if (file.is_open()) {
        while (std::getline(file, line))
            map.push_back(line);
    file.close(); 
    } else {
        std::cerr << path << ": No such file or directory" << std::endl;
        return;
    }
    board_x = map[0].size();
    board_y = map.size();
    arcade::Vector<unsigned short> boardSize(board_x, board_y);
    board = new arcade::Board(boardSize, none);
    for (short unsigned int i = 0; i < static_cast<short unsigned int>(board_y); i++) {
        for (short unsigned int j = 0; j < static_cast<short unsigned int>(board_x); j++) {
            switch (map[i][j])
            {
            case ' ':
                board->setTile({i, j}, none);
                break;
            case '#':
                board->setTile({i, j}, wall);
                break;
            case '@':
                elements.push_back(Apple{i, j, &item});
                board->setTile({i, j}, none);
                break;
            case '=':
                player.push_back(Snake{i, j, 90, BODY, &body_h});
                board->setTile({i, j}, none);
                break;
            case 'o':
                player.push_back(Snake{i, j, 90, HEAD, &head_r});
                board->setTile({i, j}, none);
                break;
            case '<':
                player.push_back(Snake{i, j, 90, TAIL, &tail_r});
                board->setTile({i, j}, none);
                break;
            default:
                break;
            }
        }
    }
    headAtZero();
    latestKey = arcade::None;
    score = 0;
}

bool Nibbler::isWalkable(int y, int x)
{
    if (getChar(y, x) == ' ' || getChar(y, x) == '@')
        return true;
    return false;
}

bool Nibbler::isBodyPart(int y, int x)
{
    switch (getChar(y, x))
    {
    case '\\':
        return true;
    case '/':
        return true;
    case '-':
        return true;
    case '|':
        return true;
    default:
        return false;
    }
}

short int Nibbler::onlyOneMove()
{
    // can only go left
    if (isWalkable(player[0].y - 1, player[0].x) && !isWalkable(player[0].y + 1, player[0].x) && !isWalkable(player[0].y, player[0].x - 1) && !isWalkable(player[0].y, player[0].x + 1))
        return 270;
    // can only go right
    else if (!isWalkable(player[0].y - 1, player[0].x) && isWalkable(player[0].y + 1, player[0].x) && !isWalkable(player[0].y, player[0].x - 1) && !isWalkable(player[0].y, player[0].x + 1))
        return 90;
    // can only go up
    else if (!isWalkable(player[0].y - 1, player[0].x) && !isWalkable(player[0].y + 1, player[0].x) && isWalkable(player[0].y, player[0].x - 1) && !isWalkable(player[0].y, player[0].x + 1))
        return 0;
    // can only go down
    else if (!isWalkable(player[0].y - 1, player[0].x) && !isWalkable(player[0].y + 1, player[0].x) && !isWalkable(player[0].y, player[0].x - 1) && isWalkable(player[0].y, player[0].x + 1))
        return 180;
    return -1;
}

bool Nibbler::eatFruit()
{
    if ((player[0].angle == 0 || latestKey == arcade::Z) && getChar(player[0].y, player[0].x - 1) == '@') {
        for (long unsigned int i = 0; i < elements.size(); i++) {
            if (elements[i].x == player[0].x - 1 && elements[i].y == player[0].y)
                elements.erase(elements.begin() + i);
        }
        player[0].angle = 0;
        return true;
    } else if ((player[0].angle == 180 || latestKey == arcade::S) && getChar(player[0].y, player[0].x + 1) == '@') {
        for (long unsigned int i = 0; i < elements.size(); i++) {
            if (elements[i].x == player[0].x + 1 && elements[i].y == player[0].y)
                elements.erase(elements.begin() + i);
        }
        player[0].angle = 180;
        return true;
    } else if ((player[0].angle == 90 || latestKey == arcade::D) && getChar(player[0].y + 1, player[0].x) == '@') {
        for (long unsigned int i = 0; i < elements.size(); i++) {
            if (elements[i].x == player[0].x && elements[i].y == player[0].y + 1)
                elements.erase(elements.begin() + i);
        }
        player[0].angle = 90;
        return true;
    } else if ((player[0].angle == 270 || latestKey == arcade::Q) && getChar(player[0].y - 1, player[0].x) == '@') {
        for (long unsigned int i = 0; i < elements.size(); i++) {
            if (elements[i].x == player[0].x && elements[i].y == player[0].y - 1)
                elements.erase(elements.begin() + i);
        }
        player[0].angle = 270;
        return true;
    }
    return false;
}

void Nibbler::moveHead()
{
    if (player[0].angle == 0) {
        player[0].x = player[0].x - 1;
        player[0].tile = &head_u;
    } else if (player[0].angle == 90) {
        player[0].y = player[0].y + 1;
        player[0].tile = &head_r;
    } else if (player[0].angle == 180) {
        player[0].x = player[0].x + 1;
        player[0].tile = &head_d;
    } else if (player[0].angle == 270) {
        player[0].y = player[0].y - 1;
        player[0].tile = &head_l;
    }
}

bool Nibbler::checkEndGame()
{
    if (player[0].angle == 0 && isBodyPart(player[0].y, player[0].x - 1)) {
        return true;
    } else if (player[0].angle == 90 && isBodyPart(player[0].y + 1, player[0].x)) {
        return true;
    } else if (player[0].angle == 180 && isBodyPart(player[0].y, player[0].x + 1)) {
        return true;
    } else if (player[0].angle == 270 && isBodyPart(player[0].y - 1, player[0].x)) {
        return true;
    } else if (elements.size() == 0)
        return true;
    return false;
}

void Nibbler::update(std::vector<arcade::Key> &key)
{
    if (key.size() != 0)
        latestKey = key.at(key.size()-1);
    if (latestKey == arcade::R) {
        resetSnake();
        cleanBoard();
        drawBoard();
        latestKey = arcade::None;
        score = 0;
        return;
    }
    if (checkEndGame()) {
        gameOver = true;
        return;
    }
    useMove();
    short int one = onlyOneMove();
    if (one != -1) {
        player[0].angle = one;
    } else if (isTJunction()) {
        return;
    }
    if (eatFruit()) {
        Snake newPart;
        newPart.x = player[0].x;
        newPart.y = player[0].y;
        newPart.tile = &body_h;
        newPart.type = BODY;
        newPart.angle = 0;
        player.insert(player.begin() + 1, newPart);
        moveHead();
        animateSprites();
        latestKey = arcade::None;
        score += 100;
        return;
    }


    for (long unsigned int i = player.size()-1; i != 0; i--) {
        player[i].x = player[i-1].x;
        player[i].y = player[i-1].y;
    }
    moveHead();
    animateSprites();
}

void Nibbler::animateSprites()
{
    for (long unsigned int i = player.size()-1; i != 0; i--) {
        if (player[i].type == TAIL) {
            if (player[i].x == player[i-1].x) {
                if (player[i].y > player[i-1].y)
                    player[i].tile = &tail_l;
                else
                    player[i].tile = &tail_r;
            } else {
                if (player[i].x > player[i-1].x)
                    player[i].tile = &tail_u;
                else
                    player[i].tile = &tail_d;
            }
        } else {
            if (player[i].x == player[i-1].x && player[i].x == player[i+1].x) {
                player[i].tile = &body_h;
            } else if (player[i].y == player[i-1].y && player[i].y == player[i+1].y) {
                player[i].tile = &body_v;
            } else if ((player[i].y - 1 == player[i-1].y && player[i].x == player[i-1].x && player[i].x + 1 == player[i+1].x && player[i].y == player[i+1].y) || (player[i].y - 1 == player[i+1].y && player[i].x == player[i+1].x && player[i].x + 1 == player[i-1].x && player[i].y == player[i-1].y)) {
                player[i].tile = &body_b_ld;
            } else if ((player[i].y + 1 == player[i-1].y && player[i].x == player[i-1].x && player[i].x + 1 == player[i+1].x && player[i].y == player[i+1].y) || (player[i].y + 1 == player[i+1].y && player[i].x == player[i+1].x && player[i].x + 1 == player[i-1].x && player[i].y == player[i-1].y)) {
                player[i].tile = &body_b_rd;
            } else if ((player[i].y - 1 == player[i-1].y && player[i].x == player[i-1].x && player[i].x - 1 == player[i+1].x && player[i].y == player[i+1].y) || (player[i].y - 1 == player[i+1].y && player[i].x == player[i+1].x && player[i].x - 1 == player[i-1].x && player[i].y == player[i-1].y)) {
                player[i].tile = &body_b_lu;
            } else if ((player[i].y + 1 == player[i-1].y && player[i].x == player[i-1].x && player[i].x - 1 == player[i+1].x && player[i].y == player[i+1].y) || (player[i].y + 1 == player[i+1].y && player[i].x == player[i+1].x && player[i].x - 1 == player[i-1].x && player[i].y == player[i-1].y)) {
                player[i].tile = &body_b_ur;
            }
        }
    }
}

arcade::Board *Nibbler::getBoard()
{
    cleanBoard();
    drawBoard();
    drawElements();
    drawSnake();
    return board;
}

void Nibbler::resetSnake()
{
    player.clear();
    elements.clear();
    for (short unsigned int i = 0; i < static_cast<short unsigned int>(board_y); i++) {
        for (short unsigned int j = 0; j < static_cast<short unsigned int>(board_x); j++) {
            switch (map[i][j])
            {
            case '=':
                player.push_back(Snake{i, j, 90, BODY, &body_h});
                break;
            case 'o':
                player.push_back(Snake{i, j, 90, HEAD, &head_r});
                break;
            case '<':
                player.push_back(Snake{i, j, 90, TAIL, &tail_r});
                break;
            case '@':
                elements.push_back(Apple{i, j, &item});
                break;
            default:
                break;
            }
        }
    }
    headAtZero();
}

void Nibbler::cleanBoard()
{
    for (short unsigned int y = 0; y < static_cast<short unsigned int>(board_y); y++) {
        for (short unsigned int x = 0; x < static_cast<short unsigned int>(board_x); x++) {
            if (board->getTile({x, y}).getAsset().getCharacters() != wall.getAsset().getCharacters() && board->getTile({x, y}).getAsset().getCharacters() != none.getAsset().getCharacters()) {
                board->setTile({y, x}, none);
            }
        }
    }
}

void Nibbler::drawElements()
{
    for (Apple elem : elements) {
        board->setTile({elem.x, elem.y}, *elem.tile);
    }
}

void Nibbler::drawSnake()
{
    for (Snake elem : player) {
        board->setTile({static_cast<short unsigned int>(elem.x), static_cast<short unsigned int>(elem.y)}, *elem.tile);
    }
}

void Nibbler::drawBoard()
{
    for (short unsigned int i = 0; i < static_cast<short unsigned int>(board_y); i++) {
        for (short unsigned int j = 0; j < static_cast<short unsigned int>(board_x); j++) {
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
}

void Nibbler::headAtZero()
{
    if (player[0].type != HEAD)
        std::reverse(player.begin(), player.end());
}

// checks if there is multiple options for movement
void Nibbler::useMove()
{
    // if above is open and a side is open
    if (player[0].angle == 0 && (isWalkable(player[0].y - 1, player[0].x) || isWalkable(player[0].y + 1, player[0].x)) && (latestKey == arcade::Q || latestKey == arcade::D)) {
        if (isWalkable(player[0].y - 1, player[0].x) && latestKey == arcade::Q) {
            player[0].angle = 270;
            latestKey = arcade::None;
        } else if (isWalkable(player[0].y + 1, player[0].x) && latestKey == arcade::D) {
            player[0].angle = 90;
            latestKey = arcade::None;
        }
    }
    // if below is open and a side is open
    else if (player[0].angle == 180 && (isWalkable(player[0].y - 1, player[0].x) || isWalkable(player[0].y + 1, player[0].x)) && (latestKey == arcade::Q || latestKey == arcade::D)) {
        if (isWalkable(player[0].y - 1, player[0].x) && latestKey == arcade::Q) {
            player[0].angle = 270;
            latestKey = arcade::None;
        } else if (isWalkable(player[0].y + 1, player[0].x) && latestKey == arcade::D) {
            player[0].angle = 90;
            latestKey = arcade::None;
        }
    }
    // if right is open and a side is open
    else if (player[0].angle == 90 && (isWalkable(player[0].y, player[0].x - 1) || isWalkable(player[0].y, player[0].x + 1)) && (latestKey == arcade::Z || latestKey == arcade::S)) {
        if (isWalkable(player[0].y, player[0].x - 1) && latestKey == arcade::Z) {
            player[0].angle = 0;
            latestKey = arcade::None;
        } else if (isWalkable(player[0].y, player[0].x + 1) && latestKey == arcade::S) {
            player[0].angle = 180;
            latestKey = arcade::None;
        }
    }
    // if left is open and a side is open
    else if (player[0].angle == 270 && (isWalkable(player[0].y, player[0].x - 1) || isWalkable(player[0].y, player[0].x + 1)) && (latestKey == arcade::Z || latestKey == arcade::S)) {
        if (isWalkable(player[0].y, player[0].x - 1) && latestKey == arcade::Z) {
            player[0].angle = 0;
            latestKey = arcade::None;
        } else if (getChar(player[0].y, player[0].x + 1) && latestKey == arcade::S) {
            player[0].angle = 180;
            latestKey = arcade::None;
        }
    }
}

bool Nibbler::isTJunction()
{
    if (player[0].angle == 0 && isWalkable(player[0].y - 1, player[0].x) && isWalkable(player[0].y + 1, player[0].x) && !isWalkable(player[0].y, player[0].x - 1) && (latestKey != arcade::Q && latestKey != arcade::D))
        return true;
    else if (player[0].angle == 180 && isWalkable(player[0].y - 1, player[0].x) && isWalkable(player[0].y + 1, player[0].x) && !isWalkable(player[0].y, player[0].x + 1) && (latestKey != arcade::Q && latestKey != arcade::D))
        return true;
    else if (player[0].angle == 90 && isWalkable(player[0].y, player[0].x - 1) && isWalkable(player[0].y, player[0].x + 1) && !isWalkable(player[0].y + 1, player[0].x) && (latestKey != arcade::Z && latestKey != arcade::S))
        return true;
    else if (player[0].angle == 270 && isWalkable(player[0].y, player[0].x - 1) && isWalkable(player[0].y, player[0].x + 1) && !isWalkable(player[0].y - 1, player[0].x) && (latestKey != arcade::Z && latestKey != arcade::S))
        return true;
    return false;
}

char Nibbler::getChar(int y, int x)
{
    return board->getTile({static_cast<unsigned short int>(y), static_cast<unsigned short int>(x)}).getAsset().getCharacters()[0];
}

int Nibbler::getScore() {return score;}

bool Nibbler::isGameOver() const
{
    return gameOver;
}
