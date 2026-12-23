#pragma once
#include "Piece.h"

namespace Pieces
{

	class Knight : public Piece
	{

	public:
		Knight(bool color, std::string pos);
		~Knight();

		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;//returns true if the move is valid false otherwise

	};

}