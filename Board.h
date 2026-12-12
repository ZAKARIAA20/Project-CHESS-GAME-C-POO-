#pragma once
#include <iostream>
#include "raylib.h"
#include "Piece.h"
#include "Square.h"
#include <map>     
#include <vector>
#define WHITE_turn 1
#define BLACK_turn 2
using namespace std;
class Board
{
public:
	std::map<char,std::map<int,vector<Square>>> board;
	
	string dBpeaces/*fen*/ = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR";//miniscule=>white peaces //majuscule BLACK PEACES
	// /  n9sdo biha star li T7to 
	//7otof mn 8 ch7al mn moraba3 khawi 
	//saf 8 rnbqkbnr r L9AL3A n L7ISAN b LFIL q LWAZIR k KING(lmalik)...
	int turn = WHITE_turn;
	int ok = 0;
	Board();
};

