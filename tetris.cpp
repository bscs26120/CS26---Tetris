
// ROLLNO:BSCS26120
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL_SIZE = 30;

int pieceX = 120;
int pieceY = 0;

int O[4][4] = {{1,1,0,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}};
int T[4][4] = {{1,1,1,0}, {0,1,0,0}, {0,0,0,0}, {0,0,0,0}};
int I[4][4] = {{1,1,1,1}, {0,0,0,0}, {0,0,0,0}, {0,0,0,0}};
int L[4][4] = {{1,0,0,0}, {1,0,0,0}, {1,1,0,0}, {0,0,0,0}};
int J[4][4] = {{0,1,0,0}, {0,1,0,0}, {1,1,0,0}, {0,0,0,0}};
int S[4][4] = {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}};
int Z[4][4] = {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}};

void setPixel(int x, int y, int r, int g, int b)
{
    if (x < 0 || x >= img.W || y < 0 || y >= img.H){
        return;
    }
    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;
}

void drawRect(int x, int y, int w, int h, int r, int g, int b)
{
    int row = y;

    while (row < y + h)
    {
        int col = x;

        while (col < x + w)
        {
            setPixel(col, row, r, g, b);
            col++;
        }

        row++;
    }
}

void drawBoard()
{
    int row = 0;

    while (row < ROWS)
    {
        int col = 0;

        while (col < COLS)
        {
            int x = col * CELL_SIZE;
            int y = row * CELL_SIZE;

            drawRect(x, y, CELL_SIZE - 1, CELL_SIZE - 1, 255, 255, 255);
            col++;
        }

        row++;
    }
}

void clearPicture()
{
    drawRect(0, 0, img.W, img.H, 0, 0, 0);
}

void drawShape(int shape[4][4], int rows, int cols, int startX, int startY, int r, int g, int b)
{
    int row = 0;

    while (row < rows)
    {
        int col = 0;

        while (col < cols)
        {
            if (shape[row][col] == 1)
            {
                int x = startX + col * CELL_SIZE;
                int y = startY + row * CELL_SIZE;

                drawRect(x, y, CELL_SIZE - 1, CELL_SIZE - 1, r, g, b);
            }

            col++;
        }

        row++;
    }
}

int main()
{
    img.W = COLS * CELL_SIZE;
    img.H = ROWS * CELL_SIZE;

    clearPicture();
    drawBoard();

    cout << "Q: quit\n";

    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display();
        }

        if (is_key_pressed('A') && pieceX >= CELL_SIZE)
        {
            pieceX = pieceX - CELL_SIZE;
        }

        if (is_key_pressed('D') && pieceX < (COLS - 2) * CELL_SIZE)
        {
            pieceX = pieceX + CELL_SIZE;
        }

        if (is_key_pressed('S') && pieceY < (ROWS - 2) * CELL_SIZE)
        {
            pieceY = pieceY + CELL_SIZE;
        }

        clearPicture();
        drawBoard();

        drawShape(I, 1, 4, 120, 30, 0, 255, 255);
        drawShape(T, 2, 3, 30, 120, 180, 0, 255);
        drawShape(L, 3, 2, 120, 120, 255, 120, 0);
        drawShape(J, 3, 2, 210, 120, 0, 100, 255);
        drawShape(S, 2, 3, 30, 240, 0, 255, 0);
        drawShape(Z, 2, 3, 150, 240, 255, 0, 0);

        drawShape(O, 2, 2, pieceX, pieceY, 255, 255, 0);
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
