#include "Queen.h"




//constructor
Pieces::Queen::Queen(bool color, std::string pos) : QRB(color, pos)
{
	this->_hasMoved = false;
}

//destructor
Pieces::Queen::~Queen()
{

}

//check if the queen can move to the position specefied
bool Pieces::Queen::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	bool isValid = false;
	for (int y = -1; y <= 1 && !isValid; y++)
	{
		for (int x = -1; x <= 1 && !isValid; x++)
		{
			if (!(x == 0 && y == 0))
			{
				isValid = checkMoveInOneDirection(move, y, x, board);
			}
		}
	}

	return isValid;
}


