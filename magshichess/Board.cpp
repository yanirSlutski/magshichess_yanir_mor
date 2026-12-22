#include "Board.h"



//class constructor
Board::Board(std::string board)
{
	//TODO make and fill a board with the diffrent pieces and colors
	//and fill the vectors of each color 
	
	//temperory for testing:
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			this->_board[i][j] = nullptr;
		}
	}
}

//class destructor
Board::~Board()
{
	//TODO delete all the pieces in the board
}

int Board::move(std::string move)
{
	//TODO check a move if is valid, return the matching error code
	return 0;
}

Piece* Board::getPieceAt(std::string pos)
{
	//TODO deal with invalid position or invalid chars - add expetions
	int row, col;
	Utils::getColAndRow(pos, row, col);
	return this->_board[row][col];
}
//color = color of king that we check if is in check
bool Board::isInCheck(bool color)
{
	//TODO go through every piece of a certin color
	//and check if it is threatening the king
	return 1;
}

//prints the board for testing
void Board::printBoard()
{
	for (int i = 0; i < ROW + 2; i++)
	{
		std::cout << std::endl << std::endl;
		for (int j = 0; j < COL + 2; j++)
		{
			std::cout << " ";
			//print corners
			if ((i == 0 && j == 0)			   ||
				(i == ROW + 1 && j == COL + 1) ||
				(i == ROW + 1 && j == 0)       ||
				(i == 0 && j ==  COL + 1)		)
			{
				std::cout << "   ";
				continue;
			}

			if (i == 0 || i == ROW + 1 )//print col markings
			{
				std::cout << " " << (char)(j - 1 + TURN_CHARNUM_TO_NUM) << " ";
				continue;
			}

			if (j == 0 || j == COL + 1)//print row markings
			{
				std::cout << " " << (char)(i - 1 + TURN_LETTER_TO_NUM) << " ";
				continue;
			}

			if (this->_board[i - 1][j - 1] != nullptr)//print board
			{
				std::cout << "[*]";
			}
			else
			{
				std::cout << "[ ]";
			}
		}
	}
	std::cout << std::endl << std::endl;//go down two rows
}

////TESTING AND DEBUGING---------
//int main()
//{
//
//	Board newBoard("hfdss");
//	int row, col;
//
//	Pieces::Rook rook1(false, "c4");
//	Utils::getColAndRow(rook1.getPos(), row, col);
//	newBoard._board[row][col] = &rook1;
//
//	Pieces::Rook rook2(false, "e4");
//	Utils::getColAndRow(rook2.getPos(), row, col);
//	newBoard._board[row][col] = &rook2;
//
//
//	Pieces::Queen queen(false, "c8");
//	Utils::getColAndRow(queen.getPos(), row, col);
//	newBoard._board[row][col] = &queen;
//
//	newBoard.printBoard();
//	
//	bool isValid = queen.move(queen.getPos() + rook1.getPos(), newBoard._board);
//	std::cout << isValid << std::endl;
//
//	return 0;
//}
////TESTING AND DEBUGING---------