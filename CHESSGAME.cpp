// CHESSGAME.cpp
#include <iostream>
#include "raylib.h"
#include "Board.h"
#include "Piece.h"
#include "Square.h"
#include "Pawn.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "Rook.h"
#include "Regles.h"
#define width 87
#define height 87
#define screenWidth 696
#define screenHeight 696







int main()
{
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    SetTargetFPS(60);

    Board board;
    char file = 'a';          // m'initialisé
    int rank = 1;             // m'initialisé
    Texture2D empty = LoadTexture("");
    Texture2D pick = empty;
    Piece pick_piece;
    double x_curp = 0;        // blasa l9dima dyal l piece (x)
    double y_curp = 0;        // blasa l9dima dyal l piece (y)
    Piece* clickp = nullptr;
    string name;
    Piece* p = new Pawn();
    Piece* k = new King();
    Piece* kn = new Knight();
    Piece* b = new Bishop();
    Piece* r = new Rook();
    Piece* q = new Queen();
    Regles regles;
    int etat = 0; //0 mzl la3bin 
                  //1:white rb7
                  //2:black rb7
                  //3::ta3adol

    InitAudioDevice();
    Sound souandpick = LoadSound("C:/Users/zeko_/OneDrive/Bureau/ILSI/POO/CodeTPS/learning C++/chesstutorial/sounds/pick.wav");
    Sound sounddrop = LoadSound("C:/Users/zeko_/OneDrive/Bureau/ILSI/POO/CodeTPS/learning C++/chesstutorial/sounds/drop1.wav");
    Sound soundeat = LoadSound("C:/Users/zeko_/OneDrive/Bureau/ILSI/POO/CodeTPS/learning C++/chesstutorial/sounds/fall.wav");
    Sound soundwin = LoadSound("C:/Users/zeko_/OneDrive/Bureau/ILSI/POO/CodeTPS/learning C++/chesstutorial/sounds/win.wav");
    SetSoundVolume(souandpick,1.0);
    SetSoundVolume(sounddrop, 1.0);
    SetSoundVolume(soundeat, 1.0);
    SetSoundVolume(soundwin, 1.0);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        int x = GetMousePosition().x;
        int y = GetMousePosition().y;


        //  wach king f echec (kol frame)
        bool echecBlanc = regles.roiEnEchec(board, 1);
        bool echecNoir = regles.roiEnEchec(board, 2);
     
        for (int ra = 1; ra <= 8; ra++) {
            for (char fi = 'a'; fi <= 'h'; fi++) {
                Square casee = board.board[fi][ra][0];
                if (x >= casee.x && x <= (casee.x + GetScreenHeight() / 8) && y >= casee.y && y <= (casee.y + GetScreenHeight() / 8)) {
                    file = casee.file;
                    rank = casee.rank;
                }
                DrawRectangle(casee.x, casee.y, width, height, casee.col);
                //  l case dyal king f echec kat'wlli 7amra
                if (casee.piece.type == "King") {
                    if (casee.piece.color == 1 && echecBlanc) {
                        DrawRectangle(casee.x, casee.y, width, height, RED);
                    }
                    if (casee.piece.color == 2 && echecNoir) {
                        DrawRectangle(casee.x, casee.y, width, height, RED);
                    }
                }
                DrawTexture(casee.piece.image, casee.x, casee.y, WHITE);
            }
        }

        // khtar piece ----
        if (IsMouseButtonPressed(0) && etat==0) {
            PlaySound(souandpick);
            

           
            if (board.board[file][rank][0].piece.color == board.turn) {
                pick = board.board[file][rank][0].piece.image;
                pick_piece = board.board[file][rank][0].piece;
                name = board.board[file][rank][0].piece.type;

                if (name == "Pawn")        clickp = p;
                else if (name == "King")   clickp = k;
                else if (name == "Knight") clickp = kn;
                else if (name == "Bishop") clickp = b;
                else if (name == "Rook")   clickp = r;
                else if (name == "Queen")  clickp = q;

                board.board[file][rank][0].piece.image = empty;
                x_curp = board.board[file][rank][0].x;
                y_curp = board.board[file][rank][0].y;
                cout << "X_CURP :" << x_curp << endl;
                cout << "Y_CURP :" << y_curp << endl;
                board.ok = 1;
            }
            else {
                board.ok = 0;
            }
        }

        // ---- l piece m3a l'souris ----
        if (IsMouseButtonDown(0)) {
            if (board.ok == 1) {
                
                DrawTexture(pick, x - 45, y - 50, WHITE);
            }
        }
        

        // ---- tl9 l'souris: 7awel l piece ----
        bool inBoard = true;
        if (x < 0 || x >= screenWidth || y < 0 || y >= screenHeight) {
            inBoard = false;                              // l'souris brra l fenêtre
        }


       





        if (IsMouseButtonReleased(0) && board.ok == 1) {
            PlaySound(sounddrop);
            

            Square& orig = board.board['a' + (int)(x_curp / 87)][8 - (int)(y_curp / 87)][0];
            //'a'+2 2 jat mn x_curp/87 mtln wrkna 3la pawn 2 li lx_curp =174 n9smoh 3la 87 a y3tina 2 ya3ni 'a'+2='c' f ascii k t3ni a-b-c ya3ni c 
            //ama bnisba 8-y_curp/87 nafs l7aja ligne mtln tani li fih pawn white ra 3ndo 522 ila 9smnah 3la 87 A y3tina ligne 6 8-6 aT3TINA 2
            //ya3ni pawn li wrkna 3lih howa c2 ya3ni org =board.board['c'][2][0]
            if (inBoard == false) {
                orig.piece = pick_piece;                  // l'souris brra: rj3 l piece
            }
            else {
                Square& dest = board.board[file][rank][0];    // case li taht l'souris 7it file o rank ki tbdl lihom x o y dylhom mn kikon lmouse ki dor mn square l square
                

                if (&orig == &dest) {
                    orig.piece = pick_piece;              // nfs case, walo
                }
                else {
                    clickp->color = pick_piece.color;     // l piece y3ref chno lon dyalo

                    // wach f l case jdida kayn khssm?
                    clickp->capture = false;
                    if (dest.piece.color != 0 && dest.piece.color != pick_piece.color) {
                        clickp->capture = true;
                        PlaySound(soundeat);
                        //lfikra hiya 0=case khawya 
                        //1 l case fiha piece white
                        //2 l case fiha piece Black
                    }

                    // wach f l case jdida kayn piece dyalna?
                    bool memeCouleur = false;
                    if (dest.piece.color == pick_piece.color) {
                        memeCouleur = true;
                    }
                    bool kingexist = false;//wach lking kyn
                    if (dest.piece.type == "King") {
                        kingexist = true;
                    }

                    // colonne/ligne dyal l case l9dima w jdida
                    int c1 = (int)(x_curp / 87);
                    int l1 = (int)(y_curp / 87);
                    int c2 = x / 87;
                    int l2 = y / 87;

                    bool roque = false;
                    if ( pick_piece.type == "King" && regles.peutRoquer(board, c1, l1, c2, l2)) {
                        roque = true;
                    }

                    if (roque == true || (kingexist == false && memeCouleur == false && regles.coupPossible(board, c1, l1, c2, l2))) {
                        Piece oldorig = pick_piece;//khabina square li hazina mnha l piece
                        Piece olddes = dest.piece;//khabina square li 7atina fiha square ola li a n7oto fiha square

                        dest.piece = pick_piece;          // move s7i7
                        orig.piece = Piece();             // l case l9dima khawya
                        //piece() ra fiha image khawya o color=0 o capture false o type ="" hadchi 3lch 7atinah f blasa org mnin hazina piece
                      
                        dest.piece.hasMoved = true;

                        if (roque == true) {
                            int pas = 1;
                            int cTour = 7;
                            if (c2 < c1) {
                                pas = -1;
                                cTour = 0;
                            }
                            Square& tour = regles.caseDe(board, cTour, l1);
                            Square& caseTour = regles.caseDe(board, c1 + pas, l1);
                            caseTour.piece = tour.piece;
                            caseTour.piece.hasMoved = true;
                            tour.piece = Piece();
                        }

                        
                        int  movingColor = dest.piece.color;

                        if (regles.roiEnEchec(board, movingColor) == true) {
                            // L-move kay-khlli l-King dyalk f khatar (bhal piece pinned): rjje3 kolchi kif kan
                            orig.piece = oldorig;
                            dest.piece = olddes;
                        }
                        else {

                            if (board.turn == WHITE_turn) {
                                board.turn = BLACK_turn;
                            }
                            else {
                                board.turn = WHITE_turn;
                            }

                            //  wach l khssm 3ndo move legal?
                            if (regles.aUnCoupLegal(board, board.turn) == false) {
                                if (regles.roiEnEchec(board, board.turn)) {
                                    etat = movingColor;
                                    PlaySound(soundwin);// MAT: li l3eb daba howa li rb7
                                }
                                else {
                                    etat = 3;                // PAT
                                }
                            }
                        }
                    }
                    else {
                        orig.piece = pick_piece;          // move ghalat: rj3ha, turn ma-ytbddelch
                    }
                }
            }
            board.ok = 0;
        }

       
        if (etat == 1) {
            DrawText("WHITE WIN (echec et mat)", 130, 330, 36, RED);
        }
        if (etat == 2) {
            DrawText("BLACK WIN (echec et mat)", 130, 330, 36, RED);
        }
        if (etat == 3) {
            DrawText("PAT: DRAW", 220, 330, 36, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    delete p, kn, b, r, q, k;
    UnloadSound(sounddrop);
    UnloadSound(souandpick);
    UnloadSound(soundeat);
    UnloadSound(soundwin);
    return 0;
}