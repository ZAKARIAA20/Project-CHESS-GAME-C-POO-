#pragma once
#include "Piece.h"
class King :
    public Piece
{
public :
    virtual bool isvalidemove(int x, int y, double x_curp, double y_curp)override;
 
};

