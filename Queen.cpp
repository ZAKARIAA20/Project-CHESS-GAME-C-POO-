#include "Queen.h"
#include <cstdlib>

bool Queen::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int c1 = (int)(x_curp / TAILLE);
    int l1 = (int)(y_curp / TAILLE);
    int c2 = x / TAILLE;
    int l2 = y / TAILLE;
    int dc = abs(c2 - c1);
    int dl = abs(l2 - l1);

    if (c1 == c2 && l1 != l2) {    // 3amoudi (b7al Rook)
        return true;
    }
    if (l1 == l2 && c1 != c2) {    // ofoqi (b7al Rook)
        return true;
    }
    if (dc == dl && dc > 0) {      // diagonale (b7al Bishop)
        return true;
    }
    return false;
}