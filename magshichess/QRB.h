#pragma once
#include "Piece.h"


class QRB : public Piece // this class is used for binding QUEEN, ROCK AND BISHOP
{

public:
	QRB(bool color, std::string pos);
	~QRB();


protected:
	virtual bool checkMoveInOneDirection(std::string move, int yDirection, int xDirection, Piece* (&board)[ROW][COL]) const;
};