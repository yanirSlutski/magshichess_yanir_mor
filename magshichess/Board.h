#pragma once
#include "Pieces.h"
#include "Utils.h"
#include "Exeptions.h"
#include <vector>

#define STARTING_POSITIONS "RNBKQBNRPPPPPPPP################################pppppppprnbkqbnr"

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
private:
	//fields
	Piece* _lastEatenPiece;


	//methods for helping with updating / manging the fields/methods
	bool isInCheck(bool color); // checks if the chosen color's king is threatend
	void updateVector(std::string dst);


public:
	std::vector<Piece*> _whitePieces;//return to private TODO
	std::vector<Piece*> _blackPieces;//return to private TODO
	void movePiece(std::string move);//return to private later
	Board(std::string positions);
	~Board();
	int move(std::string move, bool turn);//check if the move is valid and retuurn the corosponding code
	Piece* getPieceAt(std::string pos);// format: "e4" 
	
	void printBoard();//for testing

	Piece* _board[ROW][COL]; //TODO  move to private (in public for testing)
	

};