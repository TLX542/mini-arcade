/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Handler
*/

#pragma once

#include <iostream>
#include <ostream>
#include <vector>
#include <fstream>

class Handler {
    public:
        Handler();
        ~Handler();
        bool isDigitsOnly(const std::string&);
        void setScore(int);
        bool swapGraph();
        void setGame(std::string);
        void setGraph(std::string);
        bool swapGame();
        short newGame();
        short newGraph();
        void setGames(std::vector<std::string>);
        void setGraphs(std::vector<std::string>);
        int getNibblerScore();
        int getSnakeScore();
        std::string &getName();
        bool graphOrGame(std::string &);
        std::string &getGame();
        std::string &getGraph();
        std::vector<std::string> getGraphs();
        std::vector<std::string> getGames();

    protected:
        bool _exitProgram;
        int _snakeScore;
        int _nibblerScore;
        bool _swapGame;
        bool _swapGraph;
        std::string _currentGame;
        std::string _currentGraph;
        std::string _name;
        std::vector<std::string> _availableGames;
        std::vector<std::string> _availableGraphs;
};
