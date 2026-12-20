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
int linesCleared = 0;
int shape = 0;
int nextShape = 0;
int shapeBag[7] = {0, 1, 2, 3, 4, 5, 6};
int bagCount = 7;

int pieceX = 3;
int pieceY = 0;

bool gameOver = false;
bool paused = false;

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
    if (ch == 'A')
    {
        int p[7] = {14, 17, 17, 31, 17, 17, 17};
        return p[row];
    }

    if (ch == 'P')
    {
        int p[7] = {30, 17, 17, 30, 16, 16, 16};
        return p[row];
    }

    if (ch == 'U')
    {
        int p[7] = {17, 17, 17, 17, 17, 17, 14};
        return p[row];
    }

    if (ch == 'D')
    {
        int p[7] = {30, 17, 17, 17, 17, 17, 30};
        return p[row];
    }

    if (ch == 'G')
    {
        int p[7] = {15, 16, 16, 19, 17, 17, 15};
        return p[row];
    }

    if (ch == 'I')
    {
        int p[7] = {31, 4, 4, 4, 4, 4, 31};
        return p[row];
    }

    if (ch == 'Y')
    {
        int p[7] = {17, 17, 10, 4, 4, 4, 4};
        return p[row];
    }

    if (ch == 'S')
    {
        int p[7] = {15, 16, 16, 14, 1, 1, 30};
        return p[row];
    }

    if (ch == 'C')
    {
        int p[7] = {15, 16, 16, 16, 16, 16, 15};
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
        int p[7] = {31, 16, 16, 30, 16, 16, 31};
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
        int p[7] = {16, 16, 16, 16, 16, 16, 31};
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

int textWidth(const char text[])
{
    int width = 0;
    int i = 0;

    while (text[i] != '\0')
    {
        width += 12;
        i++;
    }

    if (i > 0)
    {
        width -= 2;
    }

    return width;
}

void drawCenteredText(const char text[], int centerX, int y)
{
    int width = textWidth(text);
    drawText(text, centerX - width / 2, y);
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

void drawCenteredNumber(int number, int centerX, int y)
{
    int digitCount = 1;
    int value = number;

    if (value < 0)
    {
        value = 0;
    }

    while (value >= 10)
    {
        digitCount++;
        value /= 10;
    }

    int width = digitCount * 20 - 5;
    drawNumber(number, centerX - width / 2, y);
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
    int panelWidth = 150;
    int boxX = panelX + 15;
    int boxWidth = panelWidth - 30;
    int centerX = panelX + panelWidth / 2;

    drawRect(panelX, 0, panelWidth, img.H, 27, 33, 48);

    drawCenteredText("NEXT", centerX, 20);

    drawRect(boxX, 45, boxWidth, 115, 43, 51, 68);

    int previewSize = 18;
    int previewGap = 4;
    int previewMinRow = 4;
    int previewMaxRow = -1;
    int previewMinCol = 4;
    int previewMaxCol = -1;
    int row = 0;

    while (row < 4)
    {
        int col = 0;

        while (col < 4)
        {
            if (gameShapes[nextShape][row][col] == 1)
            {
                if (row < previewMinRow)
                {
                    previewMinRow = row;
                }
                if (row > previewMaxRow)
                {
                    previewMaxRow = row;
                }
                if (col < previewMinCol)
                {
                    previewMinCol = col;
                }
                if (col > previewMaxCol)
                {
                    previewMaxCol = col;
                }
            }

            col++;
        }

        row++;
    }

    if (previewMaxRow >= previewMinRow && previewMaxCol >= previewMinCol)
    {
        int previewWidth = (previewMaxCol - previewMinCol + 1) * previewSize
                         + (previewMaxCol - previewMinCol) * previewGap;
        int previewHeight = (previewMaxRow - previewMinRow + 1) * previewSize
                          + (previewMaxRow - previewMinRow) * previewGap;
        int previewX = boxX + (boxWidth - previewWidth) / 2;
        int previewY = 55 + (95 - previewHeight) / 2;

        row = previewMinRow;
        while (row <= previewMaxRow)
        {
            int col = previewMinCol;

            while (col <= previewMaxCol)
            {
                if (gameShapes[nextShape][row][col] == 1)
                {
                    drawRect(
                        previewX + (col - previewMinCol) * (previewSize + previewGap),
                        previewY + (row - previewMinRow) * (previewSize + previewGap),
                        previewSize,
                        previewSize,
                        colors[nextShape][0],
                        colors[nextShape][1],
                        colors[nextShape][2]
                    );
                }

                col++;
            }

            row++;
        }
    }

    drawRect(boxX, 180, boxWidth, 85, 43, 51, 68);
    drawCenteredText("SCORE", centerX, 190);
    drawCenteredNumber(score, centerX, 225);

    drawRect(boxX, 275, boxWidth, 85, 43, 51, 68);
    drawCenteredText("LEVEL", centerX, 285);
    drawCenteredNumber(level, centerX, 320);

    drawRect(boxX, 370, boxWidth, 85, 43, 51, 68);
    drawCenteredText("LINES", centerX, 380);
    drawCenteredNumber(linesCleared, centerX, 415);

    drawRect(boxX, 465, boxWidth, 85, 43, 51, 68);
    drawCenteredText("STATUS", centerX, 475);

    if (paused)
    {
        drawCenteredText("PAUSED", centerX, 510);
    }
    else
    {
        drawCenteredText("PLAYING", centerX, 510);
    }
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
    int kickX[7] = {0, -1, -2, 1, 2, 0, 0};
    int kickY[7] = {0, 0, 0, 0, 0, -1, -2};
    int kickIndex = 0;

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

    while (kickIndex < 7)
    {
        if (isValidMove(x + kickX[kickIndex], y + kickY[kickIndex], temp))
        {
            pieceX = x + kickX[kickIndex];
            pieceY = y + kickY[kickIndex];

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

            break;
        }

        kickIndex++;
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
    int clearedLines = 0;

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

            clearedLines++;
            linesCleared++;
            row++;
        }

        row--;
    }

    while (clearedLines > 0)
    {
        score += 25;
        clearedLines--;
    }
}

void updateLevel()
{
    level = 1;
    int requiredLines = 30;

    while (linesCleared >= requiredLines)
    {
        level++;
        requiredLines += 10;
    }
}

int randomShape()
{
    if (bagCount == 0)
    {
        int i = 0;

        while (i < 7)
        {
            shapeBag[i] = i;
            i++;
        }

        bagCount = 7;
    }

    int index = rand() % bagCount;
    int next = shapeBag[index];
    bagCount--;

    while (index < bagCount)
    {
        shapeBag[index] = shapeBag[index + 1];
        index++;
    }

    return next;
}

void newPiece()
{
    shape = nextShape;
    nextShape = randomShape();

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
    updateLevel();
    newPiece();

    cout << "Score: " << score << endl;
}

void hardDrop()
{
    while (isValidMove(pieceX, pieceY + 1))
    {
        pieceY++;
        score += 5;
    }

    updateLevel();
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
    cout << "P           = Pause or Resume \n";
    cout << "Q           = Quit\n\n";
}

int main()
{
    srand(time(0));

    img.W = gridCols * cellSize + 160;
    img.H = gridRows * cellSize;

    menu();

    nextShape = randomShape();
    newPiece();

    double lastTime = 0.0;

    while (display(img, 60) && !gameOver)
    {
        double currentTime = get_time();

        if (is_key_pressed('Q'))
        {
            break;
        }

        if (is_key_pressed('P'))
        {
            paused = !paused;
        }

        if ((is_key_pressed(263)||is_key_pressed('A')) && !paused)
        {
            if (isValidMove(pieceX - 1, pieceY))
            {
                pieceX--;
            }
        }

        if ((is_key_pressed(262)||is_key_pressed('D')) && !paused)
        {
            if (isValidMove(pieceX + 1, pieceY))
            {
                pieceX++;
            }
        }

        if ((is_key_pressed(265)||is_key_pressed('W')) && !paused)
        {
            rotatePiece(pieceX, pieceY);
        }

        if ((is_key_pressed(264)||is_key_pressed('S')) && !paused)
        {
            if (isValidMove(pieceX, pieceY + 1))
            {
                pieceY++;
                score += 5;
                updateLevel();
            }
            else
            {
                lockPiece();
            }

            lastTime = currentTime;
        }

        if ((is_key_pressed(32)||is_key_pressed(' ')) && !paused)
        {
            hardDrop();
            lastTime = currentTime;
        }

        double fallSpeed = 0.5 - (level - 1) * 0.1;

        if (fallSpeed < 0.05)
        {
            fallSpeed = 0.05;
        }

        if (currentTime - lastTime >= fallSpeed && !gameOver && !paused)
        {
            if (isValidMove(pieceX, pieceY + 1))
            {
                pieceY++;
                score += 5;
                updateLevel();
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