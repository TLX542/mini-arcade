/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-tekspice-william.sitt
** File description:
** ErrorParse
*/

#include "Error.hpp"

Error::Error(std::ostream &os, const std::string &message) throw() : _os(os) {
	_message = message;
}

Error::~Error(void) throw()
{}

const char *Error::what(void) const throw()
{
	return _message.c_str();
}