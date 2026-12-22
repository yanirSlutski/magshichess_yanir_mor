#pragma once
#include "Piece.h"

namespace Pieces
{

	class King : public Piece
	{

	public:
		King(bool color, std::string pos);
		~King();

		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;//returns true if the move is valid false otherwise

	};

}