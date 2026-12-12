#include "Board.h"
#include "Square.h"
#include <map>
#define WHITE_turn 1
#define BLACK_turn 2


using namespace std;

Board::Board()//chdina kol squar drna fih lkhasais dalo o khznah f map o kol square o lkhasais dyalo f vector b	ach lbrina nzido chi haja tjina sahla 
{
	

	int ligneIndex = 0;
	for (int rank = 8;rank >= 1;rank--,ligneIndex++) {
		int colIndex = 0;
		for (char file = 'a';file <= 'h';file++,colIndex++) {
			bool ISlightsquare = (((file - 'a' + rank)) % 2 == 1);
			Color sqColor = ISlightsquare ? GRAY: RAYWHITE;//?is true take //: is false take
			Square sq;
			sq.x = colIndex * (GetScreenHeight()/8);
			sq.y = ligneIndex * (GetScreenWidth()/8);
			sq.file = file;
			sq.rank = rank;
			sq.col = sqColor;

			board[file][rank].push_back(sq);

		}
		
	}
	
	Texture2D r = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wR.png");
	Texture2D n = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wN.png");
	Texture2D p = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wP.png");
	Texture2D q = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wQ.png");
	Texture2D k = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wK.png");
	Texture2D b = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wB.png");
	
	
	Texture2D R = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bR.png");
	Texture2D N = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bN.png");
	Texture2D P = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bP.png");
	Texture2D Q = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bQ.png");
	Texture2D K = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bK.png");
	Texture2D B = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bB.png");
	
	

	map<char, Texture2D> pieces;
	pieces['K'] = K;
	pieces['R'] = R;
	pieces['N'] = N;
	pieces['B'] = B;
	pieces['Q'] = Q;
	pieces['P'] = P;

	pieces['k'] = k;
	pieces['r'] = r;
	pieces['n'] = n;
	pieces['b'] = b;
	pieces['q'] = q;
	pieces['p'] = p;
	//rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR
	int rank = 1;
	char file = 'a';
	for (int i = 0;i <= dBpeaces.length();i++) {
		if (dBpeaces[i] >= 'a' && dBpeaces[i] <= 'z'  ) {
			board[file][rank][0].piece.image = pieces[dBpeaces[i]];
			board[file][rank][0].piece.color = WHITE_turn;
			       if (dBpeaces[i]=='r') {
				board[file][rank][0].piece.type = "Rook";
			}
			else if (dBpeaces[i] == 'n') {
				board[file][rank][0].piece.type ="Knight";
			}
			else if (dBpeaces[i] == 'b') {
				board[file][rank][0].piece.type = "Bishop";
			}
			else if (dBpeaces[i] == 'q') {
				board[file][rank][0].piece.type = "Queen";
			}
			else if (dBpeaces[i] == 'k') {
				board[file][rank][0].piece.type = "King";
			}
			else if (dBpeaces[i] == 'p') {
			    board[file][rank][0].piece.type = "Pawn";
		     }
		}
		if (dBpeaces[i] >= 'A' && dBpeaces[i] <= 'Z') {
			board[file][rank][0].piece.image = pieces[dBpeaces[i]];
			board[file][rank][0].piece.color = BLACK_turn;
			if (dBpeaces[i] == 'R') {
				board[file][rank][0].piece.type = "Rook";
			}
			else if (dBpeaces[i] == 'N') {
				board[file][rank][0].piece.type = "Knight";
			}
			else if (dBpeaces[i] == 'B') {
				board[file][rank][0].piece.type = "Bishop";
			}
			else if (dBpeaces[i] == 'Q') {
				board[file][rank][0].piece.type = "Queen";
			}
			else if (dBpeaces[i] == 'K') {
				board[file][rank][0].piece.type = "King";
			}
			else if (dBpeaces[i] == 'P') {
				board[file][rank][0].piece.type = "Pawn";
			}
		}
		file++;
		if (dBpeaces[i] == '/') {
			rank++;
			file = 'a';
		}
	}
	
	/*	//WHITE
	Texture2D k=LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wK.png");
	board['e'][1][0].piece.image = k;
	Texture2D r = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wR.png");
	board['a'][1][0].piece.image = r;
	board['h'][1][0].piece.image = r;
	Texture2D n = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wN.png");
	board['b'][1][0].piece.image = n;
	board['g'][1][0].piece.image = n;
	Texture2D b = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wP.png");
	for (char file = 'a';file <= 'h';file++) {
		board[file][2][0].piece.image = b;
	}
	Texture2D q = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wQ.png");
	board['d'][1][0].piece.image = q;
	Texture2D p = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/whitepngchess/wB.png");
	board['c'][1][0].piece.image = p;
	board['f'][1][0].piece.image = p;
	//BLACK
	Texture2D K = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bK.png");
	board['e'][8][0].piece.image = K;
	Texture2D R = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bR.png");
	board['a'][8][0].piece.image = R;
	board['h'][8][0].piece.image = R;
	Texture2D N = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bN.png");
	board['b'][8][0].piece.image = N;
	board['g'][8][0].piece.image = N;
	Texture2D B = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bP.png");
	for (char file = 'a';file <= 'h';file++) {
		board[file][7][0].piece.image = B;
	}
	Texture2D Q = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bQ.png");
	board['d'][8][0].piece.image = Q;
	Texture2D P = LoadTexture("C:/Users/zeko_/OneDrive/Bureau/Blackpngchess/bB.png");
	board['c'][8][0].piece.image = P;
	board['f'][8][0].piece.image = P;*/

	/*for (int rank = 8;rank >= 1;rank--) {
		for (char file = 'a';file <= 'h';file++) {

			cout <<file <<rank<< endl;
			if ((int)board[file][rank][0].col.g) {
				cout << "GRAY" << endl;
			}
			else {
				cout << "WHITE" << endl;
			}
			*/

		}


