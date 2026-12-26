#pragma once
#include "Piece.h"

namespace Pieces
{

	class Pawn : public Piece
	{
	public:
		//methods

		//constructor and destructor
		Pawn(bool color, std::string pos);
		~Pawn();

		//checks if a pawn can preform the given move on a given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;




	};
}