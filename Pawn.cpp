#include "Pawn.h"
#include <cstdlib>

bool Pawn::isvalidemove(int x, int y, double x_curp, double y_curp) {
    int c1 = (int)(x_curp / TAILLE);
    int l1 = (int)(y_curp / TAILLE);
    int c2 = x / TAILLE;
    int l2 = y / TAILLE;

    int dir;      // ittijah
    int depart;   // ligne dyal l'bdaya
    if (color == 1) {      // white kayt7rk l fo9
        dir = -1;
        depart = 6;
    }
    else {                 // black kayt7rk l t7t
        dir = 1;
        depart = 1;
    }

    int dc = abs(c2 - c1);   // ch7al t7rk f colonne
    int dl = l2 - l1;        // ch7al t7rk f ligne (m3a l ittijah)

    if (capture == false) {
        // khtwa wa7da
        if (dc == 0 && dl == dir) {//ila kan dc==0 ya3ni pawn mymchi la limn la lisr 7it C2 o c1 db c1 ki tbdlo fach k nmchi mn colonne l colonne 
            //o fhad l7ala ma khasch nmchi mn clonne l colonne 
            //o l1  l2 ki tbdlo fach k nmchi ligne ligne o f had l7ala homa li ki tbdlo 
            //dc=0 ya3ni mkhaso ymchi f ta colonne akhor mn ghir l colonne li fih howa
            //o dl=dir ki 3ni ana lfar9 ma bin l dest l2 o curposition l1 khas ykon ki mchi b 1 
            //mital white pawn move l1=6 and l2=5 if we want to move it to the first square dl=5-6=-1 donc white ki tl3 b -1 -2 ...
            //o black ra ki hbt lt7t donc ki mchi b 1 2 3 ...
            return true;
        }
        // khtwatin mn l bdaya
        if (dc == 0 && l1 == depart && dl == 2 * dir) {
            //hna ila kan l1 = 1 ou 6 ya3ni ra barin n7rko pawn awal mara 
            //o pawn 3ndo l7a9 yt7rk 2 dyal lmarat dl=2*dir ghi f lmara lwla
            return true;
        }
    }
    else {//if capture ==true k tbdl f lmain                  
        // akl f diagonale
        if (dc == 1 && dl == dir) {
            
            //f l7ala dyal lmakla 7na k ntl3o b square w7d lfo9 ya3ni dl=dir o n9do nklo 3la jnb dc=1 
            return true;
        }
    }
    return false;
}