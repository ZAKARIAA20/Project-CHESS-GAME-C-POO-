#pragma once
#include "Piece.h"
class Pawn :
    public Piece
{
    virtual bool isvalidemove(int x, int y,double  x_curp,double y_curp)override;
   
};

