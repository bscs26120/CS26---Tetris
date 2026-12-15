// BSCS26120
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "picture.h"
#include "helper.h"
using namespace std;

Picture img;

const int gridRows = 20;
const int gridCols = 10;
const int cellSize = 30;

int board[gridRows][gridCols] = {};
int score = 0;
int shape = 0;
int pieceX = 3, pieceY = 0;
bool gameOver = false;
int colors[7][3] = {
    {255, 255, 0},
    {180, 0, 255},
    {0, 255, 255},
    {255, 120, 0},
    {0, 100, 255},
    {0, 255, 0},
    {255, 0, 0}};
int gameShapes[7][4][4] = {
    {{1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 0, 0, 0}, {1, 0, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

int currentPiece[4][4];

void drawRect(int x, int y, int w, int h, int r, int g, int b)
{
    int startX = x;
    int startY = y;

    while (y < startY + h)
    {
        x = startX;

        while (x < startX + w)
        {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void drawShape(int piece[4][4], int x, int y, int color)
{
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (piece[row][col] == 1)
            {
                drawRect(
                    (x + col) * cellSize,
                    (y + row) * cellSize,
                    cellSize - 2,
                    cellSize - 2,
                    colors[color][0],
                    colors[color][1],
                    colors[color][2]);
            }
            col++;
        }
        row++;
    }
}

void drawBoard()
{
    drawRect(0, 0, img.W, img.H, 25, 25, 0);

    int row = 0;

    while (row < gridRows)
    {
        int col = 0;

        while (col < gridCols)
        {
            if (board[row][col] != 0)
            {
                int color = board[row][col] - 1;

                drawRect( col * cellSize, row * cellSize, cellSize - 2, cellSize - 2, colors[color][0], colors[color][1], colors[color][2]);
            }
            col++;
        }
        row++;
    }

    if (!gameOver)
    {
        drawShape(currentPiece, pieceX, pieceY, shape);
    }
}

void newPiece()
{
    shape = rand() % 7;

    int i = 0;

    while (i < 4)
    {
        int j = 0;

        while (j < 4)
        {
            currentPiece[i][j] = gameShapes[shape][i][j];
            j++;
        }
        i++;
    }

    pieceX = 3;
    pieceY = 0;
}

void menu()
{
    cout << "\n===== TETRIS =====\n";
    cout << "A / LEFT ARROW  = Move Left\n";
    cout << "D / RIGHT ARROW = Move Right\n";
    cout << " DOWN ARROW  = Move Down\n";
    cout << "S/UP ARROW        = Rotate\n";
    
    cout << "Q               = Quit\n\n";
}

bool isValidMove(int x, int y, int piece[4][4] = currentPiece)
{
    int i = 0;

    while (i < 4)
    {
        int j = 0;

        while (j < 4)
        {
            if (piece[i][j] == 1)
            {
                int newRow = y + i;
                int newCol = x + j;

                if (newCol < 0 || newCol >= gridCols || newRow >= gridRows)
                {
                    return false;
                }

                if (newRow >= 0 && board[newRow][newCol] != 0)
                {
                    return false;
                }
            }
            j++;
        }
        i++;
    }

    return true;
}

void rotatePiece(int x, int y)
{
    int temp[4][4] = {};

    int i = 0;

    while (i < 4)
    {
        int j = 0;

        while (j < 4)
        {
            temp[j][3 - i] = currentPiece[i][j];
            j++;
        }
        i++;
    }

    if (isValidMove(x, y, temp))
    {
        i = 0;

        while (i < 4)
        {
            int j = 0;

            while (j < 4)
            {
                currentPiece[i][j] = temp[i][j];
                j++;
            }
            i++;
        }
    }
}

void savePiece()
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (currentPiece[row][col] == 1)
            {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= 0 && boardRow < gridRows && boardCol >= 0 && boardCol < gridCols)
                {
                    board[boardRow][boardCol] = shape+ 1;
                }
            }
        }
    }
}
void clearLines()
{
    int i = gridRows - 1;

    while (i >= 0)
    {
        bool full = true;
        int j = 0;

        while (j < gridCols)
        {
            if (board[i][j] == 0)
            {
                full = false;
                break;
            }
            j++;
        }

        if (full)
        {
            int r = i;

            while (r > 0)
            {
                int c = 0;

                while (c < gridCols)
                {
                    board[r][c] = board[r - 1][c];
                    c++;
                }
                r--;
            }

            j = 0;

            while (j < gridCols)
            {
                board[0][j] = 0;
                j++;
            }

            score += 100;
            i++;
        }

        i--;
    }
}
void lockPiece()
{
    savePiece();
    clearLines();
    newPiece();

    cout << "Score: " << score << endl;
}

int main()
{
    srand(time(0));

    img.W = gridCols * cellSize;
    img.H = gridRows * cellSize;

    menu();
    newPiece();
    double lasttime=0.0;
    while (display(img, 60) && !gameOver)
    {
        double currentTime = get_time();
        if (is_key_pressed('Q'))
        {
            close_display();
            break;
        }

        if (is_key_pressed(263)||is_key_pressed('A'))
        {
            if (isValidMove(pieceX - 1, pieceY))
            {
                pieceX--;
            }
        }

        if (is_key_pressed(262)||is_key_pressed('D') )
        {
            if (isValidMove(pieceX + 1, pieceY))
            {
                pieceX++;
            }
        }

        if (is_key_pressed(265)||is_key_pressed('S'))
        {
            rotatePiece(pieceX, pieceY);
        }

        drawBoard();
    
     if (is_key_pressed(264)||is_key_pressed('R'))
        {
            if (isValidMove(pieceX, pieceY + 1, currentPiece))
            {
                pieceY++;
            }
            else
            {
                lockPiece();
            }

            lasttime = currentTime;
        };
            if (currentTime - lasttime >= 0.8 && !gameOver)
        {
            if (isValidMove(pieceX, pieceY + 1, currentPiece))
            {
                pieceY++;
            }
            else
            {
                lockPiece();
            }

            lasttime = currentTime;
        }

        drawBoard();
    }
    if (gameOver)
    {
        cout << "\n===== GAME OVER =====\n";
        cout << "Final Score: " << score <<"Thanks for playing " << endl;
        close_display();
    }

    return 0;
}


