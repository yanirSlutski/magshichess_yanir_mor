#pragma once
#include "Piece.h"

namespace Pieces
{

	class King : public Piece
	{

	public:
		//methods

		//constructor
		King(bool color, std::string pos);
		~King();

		//checks if a king can preform the given move on the given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;//returns true if the move is valid false otherwise

	};

}