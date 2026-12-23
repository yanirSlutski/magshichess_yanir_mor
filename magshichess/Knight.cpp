#include "Knight.h"

Pieces::Knight::Knight(bool color, std::string pos) : Piece(color, pos)
{

}

Pieces::Knight::~Knight()
{

}

//returns true if the move is valid false otherwise
bool Pieces::Knight::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	bool isValid = false;
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
	Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);

	isSamePosAsBoard(move.substr(0, 2));

	for (int y = -2 ; y < 3 ; y++)
	{
		//cant have y 0 because knight can move to a place adjacent to it
		if (y != 0)
		{
			for (int x = -2; x < 3; x++)
			{
				//cant have x and y be the same because knight cant move diagnoly
				//cant have x 0 because knight can move to a place adjacent to it
				if (x != y && x * -1 != y && x != 0)
				{
					if (srcRow + y == dstRow && srcCol + x == dstCol)
					{
						isValid = true;
					}
				}
			}
		}

	} 
	return isValid;
}