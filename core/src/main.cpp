/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** main
*/

#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>
#include "DynamicLib.hpp"
#include "IDrawer.hpp"
#include "IGames.hpp"
#include "menu/IMenu.hpp"
#include "Key.hpp"

using CreateDrawerFunc = arcade::IDrawer* (*)();
using CreateGameFunc = arcade::IGames* (*)();
using CreateMenuFunc = arcade::IMenu* (*)(arcade::IDrawer*);


int main(int argc, const char **argv)
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <graphics_dynamic_lib>" << std::endl;
        return 84;
    }

    try {
        Handler handler;
        std::string graphicsLibPath = argv[1];
        std::string symbolName;
        if (graphicsLibPath.find("ncurses") != std::string::npos) {
            symbolName = "ncurses";
            handler.setGraph("ncurses");
        } else if (graphicsLibPath.find("sdl") != std::string::npos) {
            symbolName = "sdl";
            handler.setGraph("sdl");
        } else if (graphicsLibPath.find("caca") != std::string::npos) {
            symbolName = "caca";
            handler.setGraph("caca");
        } else if (graphicsLibPath.find("sfml") != std::string::npos) {
            symbolName = "sfml";
            handler.setGraph("sfml");
        } else {
            throw std::runtime_error("Unknown lib: " + graphicsLibPath);
        }
        
        DynamicLib *graphicsLib = new DynamicLib (graphicsLibPath);
        CreateDrawerFunc createDrawer = graphicsLib->getSymbol<CreateDrawerFunc>(symbolName);
        arcade::IDrawer *drawer = createDrawer();
        bool exitProgram = false;
        CreateGameFunc createGame = nullptr;
        DynamicLib *gameLib = new DynamicLib ("lib/arcade_menu.so");
        arcade::IGames *game = nullptr;
        bool swappedGraphs = false;
        while (!exitProgram) {
            if (swappedGraphs == false || handler.getGame().compare("none") == 0) {
                swappedGraphs = false;
                DynamicLib menuLib("lib/arcade_menu.so");
                CreateMenuFunc createMenu = menuLib.getSymbol<CreateMenuFunc>("menu");
                arcade::IMenu *menu = createMenu(drawer);
                std::string chosenPath = menu->run(handler);
                delete menu;
                if (chosenPath.empty()) {
                    exitProgram = true;
                    break;
                }
                if (handler.graphOrGame(chosenPath)) {
                    if (createGame == nullptr || handler.swapGame()) {
                        delete gameLib;
                        gameLib = new DynamicLib (chosenPath);
                        if (chosenPath.find("snake") != std::string::npos)
                        {
                            drawer->clear();
                            createGame = gameLib->getSymbol<CreateGameFunc>("snake");
                            handler.setGame("snake");
                        }
                        else if (chosenPath.find("nibbler") != std::string::npos)
                        {
                            drawer->clear();
                            createGame = gameLib->getSymbol<CreateGameFunc>("nibbler");
                            handler.setGame("nibbler");
                        }
                        
                        if (!createGame) {
                            std::cerr << "ERROR" << std::endl;
                            continue;
                        }
                        if (handler.swapGame())
                            handler.newGame();
                    }
                    game = createGame();
                } else {
                    if (handler.swapGraph()) {
                        drawer->closeBoard();
                        if (chosenPath.find("ncurses") != std::string::npos) {
                            symbolName = "ncurses";
                            handler.setGraph("ncurses");
                        }
                        else if (chosenPath.find("sdl") != std::string::npos) {
                            symbolName = "sdl";
                            handler.setGraph("sdl");
                        }
                        else if (chosenPath.find("caca") != std::string::npos) {
                            symbolName = "caca";
                            handler.setGraph("caca");
                        }
                        else if (chosenPath.find("sfml") != std::string::npos) {
                            symbolName = "sfml";
                            handler.setGraph("sfml");
                        }
                        else {
                            throw std::runtime_error("Unknown lib: " + chosenPath);
                        }
                        graphicsLib = new DynamicLib (chosenPath);
                        createDrawer = graphicsLib->getSymbol<CreateDrawerFunc>(symbolName);
                        drawer = createDrawer();
                        handler.newGraph();
                        swappedGraphs = true;
                        continue;
                    }
                }
            } else {
                swappedGraphs = false;
            }
            drawer->clear();
            bool running = true;
            while (running) {
                auto inputs = drawer->getInputs();
                if ((inputs.size() != 0 && inputs[0] == arcade::Escape) || game->isGameOver()) {
                    running = false;
                    handler.setGame("none");
                    continue;
                } else if ((inputs.size() != 0 && inputs[0] == arcade::I)) {
                    handler.newGame();
                    running = false;
                    continue;
                } else if ((inputs.size() != 0 && inputs[0] == arcade::O)) {
                    handler.newGraph();
                    running = false;
                    continue;
                }
                game->update(inputs);
                drawer->drawBoard(*game->getBoard(), game->getScore());
                handler.setScore(game->getScore());
                std::this_thread::sleep_for(std::chrono::milliseconds(120));
            }
            if (handler.swapGame())
                delete game;
        }
        drawer->closeBoard();
    } catch (const std::exception &e) {
        std::cerr << "Error(s): " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
