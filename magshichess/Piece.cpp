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



