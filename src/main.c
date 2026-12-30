#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

int main(void) {
    InitWindow(560, 560, "Chess");
    SetTargetFPS(60);
    Color light  = { 235, 236, 208, 255 };
    Color dark = { 115, 149, 82, 255 };
    Color olive = { 80, 110, 50, 255 };
    // Loading black textures
    Texture2D black_bishop = LoadTexture("assets/pieces/black_bishop.png");
    Texture2D black_king   = LoadTexture("assets/pieces/black_king.png");
    Texture2D black_knight = LoadTexture("assets/pieces/black_knight.png");
    Texture2D black_pawn   = LoadTexture("assets/pieces/black_pawn.png");
    Texture2D black_queen  = LoadTexture("assets/pieces/black_queen.png");
    Texture2D black_rook   = LoadTexture("assets/pieces/black_rook.png");

    // Loading white textures
    Texture2D white_bishop = LoadTexture("assets/pieces/white_bishop.png");
    Texture2D white_king   = LoadTexture("assets/pieces/white_king.png");
    Texture2D white_knight = LoadTexture("assets/pieces/white_knight.png");
    Texture2D white_pawn   = LoadTexture("assets/pieces/white_pawn.png");
    Texture2D white_queen  = LoadTexture("assets/pieces/white_queen.png");
    Texture2D white_rook   = LoadTexture("assets/pieces/white_rook.png");

    InitAudioDevice();

    Sound capture = LoadSound("assets/sounds/capture.mp3");
    Sound castle = LoadSound("assets/sounds/castle.mp3");
    Sound lose = LoadSound("assets/sounds/lose.mp3");
    Sound move = LoadSound("assets/sounds/move.mp3");
    Sound start = LoadSound("assets/sounds/start.mp3");

    typedef enum {
        Empty,
        Pawn,
        Knight,
        Bishop,
        Rook,
        Queen,
        King
    } piecetype;
    typedef enum {
        White = 1,
        Black = -1
    } color;

    typedef struct {
        char piecetype;
        int color;
    } piece;

    piece chessboard[8][8] = { Empty };
    piecetype order[] = { Rook, Knight, Bishop, Queen, King, Bishop, Knight, Rook };

    // Pawns for White and Black
    for (int col = 0; col < 8; col++) {
        chessboard[1][col] = (piece){ Pawn, Black };
        chessboard[6][col] = (piece){ Pawn, White };
    };

    // All of the pieces (without Pawns!)
    for (int col = 0; col < 8; col++) {
        chessboard[0][col] = (piece){ order[col], Black };
        chessboard[7][col] = (piece){ order[col], White };
    };

    int selectedCol = -1;
    int selectedRow = -1;
    char selectedFigure;
    int turn = 1;
    
    
    
    while (!WindowShouldClose()) {
        
        Vector2 marked = GetMousePosition();
        int mouseCol = marked.x / 70;
        int mouseRow = marked.y / 70;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) == true) {
                if (selectedRow == -1) {
                    if (chessboard[mouseRow][mouseCol].piecetype != Empty && ((turn % 2 == 1 && chessboard[mouseRow][mouseCol].color == White) || (turn % 2 == 0 && chessboard[mouseRow][mouseCol].color == Black))) {
                        selectedCol = mouseCol;
                        selectedRow = mouseRow;
                    }
                }
                else if ( mouseRow == selectedRow && mouseCol == selectedCol) {
                    selectedCol = -1;
                    selectedRow = -1;
                }

                else if ((chessboard[mouseRow][mouseCol].piecetype != Empty) && (chessboard[mouseRow][mouseCol].color == chessboard[selectedRow][selectedCol].color)) {
                    selectedCol = mouseCol;
                    selectedRow = mouseRow;
                }
                else {

                    int change_row = abs(selectedRow - mouseRow);
                    int change_col = abs(selectedCol - mouseCol);
                    int pawn_change_row = selectedRow - mouseRow;
                    int canMove = 0;

                    
                    switch (chessboard[selectedRow][selectedCol].piecetype) {



                            // finish this
                            case Pawn:
                            //     if (chessboard[mouseRow][mouseCol].piecetype != Empty) {
                            //         if change_row == 1 && change_col == 1 {
                            //             canMove = 1;
                            //         }
                            //     }
                            // // finish this

                            //     else {
                            //         if (pawn_change_row == chessboard[selectedRow][selectedCol].color && change_col == 0) {
                            //             canMove = 1;
                            //         }
                            //     }
                            //     break;
                                canMove = 1;
                                break;
                            case Knight:
                                if (change_row == 2 && change_col == 1 || change_row == 1 && change_col == 2) {
                                    canMove = 1;
                                }
                                break;

                            case Bishop: 
                                if (change_row == change_col) {
                                    canMove = 1;
                                }
                                break;

                            case Rook:
                                if (change_row == 0 || change_col == 0) {
                                    canMove = 1;
                                }
                                break;

                            case King:
                                if (change_col <= 1 && change_row <= 1) {
                                    canMove = 1;
                                }
                                break;
                            case Queen:
                                if (change_row == change_col || change_row == 0 || change_col == 0)
                                    canMove = 1;
                                break;
                                

                            default:
                            break;  
                    }





                    if (canMove == 1) {
                        PlaySound(move); 
                        turn++;
                        chessboard[mouseRow][mouseCol] = chessboard[selectedRow][selectedCol];
                        chessboard[selectedRow][selectedCol].piecetype = Empty;
                        selectedCol = -1;
                        selectedRow = -1;
                        canMove = 0;
                    }
                }
            }
         


        BeginDrawing();
                    for (int row = 0; row < 8; row++) {

                        for (int col = 0; col < 8; col++) {
                            if ((row + col) % 2 == 0)   
                            {
                                DrawRectangle(col * 70, row * 70, 70, 70, light);
                            } 
                            else 
                            {
                                DrawRectangle(col * 70, row * 70, 70, 70, dark);
                            }
                            DrawRectangleLinesEx((Rectangle) {selectedCol * 70, selectedRow * 70, 70, 70 }, 5.0f, olive);

                            // Scanning chessboard for pieces and drawing thfem.
                                switch (chessboard[row][col].piecetype) {
                                    case Knight:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_knight, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_knight, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    case Bishop:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_bishop, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_bishop, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    case Queen:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_queen, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_queen, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    case Rook:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_rook, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_rook, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    case King:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_king, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_king, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    case Pawn:
                                        if (chessboard[row][col].color == Black) {
                                            DrawTexture(black_pawn, col * 70, row * 70, WHITE);
                                        } else {
                                            DrawTexture(white_pawn, col * 70, row * 70, WHITE);
                                        }
                                        break;

                                    default:
                                            break;
                                }
                            }  
                        }
        EndDrawing();
    }
    // Unloading the textures
    UnloadTexture(black_bishop); 
    UnloadTexture(black_king);  
    UnloadTexture(black_knight);
    UnloadTexture(black_pawn);   
    UnloadTexture(black_queen); 
    UnloadTexture(black_rook);
    UnloadTexture(white_bishop);
    UnloadTexture(white_king);  
    UnloadTexture(white_knight);
    UnloadTexture(white_pawn);   
    UnloadTexture(white_queen); 
    UnloadTexture(white_rook); 
    // Unloading the sounds
    UnloadSound(capture);
    UnloadSound(castle);
    UnloadSound(lose);
    UnloadSound(move);
    UnloadSound(start);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}   