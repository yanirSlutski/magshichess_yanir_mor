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

		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	private:
		//methods
	};


}//namespace Peices