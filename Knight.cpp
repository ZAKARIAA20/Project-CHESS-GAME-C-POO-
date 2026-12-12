#include "Knight.h"
#include <cstdlib>

bool Knight::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int dc = abs(x / TAILLE - (int)(x_curp / TAILLE));
    int dl = abs(y / TAILLE - (int)(y_curp / TAILLE));

    if (dc == 1 && dl == 2) {
        return true;
    }
    if (dc == 2 && dl == 1) {
        return true;
    }
    return false;
}