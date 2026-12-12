#pragma once
#include "Piece.h"
class Bishop :
    public Piece
{
    virtual bool isvalidemove(int x, int y, double  x_curp, double y_curp)override;
};

