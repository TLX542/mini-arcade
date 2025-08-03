/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** DynamicLib
*/

#include "DynamicLib.hpp"
#include <string>

DynamicLib::DynamicLib(const std::string &libPath)
{
    lib = dlopen(libPath.c_str(), RTLD_NOW);

    if (lib == nullptr){
        std::cerr << dlerror() << std::endl;
    }
}

DynamicLib::~DynamicLib()
{
    if (lib)
        dlclose(lib);
}
