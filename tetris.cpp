
#include "picture.h"
#include "helper.h"

Picture img;

// Board settings
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;

const int BOARD_X = 25;
const int BOARD_Y = 50;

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

int main()
{
    img.W = 300;
    img.H = 600;

    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display();
        }

        draw_board();
    }

    return 0;
}
