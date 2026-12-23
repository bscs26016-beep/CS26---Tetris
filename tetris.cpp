
#include "picture.h"
#include "helper.h"
#include <cstdlib>
#include <ctime>

Picture img;

// Board settings
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;

const int BOARD_X = 25;
const int BOARD_Y = 50;
int board[20][10]={};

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
int pieces[7][4][2] = {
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
    {{2,0}, {0,1}, {1,1}, {2,1}}
};
int currentPiece = 0;  // Starts with I piece

int pieceX = 3;
int pieceY = 0;
double lastFallTime = 0;
double fallDelay = 0.5;
void draw_piece()
{
    int i = 0;

    while (i < 4)
    {
        int x = 25 + (pieceX + pieces[currentPiece][i][0]) * 25;
        int y = 50 + (pieceY + pieces[currentPiece][i][1]) * 25;

        draw_rectangle(x, y, 25, 25, 255, 0, 0);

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
                draw_rectangle(x,y,25,25,255,0,0);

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
int main()
{
    img.W = 300;
    img.H = 600;
    srand(time(0));
    currentPiece=rand()%7;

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


      
       
       if (get_time() - lastFallTime >= fallDelay)
{
    int lowestRow = 0;
    int i = 0;

    while (i < 4)
    {
        if (pieces[currentPiece][i][1] > lowestRow)
        {
            lowestRow = pieces[currentPiece][i][1];
        }

        i++;
    }

    if (pieceY + lowestRow < 19)
    {
        pieceY++;
    }
    else{
        i=0;
        while(i<4){
            int row=pieceY + pieces[currentPiece][i][1];
            int col=pieceX + pieces[currentPiece][i][0];
            board[row][col]=1;
            i++;
        }
        currentPiece=rand()&7;
        pieceX=3;
        pieceY=0;
        }
    

    lastFallTime = get_time();
}
        draw_board();
        draw_locked_blocks();
        draw_piece();
    }

    return 0;
}
