#pragma once
#include <iostream>
#include "raylib.h"
#define TAILLE 87
using namespace std;

class Piece
{
public:
	Texture2D image;
	int color=0;//case khawya
	bool capture = false;
	virtual bool isvalidemove(int x, int y, double x_curp, double y_curp);
	string type;
	bool hasMoved = false;
};

