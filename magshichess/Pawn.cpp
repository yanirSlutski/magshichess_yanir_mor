#include "Pawn.h"

Pieces::Pawn::Pawn(bool color, std::string pos) : Piece(color, pos)
{

}

Pieces::Pawn::~Pawn()
{

}

bool Pieces::Pawn::move(std::string move, Piece* (&board)[ROW][COL]) const
{
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
	Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);

	//check which direction to go based on the color 
	int forword = 0;
	if (this->_color == WHITE)
	{
		forword = WHITE_DIRECTION;
	}
	else if (this->_color == BLACK)
	{
		forword = BLACK_DIRECTION;
	}

	//if the dst is one forword and one left or right and there is a piece of the opposite color then its valid
	if ((dstRow == srcRow + forword) && (dstCol == srcCol + 1 || dstCol == srcCol - 1) && board[dstRow][dstCol] != nullptr && board[dstRow][dstCol]->getColor() != this->getColor())
	{
		return true;
	}

	//if dst square is one square forword and empty then its valid
	if((dstRow - srcRow) / forword == 1 && board[dstRow][dstCol] == nullptr && srcCol == dstCol)
	{
		return true;
	}

	//if its 2 squares forword and in the same col and they two squres infront are empty and its the pawn first move
	if ((dstRow - srcRow) / forword == 2 && srcCol == dstCol  && board[dstRow][dstCol] == nullptr && board[dstRow - forword][dstCol] == nullptr && !this->_hasMoved)
	{
		return true;
	}

	return false;
}