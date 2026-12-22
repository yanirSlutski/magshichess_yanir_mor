#include "Bishop.h"




//constructor
Pieces::Bishop::Bishop(bool color, std::string pos) : QRB(color, pos)
{
	this->_hasMoved = false;
}

//destructor
Pieces::Bishop::~Bishop()
{

}

//check if the bishop can move to the position specefied
bool Pieces::Bishop::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	if (checkMoveInOneDirection(move, -1, -1, board) || //check up and left
		checkMoveInOneDirection(move, 1, 1, board)   || //check down and right
		checkMoveInOneDirection(move, -1, 1, board)  || //check up and right
		checkMoveInOneDirection(move, 1, -1, board))	//check down and left
	{
		return true;
	}

	return false;
}


