#pragma once
#include "QRB.h"



namespace Pieces {

	class Bishop : public QRB
	{
	public:
		//methods:
		
		//constructors and destructors
		Bishop(bool color, std::string pos);
		~Bishop();

		//checks if a bishop can prefrom the given move and the given board
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	};


}//namespace Pieces