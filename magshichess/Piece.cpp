#include "Piece.h"


//class constructor
Piece::Piece(bool color, std::string pos)
{
	this->_color = color;
	this->_pos = pos;
	this->_hasMoved = false;
}

//class destructor
Piece::~Piece()
{

}

//getters
bool Piece::getColor() const
{
	return this->_color;
}
std::string Piece::getPos() const
{
	return this->_pos;
}
bool Piece::getHasMoved() const
{
	return this->_hasMoved;
}

//setters
void Piece::setPos(std::string pos)
{
	this->_pos = pos;
}

void Piece::setHasMoved(bool hasMoved)
{
	this->_hasMoved = hasMoved;
}

//throw wrongPosition expetion when the piece pos isn't the same the board pos for that piece
void Piece::isSamePosAsBoard(std::string pos) const const
{
	int myRow, myCol, posRow, posCol;
	Utils::getColAndRow(pos, posRow, posCol);
	Utils::getColAndRow(this->_pos, myRow, myCol);

	if (myRow != posRow || myCol != posCol)
	{
		throw wrongPosition();
	}

}


