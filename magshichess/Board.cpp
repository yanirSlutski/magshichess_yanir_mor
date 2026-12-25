#include "Board.h"



//class constructor
Board::Board(std::string positions)
{
	this->_lastEatenPiece = nullptr;// init
	

	for (int row = 0; row < ROW; row++)//fill board and vectors
	{
		for (int col = 0; col < COL; col++)
		{
			char currentPiece = positions[row * COL + col];
			
			char type;
			bool color = false;
			std::string pos;
			pos += char(row + TURN_LETTER_TO_NUM);
			pos += char(col + TURN_CHARNUM_TO_NUM);

			if ('Z' >= currentPiece && currentPiece >= 'A')//turn lower to upper
			{
				type = currentPiece + UPPER_LOWER_DIFF;
				color = WHITE;
			}
			else if('z' >= currentPiece && currentPiece >= 'a')
			{
				type = currentPiece;
				color = BLACK;
			}
			else//no piece in that position
			{
				type = currentPiece;
			}

			switch (type)
			{
			case 'r':
				this->_board[row][col] = new Pieces::Rook(color, pos);
				break;
			case 'n':
				this->_board[row][col] = new Pieces::Knight(color, pos);
				break;;
			case 'b':
				this->_board[row][col] = new Pieces::Bishop(color, pos);
				break;
			case 'k':
				this->_board[row][col] = new Pieces::King(color, pos);
				break;
			case 'q':
				this->_board[row][col] = new Pieces::Queen(color, pos);
				break;
			//case 'pawn':
			//	this->_board[row][col] = &Pieces::Rook(color, pos); TODO
				break;
			default:
				this->_board[row][col] = nullptr;
				break;
			}

			if (color == WHITE && this->_board[row][col] != nullptr)
			{
				this->_whitePieces.push_back(this->_board[row][col]);
			}
			else if (color == BLACK && this->_board[row][col] != nullptr)
			{
				this->_blackPieces.push_back(this->_board[row][col]);
			}
		}
	}

}

//class destructor
Board::~Board()
{
	for (int i = 0; i < this->_whitePieces.size(); i++)//delete the white Pieces
	{
		delete this->_whitePieces[i];
	}

	for (int i = 0; i < this->_blackPieces.size(); i++)//delete the black Pieces
	{
		delete this->_blackPieces[i];
	}

	for (int i = 0; i < ROW; i++)//free all pieces left on the board if there are some 
	{
		for (int j = 0; j < COL; j++)
		{
			if (this->_board[i][j] != nullptr)
			{
				delete this->_board[i][j];
				this->_board[i][j] = nullptr;
			}
		}
	}

	this->_lastEatenPiece = nullptr;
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

//moves a piece on the board in changes the Piece position
void Board::movePiece(std::string move)
{
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	std::string srcPos = move.substr(0, 2), dstPos = move.substr(2, 2);
	Utils::getColAndRow(srcPos, srcRow, srcCol);
	Utils::getColAndRow(dstPos, dstRow, dstCol);

	Piece* currentPiece = this->_board[srcRow][srcCol];

	if (this->_board[dstRow][dstCol] != nullptr)//save the last Piece if want to revert the move
	{
		this->_lastEatenPiece = this->_board[dstRow][dstCol];
	}

	this->_board[dstRow][dstCol] = currentPiece;
	currentPiece->setPos(dstPos);
	this->_board[srcRow][srcCol] = nullptr;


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

//TESTING AND DEBUGING---------
int main()
{

	Board newBoard(STARTING_POSITIONS);
	int row, col;
	newBoard.printBoard();
	std::cout << newBoard._board[0][0]->getColor() << std::endl;
	std::cout << newBoard._board[0][0]->getPos() << std::endl;
	for (int i = 0; i < newBoard._whitePieces.size(); i++)
	{
		std::cout << newBoard._whitePieces[i]->getPos() << newBoard._whitePieces[i]->getColor() << " |";
	}
	std::cout << std::endl;
	for (int i = 0; i < newBoard._blackPieces.size(); i++)
	{
		std::cout << newBoard._blackPieces[i]->getPos() << newBoard._blackPieces[i]->getColor() << " |";
	}
	std::cout << std::endl;
/*
	Pieces::Rook rook1(false, "c4");
	Utils::getColAndRow(rook1.getPos(), row, col);
	newBoard._board[row][col] = &rook1;

	Pieces::Rook rook2(false, "e3");
	Utils::getColAndRow(rook2.getPos(), row, col);
	newBoard._board[row][col] = &rook2;


	Pieces::Knight knight(false, "a5");
	Utils::getColAndRow(knight.getPos(), row, col);
	newBoard._board[row][col] = &knight;

	newBoard.printBoard();
	
	bool isValid = knight.move(knight.getPos() + rook1.getPos(), newBoard._board);
	std::cout << isValid << std::endl;

	newBoard.movePiece(knight.getPos() + rook1.getPos());
	
	newBoard.printBoard();
	isValid = knight.move(knight.getPos() + rook2.getPos(), newBoard._board);
	std::cout << isValid << std::endl;
	std::cout << knight.getPos() << std::endl;
*/
	return 0;
}
//TESTING AND DEBUGING---------