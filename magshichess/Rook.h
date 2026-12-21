#pragma once
#include "Piece.h"


namespace Pieces {

	class Rook : public Piece
	{
	public:

		//methods:

		//constructors and destructors
		Rook(bool color, std::string pos);
		~Rook();
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

		// public for testing change to private when done
		//TODO  can also use for queen and bishop movment
		bool checkMoveInOneDirection(std::string move, int yDirection, int xDirection, Piece* (&board)[ROW][COL]) const;

	private:
		//methods
	};


}//namespace Peices