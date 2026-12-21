#pragma once
#include <stdexcept>
#include <string.h>
#include <iostream>

class wrongPosition : public std::exception
{
public:
	const char* what() const noexcept override
	{
		return "ERROR: position of piece is different from src pos it got in board";
	}
};

class outOfBounds : public std::exception
{
public:
	const char* what() const noexcept override
	{
		return "ERROR: out of board bounds";
	}
};