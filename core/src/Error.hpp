/*
** EPITECH PROJECT, 2025
** B-OOP-400-NCY-4-1-tekspice-william.sitt
** File description:
** ErrorParse
*/

#ifndef Error_HPP_
#define Error_HPP_

#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>
#include <dlfcn.h>
#include <fstream>

class Error: public std::exception {
	public:
		Error(std::ostream &, const std::string &) throw();
		virtual ~Error(void) throw();
		const char *what(void) const throw();

	private:
		std::string _message;
		std::ostream &_os;
};

#endif /* !ErrorParse_HPP_ */