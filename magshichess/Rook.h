#pragma once
#include "QRB.h"



namespace Pieces {

	class Rook : public QRB
	{
	public:
		//methods:
		
		//constructors and destructors
		Rook(bool color, std::string pos);
		~Rook();

		//checks if a rook can preform the given move on a given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	};


}//namespace Pieces