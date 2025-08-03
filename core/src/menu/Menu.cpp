/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Menu
*/

#include "Menu.hpp"


namespace arcade {

    MenuGame::MenuGame(IDrawer *d) : drawer(d)
    {
        std::vector<std::string> filenames;
        DIR* dir = opendir("./lib");
        if (dir == nullptr) {
            perror("opendir");
        }

        struct dirent* entry;
        while ((entry = readdir(dir)) != nullptr) {
            std::string temp(entry->d_name);
            if (temp == "." || temp == "..")
                continue;
            if (temp.compare("arcade_menu.so") != 0 && temp.rfind("arcade_", 0) == 0 && temp.size() >= 3 && temp.substr(temp.size() - 3) == ".so")
                filenames.push_back(temp);
        }
        closedir(dir);
        for (std::string file : filenames) {
            if (file.compare("arcade_sdl2.so") == 0 || file.compare("arcade_ncurses.so") == 0 ||file.compare("arcade_sfml.so") == 0  || file.compare("arcade_libcaca.so") == 0)
                availableGraphs.push_back("./lib/" + file);
            else
                availableGames.push_back("./lib/" + file);
        }
        selectedGraph = availableGraphs.size();
        selectedGame = 0;
    }

    std::string MenuGame::keyToChar(arcade::Key key)
    {
        if (arcade::Key::A == key)
            return "A";
        else if (arcade::Key::B == key)
            return "B";
        else if (arcade::Key::C == key)
            return "C";
        else if (arcade::Key::D == key)
            return "D";
        else if (arcade::Key::E == key)
            return "E";
        else if (arcade::Key::F == key)
            return "F";
        else if (arcade::Key::G == key)
            return "G";
        else if (arcade::Key::H == key)
            return "H";
        else if (arcade::Key::I == key)
            return "I";
        else if (arcade::Key::J == key)
            return "J";
        else if (arcade::Key::K == key)
            return "K";
        else if (arcade::Key::L == key)
            return "L";
        else if (arcade::Key::M == key)
            return "M";
        else if (arcade::Key::N == key)
            return "N";
        else if (arcade::Key::O == key)
            return "O";
        else if (arcade::Key::P == key)
            return "P";
        else if (arcade::Key::Q == key)
            return "Q";
        else if (arcade::Key::R == key)
            return "R";
        else if (arcade::Key::S == key)
            return "S";
        else if (arcade::Key::T == key)
            return "T";
        else if (arcade::Key::U == key)
            return "U";
        else if (arcade::Key::V == key)
            return "V";
        else if (arcade::Key::W == key)
            return "W";
        else if (arcade::Key::X == key)
            return "X";
        else if (arcade::Key::Y == key)
            return "Y";
        else if (arcade::Key::Z == key)
            return "Z";
        else
            return "";
    }

    std::string MenuGame::run(Handler &handler)
    {
        handler.setGames(availableGames);
        handler.setGraphs(availableGraphs);
        bool exitMenu = false;
        bool writeName = false;
        if (handler.swapGame()) {
            handler.newGame();
            return handler.getGames()[handler.newGame()];
        } else if (handler.swapGraph()) {
            handler.newGraph();
            return handler.getGraphs()[handler.newGraph()];
        }
        while (!exitMenu) {
            drawer->clear();
            renderMenu(handler.getSnakeScore(), handler.getNibblerScore(), handler.getName(), writeName);
            
            auto inputs = drawer->getInputs();
            if (writeName == true) {
                if (inputs.size() != 0 && inputs[0] == arcade::Enter) {
                    writeName = false;
                } else if (inputs.size() != 0 && inputs[0] == arcade::Escape) {
                    exitMenu = true;
                } else if (inputs.size() != 0 && inputs[0] == arcade::Backspace) {
                    if (handler.getName().length() != 0)
                        handler.getName().pop_back();
                } else if (inputs.size() != 0) {
                    handler.getName().append(keyToChar(inputs[0]));
                }
            } else {
                if (inputs.size() != 0 && inputs[0] == arcade::Z) {
                    if (selectedGame > 0 || selectedGraph > -1) {
                        selectedGame--;
                        selectedGraph--;
                    }
                } else if (inputs.size() != 0 && inputs[0] == arcade::S) {
                    if (selectedGraph < static_cast<int>(availableGraphs.size() - 1) || selectedGame < static_cast<int>(availableGames.size() - 1)) {
                        selectedGraph++;
                        selectedGame++;
                    }
                } else if (inputs.size() != 0 && (inputs[0] == arcade::P || inputs[0] == arcade::Enter)){
                    if (selectedGame >= 0) {
                        if (handler.getGame() != handler.getGames()[selectedGame])
                            handler.newGame();
                        return handler.getGames()[selectedGame];
                    }
                    if (selectedGraph >= 0 && selectedGame <= -1) {
                        if (handler.getGraphs()[selectedGraph].find(handler.getGraph()) == std::string::npos) {
                            handler.newGraph();
                            return handler.getGraphs()[selectedGraph];
                        }
                    }
                    if (selectedGraph == -1)
                        writeName = true;
                } else if (inputs.size() != 0 && inputs[0] == arcade::Escape) {
                    exitMenu = true;
                } else if (inputs.size() != 0 && (inputs[0] == arcade::O)) {
                    return handler.getGraphs()[handler.newGraph()];
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        return std::string();
    }

    void MenuGame::renderMenu(int snake, int nibbler, std::string &name, bool writeName)
    {
        std::string option;
        int pos = 0;
        if (selectedGraph == -1) {
            if (writeName)
                drawer->drawText("~ Name: " + name, pos - 3, Color::White);
            else
                drawer->drawText("> Name: " + name, pos - 3, Color::White);
        } else {
            drawer->drawText("  Name: " + name, pos - 3, Color::White);
        }
        drawer->drawText("==== Modes graphique ====", pos, Color::White);
        pos++;
        for (size_t i = 0; i < availableGraphs.size(); i++) {
            option = availableGraphs[i];
            if (static_cast<int>(i) == selectedGraph) {
                option = ">" + option;
            } else {
                option = " " + option;
            }
            drawer->drawText(option, pos, Color::White);
            pos++;
        }
        pos++;
        drawer->drawText("=== Choisissez un jeu ===", pos, Color::White);
        pos++;
        pos++;
        for (size_t i = 0; i < availableGames.size(); i++) {
            option = availableGames[i];
            if (static_cast<int>(i) == selectedGame) {
                option = ">" + option;
            } else {
                option = " " + option;
            }
            drawer->drawText(option, pos, Color::White);
            pos++;
        }
        pos++;
        drawer->drawText("Total Score: " + std::to_string(snake + nibbler), pos, Color::White);
        pos++;
        drawer->drawText("Snake Score: " + std::to_string(snake) + "  Nibbler Score: " + std::to_string(nibbler), pos, Color::White);
        drawer->display();
    }

    extern "C" IMenu* menu(IDrawer* drawer)
    {
        return new MenuGame(drawer);
    }

}