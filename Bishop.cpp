#include "Bishop.h"
#include <cstdlib>

bool Bishop::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int dc = abs(x / TAILLE - (int)(x_curp / TAILLE));
    int dl = abs(y / TAILLE - (int)(y_curp / TAILLE));

    if (dc == dl && dc > 0) {      // diagonale
        return true;
    }
    return false;
}