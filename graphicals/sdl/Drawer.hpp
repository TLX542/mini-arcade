/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Drawer
*/

#ifndef GRAPHICS_SDL2_DRAWER_HPP
    #define GRAPHICS_SDL2_DRAWER_HPP

    #define TILE_SIZE                                   (unsigned int) 40

    #include "../../core/src/IDrawer.hpp"

    #include <SDL2/SDL.h>
    #include <SDL2/SDL_ttf.h>
    #include <SDL2/SDL_image.h>
    #include <unordered_map>

namespace graphics::sdl2 {
    class Drawer : public arcade::IDrawer {
      private:
        struct RGB {
            unsigned char                               r;
            unsigned char                               g;
            unsigned char                               b;
            unsigned char                               a = 255;
        };

        SDL_Window                                      *window;
        SDL_Renderer                                    *renderer;
        TTF_Font*                                       font;
        std::map<const arcade::Tile *, SDL_Texture *>   textures;
        const std::unordered_map<SDL_Keycode, arcade::Key> mappedKeys = {
            {SDLK_ESCAPE, arcade::Key::Escape},
            {SDLK_SPACE, arcade::Key::Space},
            {SDLK_a, arcade::Key::A},
            {SDLK_b, arcade::Key::B},
            {SDLK_c, arcade::Key::C},
            {SDLK_d, arcade::Key::D},
            {SDLK_e, arcade::Key::E},
            {SDLK_f, arcade::Key::F},
            {SDLK_g, arcade::Key::G},
            {SDLK_h, arcade::Key::H},
            {SDLK_i, arcade::Key::I},
            {SDLK_j, arcade::Key::J},
            {SDLK_k, arcade::Key::K},
            {SDLK_l, arcade::Key::L},
            {SDLK_m, arcade::Key::M},
            {SDLK_n, arcade::Key::N},
            {SDLK_o, arcade::Key::O},
            {SDLK_p, arcade::Key::P},
            {SDLK_q, arcade::Key::Q},
            {SDLK_r, arcade::Key::R},
            {SDLK_s, arcade::Key::S},
            {SDLK_t, arcade::Key::T},
            {SDLK_u, arcade::Key::U},
            {SDLK_v, arcade::Key::V},
            {SDLK_w, arcade::Key::W},
            {SDLK_x, arcade::Key::X},
            {SDLK_y, arcade::Key::Y},
            {SDLK_z, arcade::Key::Z},
            {SDLK_RETURN, arcade::Key::Enter},
            {SDLK_BACKSPACE, arcade::Key::Backspace},
        };
        const std::unordered_map<arcade::Color, const RGB> mappedColors = {
            {arcade::Color::Black,  {0, 0, 0}},
            {arcade::Color::Red,    {255, 0, 0}},
            {arcade::Color::Green,  {0, 255, 0}},
            {arcade::Color::Yellow, {255, 255, 0}},
            {arcade::Color::Blue,   {0, 0, 255}},
            {arcade::Color::Magenta,{255, 0, 255}},
            {arcade::Color::Cyan,   {0, 255, 255}},
            {arcade::Color::White,  {255, 255, 255}},
        };
        SDL_Texture *texture;
        SDL_Surface *surface;
        void displayScore(int);
      public:
        Drawer(const std::string &);
        ~Drawer();

        void                                            drawBoard(const arcade::Board &, int);
        std::vector<arcade::Key>                 getInputs();
        void                                            closeBoard();
        void drawText(const std::string &text, const int &position, const arcade::Color &color);
        void clear();
        void display();
    };
}

#endif /* !GRAPHICS_SDL2_DRAWER_HPP */
