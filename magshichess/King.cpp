#include "King.h"

Pieces::King::King(bool color, std::string pos) : Piece(color, pos)
{

}

Pieces::King::~King()
{

}

//returns true if the move is valid false otherwise
bool Pieces::King::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	bool isValid = false;
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
	Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);

	isSamePosAsBoard(move.substr(0, 2));

	for (int y = -1; y <= 1 && !isValid; y++)// go over all surrounding squares and avoid the current square
	{
		for (int x = -1; x <= 1 && !isValid; x++)
		{
			if (!(y == 0 && x == 0))//only if not current square
			{
				if (srcRow + y == dstRow && srcCol + x == dstCol)
				{
					isValid = true;
				}
			}
		}
	}
	
	return isValid;
}