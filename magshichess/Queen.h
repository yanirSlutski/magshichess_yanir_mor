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

		virtual bool move(std::string move, Piece* (&board)[ROW][COL]) const override;

	private:
		//methods
	};


}//namespace Peices