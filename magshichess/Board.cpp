#include "Board.h"



//class constructor
Board::Board(std::string positions)
{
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

	if (whiteKingPos == "" || blackKingPos == "")
	{
		throw noKing();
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
}

int Board::move(std::string move, bool turnColor)
{
	
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	std::string srcPos = move.substr(0, 2);
	std::string dstPos = move.substr(2, 2);
	try
	{
		Utils::getColAndRow(srcPos, srcRow, srcCol);
		Utils::getColAndRow(dstPos, dstRow, dstCol);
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
	if (getPieceAt(srcPos) == nullptr || getPieceAt(srcPos)->getColor() != turnColor)
	{
		return NO_PIECE_AT_SRC;
	}

	// there is a piece of the current player in the dst square
	if (getPieceAt(dstPos) != nullptr && getPieceAt(dstPos)->getColor() == turnColor)
	{
		return SAME_PLAYER_DST;
	}

	//if the move cannot be preformed by the piece in that square
	if (!getPieceAt(srcPos)->move(move, this->_board))
	{
		return INVALID_PIECE_MOVEMENT;
	}

	

	//if the move will cause a check on the current player
	Piece* eatenPiece = getPieceAt(dstPos);
	updateVectors(dstPos);
	movePiece(move);
	//add a check if a valid mate has  -- here before check because a checkmate is also a check
	//TODO
	if (this->isInCheck(turnColor))//if in check undo the move
	{
		movePiece(dstPos + srcPos);
		this->_board[dstRow][dstCol] = eatenPiece;
		if (eatenPiece != nullptr && eatenPiece->getColor() == WHITE)
		{
			this->_whitePieces.push_back(eatenPiece);
		}
		else if (eatenPiece != nullptr && eatenPiece->getColor() == BLACK)
		{
			this->_blackPieces.push_back(eatenPiece);
		}
		eatenPiece = nullptr;
		return CHECK_ON_PLAYER;
	}
	delete eatenPiece;


	//if the player move caused a check to the other player
	if (this->isInCheck(!turnColor))
	{
		return VALID_CHECK;
	}

	return VALID_MOVE;
}

Piece* Board::getPieceAt(std::string pos)
{
	int row, col;
	Utils::getColAndRow(pos, row, col);
	if (row >= ROW || row < 0 || col >= COL || col < 0)
	{
		throw outOfBounds();
	}
	return this->_board[row][col];
}

//checks if the king of a color given is under attack(check)
bool Board::isInCheck(bool color)
{
	std::vector<Piece*> oppVec;
	std::string kingPos = "";
	//init the veriabels according the color
	if (color == WHITE)
	{
		oppVec = this->_blackPieces;
		kingPos = this->whiteKingPos;
	}
	else
	{
		oppVec = this->_whitePieces;
		kingPos = this->blackKingPos;
	}

	//go through every oppnent piece and see if it can attack the king
	for (int i = 0; i < oppVec.size(); i++)
	{
		Piece* currPiece = oppVec[i];
		if (currPiece->move(currPiece->getPos() + kingPos, this->_board))
		{
			return true;
		}
	}
	return false;
}

//removes the Piece with the given position from the Pieces vectors
void Board::updateVectors(std::string pieceEatenPos)
{
	for (int i = 0; i < this->_whitePieces.size(); i++)
	{
		if (this->_whitePieces[i]->getPos() == pieceEatenPos)
		{
			this->_whitePieces.erase(this->_whitePieces.begin() + i);
			break;
		}
	}

	for (int i = 0; i < this->_blackPieces.size(); i++)
	{
		if (this->_blackPieces[i]->getPos() == pieceEatenPos)
		{
			this->_blackPieces.erase(this->_blackPieces.begin() + i);
			break;
		}
	}
}

//moves a piece on the board in changes the Piece position
void Board::movePiece(std::string move)
{
	int srcRow = 0, srcCol = 0, dstRow = 0, dstCol = 0;
	std::string srcPos = move.substr(0, 2);
	std::string dstPos = move.substr(2, 2);
	Utils::getColAndRow(srcPos, srcRow, srcCol);
	Utils::getColAndRow(dstPos, dstRow, dstCol);

	Piece* currentPiece = getPieceAt(srcPos);
	
	//update king positions when moving them
	if (Pieces::King* p = dynamic_cast<Pieces::King*>(currentPiece)) {
		if (currentPiece->getColor() == WHITE)
		{
			this->whiteKingPos = dstPos;
		}
		else if (currentPiece->getColor() == BLACK)
		{
			this->blackKingPos = dstPos;
		}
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
	
	Board newBoard("k#####################################K");
	int row, col;

	Pieces::Pawn* pawn1 = new Pieces::Pawn(WHITE, "f5");
	Utils::getColAndRow(pawn1->getPos(), row, col);
	newBoard._board[row][col] = pawn1;
	newBoard._whitePieces.push_back(pawn1);

	Pieces::Rook* rook = new Pieces::Rook(BLACK, "c5");
	Utils::getColAndRow(rook->getPos(), row, col);
	newBoard._board[row][col] = rook;
	newBoard._blackPieces.push_back(rook);

	Pieces::Bishop* bishop = new Pieces::Bishop(BLACK, "c1");
	Utils::getColAndRow(bishop->getPos(), row, col);
	newBoard._board[row][col] = bishop;
	newBoard._blackPieces.push_back(bishop);

	newBoard.printBoard();
	std::cout << newBoard.isInCheck(WHITE);
	
	
	

	return 0;
}
//TESTING AND DEBUGING---------