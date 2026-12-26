#pragma once
#include <stdexcept>
#include <string.h>
#include <iostream>

//when there is a mismatch between the piece pos and the board pos for that piece
class wrongPosition : public std::exception
{
public:
	const char* what() const noexcept override
	{
		return "ERROR: position of piece is different from src pos it got in board";
	}
};

//when the mov is out of bounds
class outOfBounds : public std::exception
{
public:

	const char* what() const noexcept override
	{
		return "ERROR: out of board bounds";
	}
};

//when trying to crate two kings if the same color on one board
class twoKingsOfSameColor : public std::exception
{
public:
	const char* what() const noexcept override
	{
		return "ERROR: tried to make two kings of the same color";
	}
};

//when a king of a color wasnt crated
class noKing : public std::exception
{
public:
	const char* what() const noexcept override
	{
		return "ERROR: didnt make a king of one of the colors or both";
	}
};



