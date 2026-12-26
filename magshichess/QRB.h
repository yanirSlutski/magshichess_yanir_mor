#pragma once
#include "Piece.h"


class QRB : public Piece // this class is used for binding QUEEN, ROCK AND BISHOP
{

public:

	//constructor and destructor
	QRB(bool color, std::string pos);
	~QRB();


protected:
	//checks if the dst squre is in a straight line from the src square and there is nothing between them (diagnle, horizantol or vertical lines)
	virtual bool checkMoveInOneDirection(std::string move, int yDirection, int xDirection, Piece* (&board)[ROW][COL]) const;
};