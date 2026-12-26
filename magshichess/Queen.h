#pragma once
#include "QRB.h"


namespace Pieces {

	class Queen : public QRB
	{
	public:
		//methods:

		//constructors and destructors
		Queen(bool color, std::string pos);
		~Queen();

		//checks if a queen can preform the given move on a given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	};


}//namespace Pieces