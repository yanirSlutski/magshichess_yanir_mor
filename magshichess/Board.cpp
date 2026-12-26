#include "Board.h"



//class constructor
Board::Board(std::string positions)
{
	this->_lastEatenPiece = nullptr;// init
	this->whiteKingPos = "";
	this->blackKingPos = "";
	

	for (int row = 0; row < ROW; row++)//fill board and vectors
	{
		for (int col = 0; col < COL; col++)
		{
			int currIdx = row * COL + col;
			char currentPiece;
			if (positions.length() <= currIdx)
			{
				currentPiece = '#';
			}
			else
			{
				currentPiece = positions[currIdx];
			}
			
			
			char type = ' ';
			bool color = false;
			std::string pos;
			pos += char(col + TURN_LETTER_TO_NUM);
			pos += char(row + TURN_CHARNUM_TO_NUM);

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
				if (color == WHITE)
				{
					if (this->whiteKingPos != "") { throw twoKingsOfSameColor(); }
					this->whiteKingPos = pos;
				}
				else if (color == BLACK)
				{
					if (this->blackKingPos != "") { throw twoKingsOfSameColor(); }
					this->blackKingPos = pos;
				}
				break;
			case 'q':
				this->_board[row][col] = new Pieces::Queen(color, pos);
				break;
			case 'p':
				this->_board[row][col] = new Pieces::Pawn(color, pos);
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
	for (int i = 0; i < ROW; i++)//free all pieces left on the board if there are some 
	{
		for (int j = 0; j < COL; j++)
		{
			if (this->_board[i][j] != nullptr)
			{
				delete this->_board[i][j];
			}
		}
	}

	this->_whitePieces.clear();
	this->_blackPieces.clear();

	if (this->_lastEatenPiece != nullptr)
	{
		delete this->_lastEatenPiece;
	}
}

int Board::move(std::string move, bool turnColor)
{
	
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	try
	{
		Utils::getColAndRow(move.substr(0, 2), srcRow, srcCol);
		Utils::getColAndRow(move.substr(2, 2), dstRow, dstCol);
	}
	// if out of bounds
	catch (const outOfBounds& e)
	{
		return OUT_OF_BOUNDS;
	}

	// if src square is equal dst square
	if (srcRow == dstRow && srcCol == dstCol)
	{
		return SRC_EQUAL_DST; 
	}

	//check if there is a piece of the current player in src square
	if (this->_board[srcRow][srcCol] == nullptr || this->_board[srcRow][srcCol]->getColor() != turnColor)
	{
		return NO_PIECE_AT_SRC;
	}

	// there is a piece of the current player in the dst square
	if (this->_board[dstRow][dstCol] != nullptr && this->_board[dstRow][dstCol]->getColor() == turnColor)
	{
		return SAME_PLAYER_DST;
	}

	//if the move cannot be preformed by the piece in that square
	if (!this->_board[srcRow][srcCol]->move(move, this->_board))
	{
		return INVALID_PIECE_MOVEMENT;
	}

	// add a check if the move will cause a check on the current player




	//add a check if a valid mate has occured

	this->movePiece(move);
	return VALID_MOVE;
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
			if ((i == 0 && j == 0) ||
				(i == ROW + 1 && j == COL + 1) ||
				(i == ROW + 1 && j == 0) ||
				(i == 0 && j == COL + 1))
			{
				std::cout << "   ";
				continue;
			}

			if (j == 0 || j == COL + 1)//print row markings
			{
				std::cout << " " << (char)(i - 1 + TURN_CHARNUM_TO_NUM) << " ";
				continue;
			}

			if (i == 0 || i == ROW + 1)//print col markings
			{
				std::cout << " " << (char)(j - 1 + TURN_LETTER_TO_NUM) << " ";
				continue;
			}

			if (this->_board[i - 1][j - 1] != nullptr)//print board
			{
				if (this->_board[i - 1][j - 1]->getColor() == WHITE)
				{
					std::cout << "[W]";
				}
				else
				{
					std::cout << "[B]";
				}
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
	
	//Board newBoard("");
	//int row, col;

	//Pieces::Pawn* test = new Pieces::Pawn(BLACK, "c3");
	//Utils::getColAndRow(test->getPos(), row, col);
	//newBoard._board[row][col] = test;

	///*Pieces::Rook* rook = new Pieces::Rook(WHITE, "b4");
	//Utils::getColAndRow(rook->getPos(), row, col);
	//newBoard._board[row][col] = rook;*/

	//newBoard.printBoard();
	//std::cout << test->move(test->getPos() + "c5", newBoard._board);
	//
	
	

	return 0;
}
//TESTING AND DEBUGING---------