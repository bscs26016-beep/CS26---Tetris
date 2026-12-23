
#include "picture.h"
#include "helper.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

Picture img;

// Board settings
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;


const int BOARD_X = 25;
const int BOARD_Y = 50;
int board[20][10]={};
int boardR[20][10]={};
int boardG[20][10]={};
int boardB[20][10]={};
int score=0;

// Set one pixel's colour
void set_pixel(int x, int y, int r, int g, int b)
{
    if (x >= 0 && x < img.W && y >= 0 && y < img.H)
    {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

// Draw a filled rectangle
void draw_rectangle(int x, int y, int width, int height,
                    int r, int g, int b)
{
    int j = 0;

    while (j < height)
    {
        int i = 0;

        while (i < width)
        {
            set_pixel(x + i, y + j, r, g, b);
            i++;
        }

        j++;
    }
}

// Draw the empty Tetris board
void draw_board()
{
    // Background
    draw_rectangle(0, 0, img.W, img.H, 20, 20, 30);

    int row = 0;

    while (row < ROWS)
    {
        int col = 0;

        while (col < COLS)
        {
            int x = BOARD_X + col * CELL;
            int y = BOARD_Y + row * CELL;

            // Draw individual cell
            draw_rectangle(x, y, CELL - 1, CELL - 1,
                           55, 55, 70);

            col++;
        }

        row++;
    }

    // Board border
    draw_rectangle(BOARD_X - 3, BOARD_Y - 3,
                   COLS * CELL + 6, 3, 150, 150, 170);

    draw_rectangle(BOARD_X - 3, BOARD_Y + ROWS * CELL,
                   COLS * CELL + 6, 3, 150, 150, 170);
}
// 7 Tetris pieces
int pieces[8][4][2] = {
    // I
    {{0,0}, {1,0}, {2,0}, {3,0}},

    // O
    {{0,0}, {1,0}, {0,1}, {1,1}},

    // T
    {{1,0}, {0,1}, {1,1}, {2,1}},

    // S
    {{1,0}, {2,0}, {0,1}, {1,1}},

    // Z
    {{0,0}, {1,0}, {1,1}, {2,1}},

    // J
    {{0,0}, {0,1}, {1,1}, {2,1}},

    // L
    {{2,0}, {0,1}, {1,1}, {2,1}},
     
   // Vertical I
    {{0,0}, {0,1}, {0,2}, {0,3}},
};
int currentPiece = 0;  // Starts with I piece

int pieceX = 3;
int pieceY = 0;
int pieceR=255;
int pieceG=0;
int pieceB=0;
double lastFallTime = 0;
double fallDelay = 0.5;
void draw_piece()
{
    int i = 0;

    while (i < 4)
    {
        int x = 25 + (pieceX + pieces[currentPiece][i][0]) * 25;
        int y = 50 + (pieceY + pieces[currentPiece][i][1]) * 25;

        draw_rectangle(x, y, CELL-1, CELL-1, pieceR, pieceG, pieceB);

        i++;
    }
}
void draw_locked_blocks(){
    int row=0;
    while(row<20){
        int col=0;
        while(col<10){
            if(board[row][col]==1){
                int x=25 + col * 25;
                int y=50 + row *25;
                draw_rectangle(x,y,CELL - 1,CELL - 1,boardR[row][col],boardG[row][col],boardB[row][col]);

            }
            col++;
        }
        row++;

    }
}
bool can_move_horizontal(int newX)
{
    int i = 0;

    while (i < 4)
    {
        int col = newX + pieces[currentPiece][i][0];

        if (col < 0 || col >= 10)
        {
            return false;
        }

        i++;
    }

    return true;
}
bool can_move_down(int newY){
    int i=0;
    while(i <4){
        int row=newY + pieces[currentPiece][i][1];
        int col=pieceX + pieces[currentPiece][i][0];
        if(row>=ROWS){
            return false;
        }
        if(board[row][col]==1){
            return false;
        }
        i++;
    }
    return true;
}
void clear_rows(){
    int row=ROWS-1;
    while(row>=0){
        int col=0;
        bool full=true;
        while(col<COLS){
            if(board[row][col]==0){
                full=false;
            }
            col++;
        }
        if(full){
            int r=row;
            while(r>0){
                int c=0;
                while(c<COLS){
                    board[r][c]=board[r-1][c];
                      boardR[r][c]=boardR[r-1][c];
                      boardG[r][c]=boardG[r-1][c];
                      boardB[r][c]=boardB[r-1][c];
                      c++;
                }
                r--;
            }
            int c=0;
            while(c<COLS){
                board[0][c]=0;
                boardR[0][c]=0;
                boardG[0][c]=0;
                boardB[0][c]=0;
                c++;
            }
            score=score+100;
            cout << "Cleared row: " << row << endl;
            cout << "Score: " << score << endl;
        }
        else{
            row--;
        }
    }
}
bool can_spawn()
{
    int i = 0;

    while (i < 4)
    {
        int row = pieceY + pieces[currentPiece][i][1];
        int col = pieceX + pieces[currentPiece][i][0];

        if (board[row][col] == 1)
        {
            return false;
        }

        i++;
    }

    return true;
}
void rotate_piece(){
    int i=0;
    while(i<4){
        int oldX=pieces[currentPiece][i][0];
        int oldY=pieces[currentPiece][i][1];
        pieces[currentPiece][i][0]=3-oldY;
        pieces[currentPiece][i][1]=oldX;

        i++;
    }
}
                    
    
int main()
{
    img.W = 300;
    img.H = 600;
    srand(time(0));
    currentPiece=rand()%8;
    
    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display();
        }
        // Move left
        if (is_key_pressed(263))
        {
            if(can_move_horizontal(pieceX-1)){
            pieceX--;
        }
    }
// Move right
if(is_key_pressed(262)){
    if(can_move_horizontal(pieceX +1)){
        pieceX++;
    }
}
// Rotate piece using UP arrow
if (is_key_pressed(265))
{
    rotate_piece();
}

      
       
       if (get_time() - lastFallTime >= fallDelay)
{
    if(can_move_down(pieceY + 1)){
        pieceY++;
    }
    else{

        int i=0;
        while(i<4){
            int row=pieceY + pieces[currentPiece][i][1];
            int col=pieceX + pieces[currentPiece][i][0];

            board[row][col]=1;
            boardR[row][col]=pieceR;
            boardG[row][col]=pieceG;
            boardB[row][col]=pieceB;
            i++;
        }
        clear_rows();
        
        currentPiece=rand()%8;
        pieceR=rand() %256;
        pieceG=rand()%256;
        pieceB=rand()%256;

        pieceX=3;
        pieceY=0;
        if (!can_spawn())
{
    cout << "GAME OVER!" << endl;
    close_display();
    return 0;
}
        }
    

    lastFallTime = get_time();
}
        draw_board();
        draw_locked_blocks();
        draw_piece();
    }

    return 0;
}
