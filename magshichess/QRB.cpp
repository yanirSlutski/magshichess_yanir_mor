#include "QRB.h"

QRB::QRB(bool color, std::string pos) : Piece(color, pos)
{

}

QRB::~QRB()
{

}

//TODO ADD EXPETIONS AND CATCH AND DOCS STRING TO FUNCTIONS
bool QRB::checkMoveInOneDirection(std::string move, int yDirection, int xDirection, Piece* (&board)[ROW][COL]) const
{
	bool isValid = false;
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
	Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);

	isSamePosAsBoard(move.substr(0, 2));// throw expetion if this piece pos != src pos

	int x = srcCol + xDirection;
	int y = srcRow + yDirection;


	while (0 < x && x < COL && 0 < y && y < ROW)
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