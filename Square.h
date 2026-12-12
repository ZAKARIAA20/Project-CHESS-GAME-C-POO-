#pragma once
#include <iostream>
#include "raylib.h"
#include "Piece.h"

using namespace std;

class Square
{
public:
	Rectangle rec;
	Color col;
	char file;
	int rank;
	Piece piece;
	double x;
	double y;


};

