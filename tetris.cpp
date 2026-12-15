#if 0
// Superseded duplicate implementation.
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
    shape = nextShape;
    nextShape = rand() % 7;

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

    if (!isValidMove(pieceX, pieceY))
    {
        gameOver = true;
    }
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



#endif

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
int level = 1;
int shape = 0;
int nextShape = 0;

int pieceX = 3;
int pieceY = 0;

bool gameOver = false;

int colors[7][3] = {
    {245, 210, 75},
    {170, 115, 230},
    {65, 205, 215},
    {235, 145, 75},
    {80, 145, 235},
    {90, 195, 125},
    {225, 95, 105}
};

int gameShapes[7][4][4] = {{{1, 1, 0, 0},
                            {1, 1, 0, 0},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0}},
                           {{1, 1, 1, 0},
                            {0, 1, 0, 0},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0}},
                           {{1, 1, 1, 1},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0}},
                           {{1, 0, 0, 0},
                            {1, 0, 0, 0},
                            {1, 1, 0, 0},
                            {0, 0, 0, 0}},
                           {{0, 1, 0, 0},
                            {0, 1, 0, 0},
                            {1, 1, 0, 0},
                            {0, 0, 0, 0}},
                           {{0, 1, 1, 0},
                            {1, 1, 0, 0},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0}},
                           {{1, 1, 0, 0},
                            {0, 1, 1, 0},
                            {0, 0, 0, 0},
                            {0, 0, 0, 0}}

};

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

int getLetter(char ch, int row)
{
    if (ch == 'S')
    {
        int p[7] = {31, 16, 16, 31, 1, 1, 31};
        return p[row];
    }

    if (ch == 'C')
    {
        int p[7] = {31, 1, 1, 1, 1, 1, 31};
        return p[row];
    }

    if (ch == 'O')
    {
        int p[7] = {31, 17, 17, 17, 17, 17, 31};
        return p[row];
    }

    if (ch == 'R')
    {
        int p[7] = {30, 17, 17, 30, 20, 18, 17};
        return p[row];
    }

    if (ch == 'E')
    {
        int p[7] = {31, 1, 1, 31, 1, 1, 31};
        return p[row];
    }

    if (ch == 'N')
    {
        int p[7] = {17, 25, 25, 21, 19, 19, 17};
        return p[row];
    }

    if (ch == 'X')
    {
        int p[7] = {17, 17, 10, 4, 10, 17, 17};
        return p[row];
    }

    if (ch == 'T')
    {
        int p[7] = {31, 4, 4, 4, 4, 4, 4};
        return p[row];
    }

    if (ch == 'L')
    {
        int p[7] = {1, 1, 1, 1, 1, 1, 31};
        return p[row];
    }

    if (ch == 'V')
    {
        int p[7] = {17, 17, 17, 17, 17, 10, 4};
        return p[row];
    }

    return 0;
}

int getDigit(int number, int row)
{
    int digits[10][5] = {
        {7, 5, 5, 5, 7},
        {2, 6, 2, 2, 7},
        {7, 1, 7, 4, 7},
        {7, 1, 7, 1, 7},
        {5, 5, 7, 1, 1},
        {7, 4, 7, 1, 7},
        {7, 4, 7, 5, 7},
        {7, 1, 1, 1, 1},
        {7, 5, 7, 5, 7},
        {7, 5, 7, 1, 7}
    };

    return digits[number][row];
}

void drawText(const char text[], int x, int y)
{
    int i = 0;

    while (text[i] != '\0')
    {
        int row = 0;

        while (row < 7)
        {
            int pattern = getLetter(text[i], row);
            int col = 0;

            while (col < 5)
            {
                if (pattern & (16 >> col))
                {
                    drawRect(x + col * 2, y + row * 2, 2, 2,
                             225, 230, 240);
                }

                col++;
            }

            row++;
        }

        x += 12;
        i++;
    }
}

void drawNumber(int number, int x, int y)
{
    int digitArray[10] = {};
    int count = 0;

    if (number == 0)
    {
        digitArray[count] = 0;
        count++;
    }

    while (number > 0 && count < 10)
    {
        digitArray[count] = number % 10;
        number /= 10;
        count++;
    }

    int i = count - 1;

    while (i >= 0)
    {
        int row = 0;

        while (row < 5)
        {
            int pattern = getDigit(digitArray[i], row);
            int col = 0;

            while (col < 3)
            {
                if (pattern & (4 >> col))
                {
                    drawRect(x + col * 5, y + row * 7, 4, 6,
                             245, 215, 125);
                }

                col++;
            }

            row++;
        }

        x += 20;
        i--;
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
                drawRect( (x + col) * cellSize + 3, (y + row) * cellSize + 3, cellSize - 6, cellSize - 6, colors[color][0], colors[color][1], colors[color][2] );
            }

            col++;
        }

        row++;
    }
}

void drawGameInfo()
{
    int panelX = gridCols * cellSize + 10;

    drawRect(panelX, 0, 160, img.H, 27, 33, 48);

    drawText("NEXT", panelX + 48, 20);

    drawRect(panelX + 15, 45, 130, 115, 43, 51, 68);

    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (gameShapes[nextShape][row][col] == 1)
            {
                drawRect( panelX + 32 + col * 22, 62 + row * 22, 18, 18, colors[nextShape][0], colors[nextShape][1], colors[nextShape][2] );
            }

            col++;
        }

        row++;
    }

    drawRect(panelX + 15, 180, 130, 85, 43, 51, 68);
    drawText("SCORE", panelX + 48, 190);
    drawNumber(score, panelX + 45, 225);

    drawRect(panelX + 15, 285, 130, 85, 43, 51, 68);
    drawText("LEVEL", panelX + 48, 295);
    drawNumber(level, panelX + 65, 330);
}

void drawBoard()
{
    drawRect(0, 0, img.W, img.H, 10, 20, 30);

    int row = 0;

    while (row < gridRows)
    {
        int col = 0;

        while (col < gridCols)
        {
            drawRect(
                col * cellSize,
                row * cellSize,
                cellSize - 1,
                cellSize - 1,
                43, 51, 68
            );

            if (board[row][col] != 0)
            {
                int color = board[row][col] - 1;

                drawRect( col * cellSize + 3, row * cellSize + 3, cellSize - 6, cellSize - 6, colors[color][0], colors[color][1], colors[color][2] );
            }

            col++;
        }

        row++;
    }

    if (!gameOver)
    {
        drawShape(currentPiece, pieceX, pieceY, shape);
    }

    drawGameInfo();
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
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (currentPiece[row][col] == 1)
            {
                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= 0 && boardRow < gridRows && boardCol >= 0 && boardCol < gridCols)
                {
                    board[boardRow][boardCol] = shape + 1;
                }
            }

            col++;
        }

        row++;
    }
}

void clearLines()
{
    int row = gridRows - 1;

    while (row >= 0)
    {
        bool full = true;
        int col = 0;

        while (col < gridCols)
        {
            if (board[row][col] == 0)
            {
                full = false;
                break;
            }

            col++;
        }

        if (full)
        {
            int r = row;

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

            col = 0;

            while (col < gridCols)
            {
                board[0][col] = 0;
                col++;
            }

            score += 100;
            row++;
        }

        row--;
    }

    level = score / 500 + 1;
}

void newPiece()
{
    shape = nextShape;
    nextShape = rand() % 7;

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

    if (!isValidMove(pieceX, pieceY))
    {
        gameOver = true;
    }
}

void lockPiece()
{
    savePiece();
    clearLines();
    newPiece();

    cout << "Score: " << score << endl;
}

void hardDrop()
{
    while (isValidMove(pieceX, pieceY + 1))
    {
        pieceY++;
    }

    lockPiece();
}

void menu()
{
    cout << "\n===== TETRIS =====\n";
    cout << "LEFT ARROW  = Move Left or A \n";
    cout << "RIGHT ARROW = Move Right or D \n";
    cout << "DOWN ARROW  = Move Down or S \n";
    cout << "UP ARROW    = Rotate or W  \n";
    cout << "SPACE       = Hard Drop or SPACEBAR \n";
    cout << "Q           = Quit\n\n";
}

int main()
{
    srand(time(0));

    img.W = gridCols * cellSize + 160;
    img.H = gridRows * cellSize;

    menu();

    nextShape = rand() % 7;
    newPiece();

    double lastTime = 0.0;

    while (display(img, 60) && !gameOver)
    {
        double currentTime = get_time();

        if (is_key_pressed('Q'))
        {
            break;
        }

        if (is_key_pressed(263)||is_key_pressed('A'))
        {
            if (isValidMove(pieceX - 1, pieceY))
            {
                pieceX--;
            }
        }

        if (is_key_pressed(262)||is_key_pressed('D'))
        {
            if (isValidMove(pieceX + 1, pieceY))
            {
                pieceX++;
            }
        }

        if (is_key_pressed(265)||is_key_pressed('W'))
        {
            rotatePiece(pieceX, pieceY);
        }

        if (is_key_pressed(264)||is_key_pressed('S'))
        {
            if (isValidMove(pieceX, pieceY + 1))
            {
                pieceY++;
            }
            else
            {
                lockPiece();
            }

            lastTime = currentTime;
        }

        if (is_key_pressed(32)||is_key_pressed(' '))
        {
            hardDrop();
            lastTime = currentTime;
        }

        double fallSpeed = 0.8- (level - 1) * 0.08;

        if (fallSpeed < 0.1)
        {
            fallSpeed = 0.1;
        }

        if (currentTime - lastTime >= fallSpeed && !gameOver)
        {
            if (isValidMove(pieceX, pieceY + 1))
            {
                pieceY++;
            }
            else
            {
                lockPiece();
            }

            lastTime = currentTime;
        }

        drawBoard();
    }

    cout << "\n===== GAME OVER =====\n";
    cout << "Final Score: " << score << endl;
    cout << "Thanks for playing!" << endl;

    close_display();

    return 0;
}