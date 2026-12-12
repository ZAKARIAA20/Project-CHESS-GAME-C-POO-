#pragma once
#include "Board.h"
#include "Piece.h"
#include "Pawn.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "Rook.h"
class Regles
{
public:
	// objets dyal kol piece (bach nst3mlo isvalidemove dyalhom)
	Pawn pawn;
	King king;
	Knight knight;
	Bishop bishop;
	Rook rook;
	Queen queen;

	// l case f colonne c (0..7) w ligne l (0..7, 0 = fo9)
	Square& caseDe(Board& board, int c, int l);

	// wach kol l cases li f tri9 bin tnin khawyin
	bool cheminLibre(Board& board, int c1, int l1, int c2, int l2);

	// wach l piece li f (c1,l1) t9dr twsl l (c2,l2) b 9wanin dyalha + blocking
	bool peutAtteindre(Board& board, int c1, int l1, int c2, int l2);

	// move m9bol: peutAtteindre + king ma-kayt'akelch
	bool coupPossible(Board& board, int c1, int l1, int c2, int l2);

	// move legal: coupPossible + king dyali ma-ybqach f echec
	bool coupLegal(Board& board, int c1, int l1, int c2, int l2);

	// roque: wach king li f (c1,l1) t9dr ymchi l (c2,l1) (2 cases) w rook t9fz
	bool peutRoquer(Board& board, int c1, int l1, int c2, int l2);

	// wach king dyal had l lon f echec
	bool roiEnEchec(Board& board, int couleur);

	// wach had l lon 3ndo 3la l a9al move legal wa7d
	bool aUnCoupLegal(Board& board, int couleur);
};

