#pragma once
#include <string>
#include <iostream>
#include "Utils.h"
#include "Exeptions.h"


class Piece
{
protected:
	//fields
	bool _color; //false = white, true = black
	std::string _pos; //example: "e4"
	bool _hasMoved; //used for pawn, king, rook for their special moves

	//throws exeption if the there is a mismatch between the piece pos and the board pos for that piece
	void isSamePosAsBoard(std::string pos) const;

public:
	//methods

	//constructor and destructor
	Piece(bool color, std::string pos);
	~Piece();

	//getters
	bool getColor() const;
	std::string getPos() const;
	bool getHasMoved() const;

	//setters
	void setPos(std::string pos);
	void setHasMoved(bool hasMoved);
	
	//returns true if the move is valid false otherwise
	virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const = 0;
};