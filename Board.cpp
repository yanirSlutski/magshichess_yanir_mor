#include "Board.h"

//class constructor
Board::Board(std::string board)
{
	//TODO make and fill a board with the diffrent pieces and colors
	//and fill the vectors of each color 
}

//class destructor
Board::~Board()
{
	//TODO delete all the pieces in the board
}

int Board::move(std::string move)
{
	//TODO check a move if is valid, return the matching error code
}

Piece* Board::getPieceAt(std::string pos)
{
	//TODO deal with invalid position or invalid chars - add expetions
	int col = pos[0] - TURN_CHARNUM_TO_NUM;
	int row = pos[1] - TURN_LETTER_TO_NUM;
	return this->_board[row][col];
}
//color = color of king that we check if is in check
bool Board::isInCheck(bool color)
	//TODO go through every piece of a certin color
	//and check if it is threatening the king
	//
}


int main()
{
	
}