#pragma once
#include <string>
#include <iostream>
#include "Utils.h"
#include "Exeptions.h"


class Piece
{
protected:
	//fields
	bool _color; //false/0 = white, true/1 = black
	std::string _pos; //example: "e4"
	bool _hasMoved; //used for pawn, king, rook for their special moves

	void isSamePosAsBoard(std::string pos) const;

public:
	//methods
	Piece(bool color, std::string pos);
	~Piece();

	//getters
	bool getColor() const;
	std::string getPos() const;
	bool getHasMoved() const;

	//setters
	void setPos(std::string pos);
	

	//extra
	virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const = 0;//returns true if the move is valid false otherwise
};