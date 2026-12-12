#include "Rook.h"

bool Rook::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int c1 = (int)(x_curp / TAILLE);
    int l1 = (int)(y_curp / TAILLE);
    int c2 = x / TAILLE;
    int l2 = y / TAILLE;

    if (c1 == c2 && l1 != l2) { //ila kan lcolonne dyal c2 (destination ) nfso l colonne dyal c1 ok mzn walakin ligne mytbdlch    // 3amoudi
        return true;//ya3ni  fach nkon tal3 lfo9 f colonne dyali m3ndich l7a9 nkhroj 3lA colonne 
        // ya3ni mn tkon radi 3amodiyan m3ndkch l7a9 doz l colonne lakhor 
        //o l1 !=l2 k t3ni rak tbdl les lignes fach k tkon tal3 ya3ni khas ligne ykon mbdl 3la colonne 
    }
    if (l1 == l2 && c1 != c2) { //hna l3ks l colonne ki tbdlo o les ligne k tb9a fixe   // ofoqi
        return true;
    }
    return false;
}