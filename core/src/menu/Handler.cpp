/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Handler
*/

#include "Handler.hpp"

Handler::Handler()
{
    std::string myline;
    std::ifstream myfile;
    unsigned short line = 0;

    myfile.open("SAVEDATA");
    if (myfile.is_open()) {
        while (std::getline(myfile, myline)) {
            switch (line)
            {
            case 0:
                _name = myline;
                break;
            case 1:
                if (isDigitsOnly(myline))
                    _snakeScore = std::stoi(myline);
                else
                    _snakeScore = 0;
                break;
            case 2:
                if (isDigitsOnly(myline))
                    _nibblerScore = std::stoi(myline);
                else
                    _nibblerScore = 0;
                break;
            default:
                break;
            }
            line++;
        }
    myfile.close(); 
    } else {
        _nibblerScore = 0;
        _snakeScore = 0;
    }
    _swapGame = false;
    _swapGraph = false;
    _currentGame = "none";
}

Handler::~Handler()
{
    std::ofstream file("SAVEDATA"); 

    if (!file)
        return;
    file << _name + "\n";
    file << std::to_string(_snakeScore) + "\n";
    file << std::to_string(_nibblerScore) + "\n";
    file.close();
}

bool Handler::isDigitsOnly(const std::string& str)
{
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}

void Handler::setScore(int newScore)
{
    if (_currentGame.compare("nibbler") == 0) {
        if (_nibblerScore < newScore)
            _nibblerScore = newScore;
    } else if (_currentGame.compare("snake") == 0) {
        if (_snakeScore < newScore)
            _snakeScore = newScore;
    }
}

bool Handler::swapGraph() {return _swapGraph;}

void Handler::setGame(std::string newGame)
{
    _currentGame = newGame;
}

bool Handler::swapGame() {return _swapGame;}

short Handler::newGame()
{
    _swapGame = !_swapGame;
    if (_availableGames.size() == 0)
        return 0;
    for (short i = 0; i < static_cast<short>(_availableGames.size() - 1); i++) {
        if (_availableGames[i].find(_currentGame) != std::string::npos) {
            if (i == static_cast<short>(_availableGames.size() - 1))
                return 0;
            else
                return i + 1;
        }
    }
    return 0;
}

void Handler::setGames(std::vector<std::string> gameList)
{
    _availableGames = gameList;
}

int Handler::getNibblerScore() {return _nibblerScore;}
int Handler::getSnakeScore() {return _snakeScore;}
std::string &Handler::getName() {return _name;}

// return false if graphical path or true if game path
bool Handler::graphOrGame(std::string &path)
{
    for (int i = 0; i < static_cast<int>(_availableGames.size()); i++) {
        if (_availableGames[i] == path)
            return true;
    }
    return false;
}

short Handler::newGraph()
{
    _swapGraph = !_swapGraph;
    if (_availableGraphs.size() == 0)
        return 0;
    for (short i = 0; i < static_cast<short>(_availableGraphs.size() - 1); i++) {
        if (_availableGraphs[i].find(_currentGraph) != std::string::npos) {
            if (i == static_cast<short>(_availableGraphs.size() - 1))
                return 0;
            else
                return i + 1;
        }
    }
    return 0;
}

std::string &Handler::getGame()
{
    return _currentGame;
}

std::string &Handler::getGraph()
{
    return _currentGraph;
}

void Handler::setGraph(std::string graph)
{
    _currentGraph = graph;
}

void Handler::setGraphs(std::vector<std::string> list)
{
    _availableGraphs = list;
}

std::vector<std::string> Handler::getGraphs()
{
    return _availableGraphs;
}

std::vector<std::string> Handler::getGames()
{
    return _availableGames;
}