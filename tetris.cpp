

// ROLLNO:BSCS26120

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL_SIZE = 30;

int pieceX = 120;
int pieceY = 0;

int shapes[7][4][4] = {
    {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,1,0},{0,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,0,0,0},{1,1,0,0},{0,0,0,0}},
    {{0,1,0,0},{0,1,0,0},{1,1,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}
};

int currentShape = 0;

int board[ROWS][COLS] = {};

void setPixel(int x, int y, int r, int g, int b)
{
    if (x < 0 || x >= img.W || y < 0 || y >= img.H)
        return;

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

void saveShape()
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (shapes[currentShape][row][col] == 1)
            {
                int boardRow = pieceY / CELL_SIZE + row;
                int boardCol = pieceX / CELL_SIZE + col;

                if (boardRow >= 0 && boardRow < ROWS &&
                    boardCol >= 0 && boardCol < COLS)
                {
                    board[boardRow][boardCol] = currentShape + 1;
                }
            }

            col++;
        }

        row++;
    }
}

void newShape()
{
    currentShape = rand() % 7;
    pieceX = 120;
    pieceY = 0;
}

void rotateshape(int shape[4][4], int rows, int cols)
{
    int temp[4][4] = {};

    int r = 0;

    while (r < rows)
    {
        int c = 0;

        while (c < cols)
        {
            temp[c][rows - 1 - r] = shape[r][c];
            c++;
        }

        r++;
    }

    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            shape[row][col] = temp[row][col];
            col++;
        }

        row++;
    }
}

int main()
{
    srand(time(0));

    img.W = COLS * CELL_SIZE;
    img.H = ROWS * CELL_SIZE;

    double lastFallTime = 0.0;
    bool firstFrame = true;
    bool gameOver = false;

    newShape();

    cout << "Left mouse click: A\n";
    cout << "Right mouse click: D\n";
    cout << "SPEED UP: S\n";
    cout << "Rotate in 180: L\n";
    cout << "Rotate in 270: R\n";
    cout << "Q: quit\n";

    while (display(img, 60) && !gameOver)
    {
        if (is_key_pressed('Q') || is_key_pressed('q'))
        {
            close_display();
            break;
        }

        if (is_key_pressed('A') || is_key_pressed('a'))
        {
            if (pieceX > 0)
                pieceX -= CELL_SIZE;
        }

        if (is_key_pressed('D') || is_key_pressed('d'))
        {
            if (pieceX < (COLS - 4) * CELL_SIZE)
                pieceX += CELL_SIZE;
        }

        if (is_key_pressed('S'))
        {
            pieceY = pieceY + CELL_SIZE;
        }

        if (is_key_pressed('L') || is_key_pressed('l'))
        {
            rotateshape(shapes[currentShape], 4, 4);
            rotateshape(shapes[currentShape], 4, 4);
        }

        if (is_key_pressed('R') || is_key_pressed('r'))
        {
            rotateshape(shapes[currentShape], 4, 4);
            rotateshape(shapes[currentShape], 4, 4);
            rotateshape(shapes[currentShape], 4, 4);
        }

        double currentTime = get_time();

        if (firstFrame)
        {
            lastFallTime = currentTime;
            firstFrame = false;
        }

        if (currentTime - lastFallTime >= 0.5)
        {
            int nextY = pieceY + CELL_SIZE;
            bool canMove = true;

            int row = 0;

            while (row < 4)
            {
                int col = 0;

                while (col < 4)
                {
                    if (shapes[currentShape][row][col] == 1)
                    {
                        int boardRow = nextY / CELL_SIZE + row;
                        int boardCol = pieceX / CELL_SIZE + col;

                        if (boardRow >= ROWS || boardCol >= COLS ||
                            (boardRow >= 0 && boardRow < ROWS &&
                             boardCol >= 0 && boardCol < COLS &&
                             board[boardRow][boardCol] != 0))
                        {
                            canMove = false;
                        }
                    }

                    col++;
                }

                row++;
            }

            if (canMove)
            {
                pieceY = nextY;
            }
            else
            {
                saveShape();
                newShape();

                if (board[0][4] != 0 || board[0][5] != 0)
                {
                    gameOver = true;
                }
            }

            lastFallTime = currentTime;
        }

        clearPicture();
        drawBoard();

        int row = 0;

        while (row < ROWS)
        {
            int col = 0;

            while (col < COLS)
            {
                if (board[row][col] != 0)
                {
                    int colors[7][3] = {
                        {255,255,0},
                        {180,0,255},
                        {0,255,255},
                        {255,120,0},
                        {0,100,255},
                        {0,255,0},
                        {255,0,0}
                    };

                    int color = board[row][col] - 1;

                    drawRect(
                        col * CELL_SIZE,
                        row * CELL_SIZE,
                        CELL_SIZE - 1,
                        CELL_SIZE - 1,
                        colors[color][0],
                        colors[color][1],
                        colors[color][2]
                    );
                }

                col++;
            }

            row++;
        }

        int colors[7][3] = {
            {255,255,0},
            {180,0,255},
            {0,255,255},
            {255,120,0},
            {0,100,255},
            {0,255,0},
            {255,0,0}
        };

        drawShape(
            shapes[currentShape],
            4,
            4,
            pieceX,
            pieceY,
            colors[currentShape][0],
            colors[currentShape][1],
            colors[currentShape][2]
        );
    }

    if (gameOver)
    {
        cout << "Game Over!\n";
        close_display();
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
