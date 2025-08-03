/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-arcade-nathan.flachat
** File description:
** Vector
*/

#ifndef ARCADE_VECTOR_HPP
    #define ARCADE_VECTOR_HPP

namespace arcade {
    template <typename T>
    class Vector {
      public:
        Vector(T x = 0, T y = 0)
            :   x(x), y(y)                              {}
        Vector(const Vector &)                          = default;
        ~Vector()                                       = default;

        T                                               x;
        T                                               y;
    };
};

#endif /* !ARCADE_VECTOR_HPP */
