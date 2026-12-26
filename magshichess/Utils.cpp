#include "Utils.h"
#include "Exeptions.h"
#include <iostream>


//get the row and col from a position. ex: 'b5' - > row = 4, col = 1
void Utils::getColAndRow(std::string pos, int& row, int& col)
{
	row = pos[1] - TURN_CHARNUM_TO_NUM;// a -> 0, b -> 1 ...
	col = pos[0] - TURN_LETTER_TO_NUM;// '1' -> 0, '2' -> 1 ...

	if (row < 0 || ROW < row || col < 0 || COL < col)
	{
		throw outOfBounds();
	}
	
}
