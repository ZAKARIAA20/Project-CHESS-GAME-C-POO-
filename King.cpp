#include "King.h"
#include <cstdlib>

bool King::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int c1 = (int)(x_curp / TAILLE);
    int l1 = (int)(y_curp / TAILLE);
    int c2 = x / TAILLE;
    int l2 = y / TAILLE;


    int dc = abs(c2 - c1);//
    int dl = abs(l2 - l1);

    if (dc == 0 && dl == 0) {
        return false;      // nfs case
    }
    if (dc <= 1 && dl <= 1) {//
        return true;
    }
    return false;
}