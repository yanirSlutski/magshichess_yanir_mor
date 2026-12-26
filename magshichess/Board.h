#pragma once
#include "Pieces.h"
#include "Utils.h"
#include "Exeptions.h"
#include <vector>



enum codes
{
	VALID_MOVE = 0,
	VALID_CHECK,
	NO_PIECE_AT_SRC, //no piece at the square moving from
	SAME_PLAYER_DST, //moving to a square with a piece of the player's own color
	CHECK_ON_PLAYER, //moving the piece will make a check occur on the mover's king
	OUT_OF_BOUNDS, //positions dont exist
	INVALID_PIECE_MOVEMENT, //piece makes an impossible move
	SRC_EQUAL_DST, //trying to move to the square moving from
	VALID_MATE //valid move, checkmate occurred
};



class Board
{
public:
	//methods

	//constructor and destructor
	Board(std::string positions);
	~Board();


	int move(std::string move, bool turn);//check if the move is valid and return the corosponding code
	Piece* getPieceAt(std::string pos);// format: "e4" 

	//testing and debuging
	void printBoard();


//private:
	//fields
	std::vector<Piece*> _whitePieces;
	std::vector<Piece*> _blackPieces;
	std::string whiteKingPos;
	std::string blackKingPos;
	Piece* _board[ROW][COL];

	//methods for helping with updating / manging the fields/methods
	bool isInCheck(bool color); // checks if the chosen color's king is threatend
	void movePiece(std::string move);// moves a piece according to the move given on the board and eats the piece at the dst square
	void updateVectors(std::string pieceEatenPos);


};