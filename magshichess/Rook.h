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
		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	private:
		//methods
	};


}//namespace Peices