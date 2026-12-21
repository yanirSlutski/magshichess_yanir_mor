#include "Rook.h"



//constructor
Pieces::Rook::Rook(bool color, std::string pos) : Piece(color, pos)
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

//TODO ADD EXPETIONS AND CATCH AND DOCS STRING TO FUNCTIONS
bool Pieces::Rook::checkMoveInOneDirection(std::string move, int yDirection, int xDirection, Piece* (&board)[ROW][COL]) const
{
	bool isValid = false;
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
	Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);

	int x = srcCol + xDirection;
	int y = srcRow + yDirection;


	while(0 < x && x < COL && 0 < y && y < ROW)
	{
		if (x == dstCol && y == dstRow)
		{
			isValid = true;
			break;
		}// no need for else block because break already does the same thing
		
		if (board[y][x] != nullptr)
		{
			break;
		}

		x += xDirection;
		y += yDirection;

	}

	return isValid;
}
