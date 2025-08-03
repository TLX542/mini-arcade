/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Nibbler
*/

#include "IGames.hpp"
#include <list>
#include <algorithm>

enum part {HEAD, TAIL, BODY};

struct Snake {
    unsigned short int  x;
    unsigned short int  y;
    unsigned short int  angle;
    part type;
    arcade::Tile *tile;
};

struct Apple {
    unsigned short int  x;
    unsigned short int  y;
    arcade::Tile *tile;
};

class Nibbler : public arcade::IGames {
    public:
        Nibbler();
        ~Nibbler() = default;
        void update(std::vector<arcade::Key> &);
        arcade::Board *getBoard();
        int getScore();
    private:
        bool gameOver = false;
        void useMove();
        void resetSnake();
        void cleanBoard();
        void drawElements();
        void drawSnake();
        void drawBoard();
        void headAtZero();
        short int onlyOneMove();
        bool isTJunction();
        char getChar(int, int);
        void animateSprites();
        bool eatFruit();
        bool isWalkable(int, int);
        void moveHead();
        bool checkEndGame();
        bool isBodyPart(int, int);
        bool isGameOver() const;

        std::vector<std::string> map;
        arcade::Tile head_u;
        arcade::Tile head_d;
        arcade::Tile head_l;
        arcade::Tile head_r;
        arcade::Tile tail_u;
        arcade::Tile tail_d;
        arcade::Tile tail_l;
        arcade::Tile tail_r;
        arcade::Tile body_b_ld;
        arcade::Tile body_b_lu;
        arcade::Tile body_b_rd;
        arcade::Tile body_b_ur;
        arcade::Tile body_h;
        arcade::Tile body_v;
        arcade::Tile wall;
        arcade::Tile none;
        arcade::Tile item;
        unsigned short int  board_x;
        unsigned short int  board_y;
        std::vector<Snake> player;
        std::vector<Apple> elements;
        arcade::Key latestKey;
};
