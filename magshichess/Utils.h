#pragma once
#include <string>


#define ROW 8
#define COL 8

#define BLACK true
#define WHITE false

#define WHITE_DIRECTION -1
#define BLACK_DIRECTION 1

#define TURN_LETTER_TO_NUM 'a'
#define TURN_CHARNUM_TO_NUM '1'
#define UPPER_LOWER_DIFF ('a' - 'A')

#define STARTING_POSITIONS "pppppppprnbkqbnr################################RNBKQBNRPPPPPPPP"

class Utils
{

public:
	//gets a position and translates it into a row and col integer values
	static void getColAndRow(std::string pos, int& row, int& col);
		
};
