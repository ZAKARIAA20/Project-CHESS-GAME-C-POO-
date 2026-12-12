#include "Regles.h"

Square& Regles::caseDe(Board& board, int c, int l)
{
    return board.board['a' + c][8 - l][0];
}

bool Regles::cheminLibre(Board& board, int c1, int l1, int c2, int l2)
{
	int pasC = 0;
	int pasL = 0;
	if (c2 > c1) {
		pasC = 1;
	}
	if (c2 < c1) {
		pasC = -1;
	}
	if (l2 > l1) {
		pasL = 1;
	}
	if (l2 < l1) {
		pasL = -1;
	}

	int c = c1 + pasC;
	int l = l1 + pasL;
	while (c != c2 || l != l2) {
		if (caseDe(board, c, l).piece.color != 0) {
			return false;      // kayn chi 7aja f tri9
		}
		c = c + pasC;
		l = l + pasL;
	}
	return true;
}

bool Regles::peutAtteindre(Board& board, int c1, int l1, int c2, int l2)
{
	Square& orig = caseDe(board, c1, l1);
	Square& dest = caseDe(board, c2, l2);

	if (c1 == c2 && l1 == l2) {
		return false;
	}
	if (orig.piece.color == 0) {
		return false;          // case khawya
	}
	if (dest.piece.color == orig.piece.color) {
		return false;          // piece dyalna f dest
	}

	// chno hiya had l piece?
	string name = orig.piece.type;
	Piece* obj = nullptr;
	if (name == "Pawn") {
		obj = &pawn;
	}
	else if (name == "King") {
		obj = &king;
	}
	else if (name == "Knight") {
		obj = &knight;
	}
	else if (name == "Bishop") {
		obj = &bishop;
	}
	else if (name == "Rook") {
		obj = &rook;
	}
	else if (name == "Queen") {
		obj = &queen;
	}
	if (obj == nullptr) {
		return false;
	}

	obj->color = orig.piece.color;
	obj->capture = false;
	if (dest.piece.color != 0) {
		obj->capture = true;   // f dest kayn khssm
	}

	if (obj->isvalidemove(c2 * TAILLE, l2 * TAILLE, c1 * TAILLE, l1 * TAILLE) == false) {
		return false;
	}

	// blocking: Rook, Bishop, Queen kaymchiw 3la pieces
	if (name == "Rook" || name == "Bishop" || name == "Queen") {
		if (cheminLibre(board, c1, l1, c2, l2) == false) {
			return false;
		}
	}
	// Pawn: khtwatin mn l bdaya, khass l case li bin tnin tkon khawya
	if (name == "Pawn" && abs(l2 - l1) == 2) {
		if (cheminLibre(board, c1, l1, c2, l2) == false) {
			return false;
		}
	}
	return true;
}

bool Regles::coupPossible(Board& board, int c1, int l1, int c2, int l2)
{
	if (peutAtteindre(board, c1, l1, c2, l2) == false) {
		return false;
	}
	if (caseDe(board, c2, l2).piece.type == "King") {
		return false;          // king ma-kayt'akelch
	}
	return true;
}

bool Regles::coupLegal(Board& board, int c1, int l1, int c2, int l2)
{
	if (coupPossible(board, c1, l1, c2, l2) == false) {
		return false;
	}

	Square& orig = caseDe(board, c1, l1);
	Square& dest = caseDe(board, c2, l2);
	int couleur = orig.piece.color;

	// njarb l move mou2a99at w nrj3o kolchi
	Piece sauvOrig = orig.piece;
	Piece sauvDest = dest.piece;
	dest.piece = orig.piece;
	orig.piece = Piece();
	bool echec = roiEnEchec(board, couleur);
	orig.piece = sauvOrig;
	dest.piece = sauvDest;

	if (echec) {
		return false;
	}
	return true;
}

bool Regles::peutRoquer(Board& board, int c1, int l1, int c2, int l2)
{
	Square& orig = caseDe(board, c1, l1);

	// 1) khass ykon king li ma-t7rkch w l move ykon 2 cases f nfs ligne
	if (orig.piece.type != "King" || orig.piece.hasMoved == true) {
		return false;
	}
	if (l1 != l2 || abs(c2 - c1) != 2) {
		return false;
	}
	int couleur = orig.piece.color;

	// 2) fin kayn rook? (a wla h) w khass tkon dyalna w ma-t7rkch
	int pas = 1;
	int cTour = 7;
	if (c2 < c1) {
		pas = -1;
		cTour = 0;
	}
	Square& tour = caseDe(board, cTour, l1);
	if (tour.piece.type != "Rook" || tour.piece.color != couleur || tour.piece.hasMoved == true) {
		return false;
	}

	// 3) l cases li bin king w rook khawyin
	if (cheminLibre(board, c1, l1, cTour, l1) == false) {
		return false;
	}

	// 4) king machi f echec daba
	if (roiEnEchec(board, couleur)) {
		return false;
	}

	// 5) king ma-ymchich 3la case m'hddada (l case li f nos)
	if (coupLegal(board, c1, l1, c1 + pas, l1) == false) {
		return false;
	}

	// 6) w ma-ydkhelch f echec f l case l'akhira (njarb mou2a99at)
	Square& dest = caseDe(board, c2, l1);
	Piece sauvOrig = orig.piece;
	Piece sauvDest = dest.piece;
	dest.piece = orig.piece;
	orig.piece = Piece();
	bool echec = roiEnEchec(board, couleur);
	orig.piece = sauvOrig;
	dest.piece = sauvDest;
	if (echec) {
		return false;
	}
	return true;
}

bool Regles::roiEnEchec(Board& board, int couleur)
{
	// 1) fin kayn king dyalna?
	bool trouve = false;
	int cRoi = 0;
	int lRoi = 0;
	for (int l = 0; l < 8; l++) {
		for (int c = 0; c < 8; c++) {
			Square& s = caseDe(board, c, l);
			if (s.piece.color == couleur && s.piece.type == "King") {
				cRoi = c;
				lRoi = l;
				trouve = true;
			}
		}
	}
	if (trouve == false) {
		return false;
	}

	// 2) wach chi piece dyal khssm t9dr takol l king?
	for (int l = 0; l < 8; l++) {
		for (int c = 0; c < 8; c++) {
			Square& s = caseDe(board, c, l);
			if (s.piece.color != 0 && s.piece.color != couleur) {
				if (peutAtteindre(board, c, l, cRoi, lRoi)) {
					return true;
				}
			}
		}
	}
	return false;
}

bool Regles::aUnCoupLegal(Board& board, int couleur)
{
	for (int l1 = 0; l1 < 8; l1++) {
		for (int c1 = 0; c1 < 8; c1++) {
			if (caseDe(board, c1, l1).piece.color == couleur) {
				for (int l2 = 0; l2 < 8; l2++) {
					for (int c2 = 0; c2 < 8; c2++) {
						if (coupLegal(board, c1, l1, c2, l2)) {
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}
