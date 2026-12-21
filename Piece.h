#pragma once
#include <string>
#include <iostream>

#define BLACK true
#define WHITE false

class Piece
{
protected:
	//fields
	bool _color; //false/0 = white, true/1 = black
	std::string _pos; //example: "e4"
	bool _hasMoved; //used for pawn, king, rook for their special moves

public:
	//methods
	Piece(bool color, std::string pos);
	~Piece();

	//getters
	bool getColor() const;
	std::string getPos() const;
	bool getHasMoved() const;

	//extra
	//virtual int move() = 0;

};