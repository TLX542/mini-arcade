/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Drawer
*/

#include "Drawer.hpp"
#include <stdexcept>
#include <iostream>

namespace graphics::sdl2
{

    Drawer::Drawer(const std::string &title)
    {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            throw std::runtime_error("SDL_Init failed");
        }
    
        window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 760, 910, SDL_WINDOW_SHOWN);
        if (!window) {
            throw std::runtime_error(SDL_GetError());
        }
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) {
            throw std::runtime_error(SDL_GetError());
        }
        if (TTF_Init() < 0) {
            SDL_Log("Erreur TTF_init: %s", TTF_GetError());
            return;
        }
        font = TTF_OpenFont("./graphicals/sdl/gameFont.ttf", 40);
        if (!font) {
            SDL_Log("Erreur TTF_OpenFont: %s", TTF_GetError());
            return;
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    }

    Drawer::~Drawer()
    {
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);
    }

    void Drawer::drawBoard(const arcade::Board &board, int score)
    {
        arcade::Vector<unsigned short> boardSize = board.getSize();

        clear();
        for (unsigned short y = 0; y < boardSize.y; y++) {
            for (unsigned short x = 0; x < boardSize.x; x++) {
                arcade::Vector<unsigned short> coords{x, y};
                try {
                    if (textures.find(&board.getTile(coords)) == textures.end()) {
                        surface = IMG_Load(board.getTile(coords).getAsset().getFilePath().c_str());
                        if (!surface)
                            continue;
                        texture = SDL_CreateTextureFromSurface(renderer, surface);
                        textures[&board.getTile(coords)] = texture;
                    }
                    SDL_Rect destRect = { static_cast<int>(x * TILE_SIZE), static_cast<int>(y * TILE_SIZE) + 150, TILE_SIZE, TILE_SIZE };
                    SDL_RenderCopy(renderer, textures[&board.getTile(coords)], nullptr, &destRect);
                } catch (const std::exception &e) {
                    exit(84);
                }
            }
        }
        displayScore(score);
        display();
    }
    
    void Drawer::displayScore(int score)
    {
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, "Score:", {255, 255, 255, 255});
        if (!textSurface) {
            SDL_Log("Erreur TTF_RenderText_Blended: %s", TTF_GetError());
            TTF_CloseFont(font);
            return;
        }
    
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        if (!textTexture) {
            SDL_Log("Erreur SDL_CreateTextureFromSurface: %s", SDL_GetError());
            SDL_FreeSurface(textSurface);
            TTF_CloseFont(font);
            return;
        }
        SDL_Rect rect ({100, 65, 150, 80});
        SDL_RenderCopy(renderer, textTexture, nullptr, &rect);

        textSurface = TTF_RenderText_Solid(font, std::to_string(score).c_str(), {255, 255, 255, 255});
        if (!textSurface) {
            SDL_Log("Erreur TTF_RenderText_Blended: %s", TTF_GetError());
            TTF_CloseFont(font);
            return;
        }
    
        textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        if (!textTexture) {
            SDL_Log("Erreur SDL_CreateTextureFromSurface: %s", SDL_GetError());
            SDL_FreeSurface(textSurface);
            TTF_CloseFont(font);
            return;
        }
        rect.x = 260;
        rect.w = std::to_string(score).length() * 25;
        SDL_RenderCopy(renderer, textTexture, nullptr, &rect);
        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);
    }

    std::vector<arcade::Key> Drawer::getInputs()
    {
        std::vector<arcade::Key> inputs;
        SDL_Event event;
    
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                inputs.push_back(arcade::Key::Escape);
            }
            if (event.type == SDL_KEYDOWN) {
                auto it = mappedKeys.find(event.key.keysym.sym);
                if (it != mappedKeys.end()) {
                    inputs.push_back(it->second);
                }
            }
        }
        return inputs;
    }
    

    void Drawer::closeBoard()
    {
        for (auto &pair : textures) {
            if (pair.second)
                SDL_DestroyTexture(pair.second);
        }
        textures.clear();
        if (renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        if (window != nullptr) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }
        SDL_Quit();
    }
    
    void Drawer::drawText(const std::string &text, const int &position, const arcade::Color &)
    {
        SDL_Color sdlColor = { 255, 255, 255, 255};
    
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, text.c_str(), sdlColor);
        if (!textSurface) {
            SDL_Log("Erreur TTF_RenderText_Blended: %s", TTF_GetError());
            TTF_CloseFont(font);
            return;
        }
    
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        if (!textTexture) {
            SDL_Log("Erreur SDL_CreateTextureFromSurface: %s", SDL_GetError());
            SDL_FreeSurface(textSurface);
            TTF_CloseFont(font);
            return;
        }
    
        // SDL_Rect dstRect = { 0, 0, 800, 800 };
        SDL_Rect rect;
        rect.x = (760 - text.size() * 15.5) / 2;
        if (text.compare("=== Choisissez un jeu ===") == 0)
            rect.y = (910 / 2 - 910 * 0.30) + (position + 1) * 50;
        else
            rect.y = (910 / 2 - 910 * 0.30) + position * 50;
        rect.h = textSurface->h;
        rect.w = textSurface->w;
        SDL_RenderCopy(renderer, textTexture, nullptr, &rect);
    
        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);
    }
    
    void Drawer::clear()
    {
        SDL_RenderClear(renderer);
    }

    void Drawer::display()
    {
        SDL_RenderPresent(renderer);
    }
}
