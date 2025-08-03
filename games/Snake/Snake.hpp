#include "IGames.hpp"
#include <list>
#include "../../core/src/IDrawer.hpp"

struct body {
    int x;
    int y;
    int angle;
    arcade::Tile *tile;
};

struct apple {
    int x;
    int y;
    arcade::Tile *tile;
};

class snakeGame : public arcade::IGames {
public:
    snakeGame();
    ~snakeGame() = default;
    void update(std::vector<arcade::Key> &);
    arcade::Board *getBoard();
    void genApple();
    void createSnake();
    void displaySnake();
    void clearBoard();
    int getScore();
    bool isGameOver() const;
    bool checkAppleSpawn(short unsigned int, short unsigned int);
private:
    bool gameOver = false;
    std::vector <body> b;
    apple appl;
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
    int mx;
    int my;
    arcade::Key dir;
    arcade::Direction currentDirection;
    std::vector<std::string> map;
};

