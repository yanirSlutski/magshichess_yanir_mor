#include "Rook.h"




//constructor
Pieces::Rook::Rook(bool color, std::string pos) : QRB(color, pos)
{
	this->_hasMoved = false;
}

//destructor
Pieces::Rook::~Rook()
{

}

//check if THE ROOK! can move to the position specefied
//TODO add expetions
bool Pieces::Rook::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	if (checkMoveInOneDirection(move, -1, 0, board) || // check straight up
		checkMoveInOneDirection(move, 0, 1, board) || // check straight right
		checkMoveInOneDirection(move, 1, 0, board) || // check straight down
		checkMoveInOneDirection(move, 0, -1, board))// check straight left
	{
		return true;
	}

	return false;
}


