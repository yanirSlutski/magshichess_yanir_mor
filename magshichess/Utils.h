#pragma once
#include <string>


#define ROW 8
#define COL 8

#define BLACK true
#define WHITE false

#define TURN_LETTER_TO_NUM 'a'
#define TURN_CHARNUM_TO_NUM '1'
#define UPPER_LOWER_DIFF ('a' - 'A')

class Utils
{

public:
	static void getColAndRow(std::string pos, int& row, int& col);
		
};
