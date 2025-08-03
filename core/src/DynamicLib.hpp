/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** DynamicLib
*/

#ifndef DYNAMICLIB_HPP_
#define DYNAMICLIB_HPP_

#include "Error.hpp"

class DynamicLib {
    public:
        DynamicLib(const std::string &libPath);
        ~DynamicLib();
        template <typename S>
        S getSymbol(const std::string &symbolName)
        {
            S func = reinterpret_cast<S>(dlsym(lib, symbolName.c_str()));
            const char* dlsym_error = dlerror();
            if (dlsym_error) {
                throw std::runtime_error(dlsym_error);
            }
            return func;
        }
        
    private:
        void *lib = nullptr;
};


#endif
