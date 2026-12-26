#pragma once
#include "Piece.h"

namespace Pieces
{

	class Knight : public Piece
	{

	public:
		//methods

		//constructor and destructor
		Knight(bool color, std::string pos);
		~Knight();

		//checks if a knight can preform the given move on a given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;//returns true if the move is valid false otherwise

	};

}//namespace Pieces