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
int gameState = 0;
int menuChoice = 0;
int previousLevel = 1;
bool winPending = false;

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
    if (ch == 'H')
    {
        int p[7] = {17, 17, 17, 31, 17, 17, 17};
        return p[row];
    }

    if (ch == 'W')
    {
        int p[7] = {17, 17, 17, 21, 21, 21, 10};
        return p[row];
    }

    if (ch == 'M')
    {
        int p[7] = {17, 27, 21, 21, 17, 17, 17};
        return p[row];
    }

    if (ch == 'F')
    {
        int p[7] = {31, 16, 16, 30, 16, 16, 16};
        return p[row];
    }

    if (ch == 'B')
    {
        int p[7] = {30, 17, 17, 30, 17, 17, 30};
        return p[row];
    }

    if (ch == 'K')
    {
        int p[7] = {17, 18, 20, 24, 20, 18, 17};
        return p[row];
    }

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

    if (ch == 'Q')
    {
        int p[7] = {14, 17, 17, 17, 21, 18, 14};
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

void drawLargeText(const char text[], int centerX, int y)
{
    int width = textWidth(text) * 3 - 12;
    int x = centerX - width / 2;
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
                    drawRect(x + col * 6, y + row * 6, 5, 5, 245, 215, 125);
                }
                col++;
            }
            row++;
        }

        x += 36;
        i++;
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

int getNextLevelLines();

void drawGameInfo()
{
    int panelX = gridCols * cellSize + 10;
    int panelWidth = 150;
    int boxX = panelX + 15;
    int boxWidth = panelWidth - 30;
    int centerX = panelX + panelWidth / 2;

    drawRect(panelX, 0, panelWidth, img.H, 27, 33, 48);

    drawCenteredText("NEXT", centerX, 20);

    drawRect(boxX - 3, 42, boxWidth + 6, 121, 58, 95, 140);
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

    drawRect(boxX - 3, 177, boxWidth + 6, 91, 58, 95, 140);
    drawRect(boxX, 180, boxWidth, 85, 43, 51, 68);
    drawCenteredText("SCORE", centerX, 190);
    drawCenteredNumber(score, centerX, 225);

    drawRect(boxX - 3, 272, boxWidth + 6, 91, 58, 95, 140);
    drawRect(boxX, 275, boxWidth, 85, 43, 51, 68);
    drawCenteredText("LEVEL", centerX, 285);
    drawCenteredNumber(level, centerX, 320);

    drawRect(boxX - 3, 367, boxWidth + 6, 91, 58, 95, 140);
    drawRect(boxX, 370, boxWidth, 85, 43, 51, 68);
    drawCenteredText("LINES", centerX, 380);
    drawCenteredNumber(linesCleared, centerX, 415);

    drawRect(boxX - 3, 462, boxWidth + 6, 91, 58, 95, 140);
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

    drawRect(boxX - 3, 555, boxWidth + 6, 43, 58, 95, 140);
    drawRect(boxX, 558, boxWidth, 37, 74, 95, 120);
    if (paused)
    {
        drawCenteredText("RESUME", centerX, 570);
    }
    else
    {
        drawCenteredText("PAUSE", centerX, 570);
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

    if (linesCleared >= 5)
    {
        level++;
    }

    int requiredLines = 20;

    while (linesCleared >= requiredLines)
    {
        level++;
        requiredLines += 10;
    }

    if (level > previousLevel)
    {
        winPending = true;
        previousLevel = level;
    }
}

int getNextLevelLines()
{
    if (level == 1)
    {
        return 5;
    }

    if (level == 2)
    {
        return 20;
    }

    return 20 + (level - 2) * 10;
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

void resetGame()
{
    int row = 0;

    while (row < gridRows)
    {
        int col = 0;

        while (col < gridCols)
        {
            board[row][col] = 0;
            col++;
        }
        row++;
    }

    score = 0;
    level = 1;
    linesCleared = 0;
    gameOver = false;
    paused = false;
    winPending = false;
    previousLevel = 1;
    bagCount = 7;

    row = 0;
    while (row < 7)
    {
        shapeBag[row] = row;
        row++;
    }

    nextShape = randomShape();
    newPiece();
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

void drawStartScreen()
{
    drawRect(0, 0, img.W, img.H, 10, 20, 30);
    drawRect(25, 35, img.W - 50, img.H - 70, 58, 95, 140);
    drawRect(28, 38, img.W - 56, img.H - 76, 12, 25, 50);
    drawLargeText("TETRIS", img.W / 2, 70);

    int centerX = img.W / 2;
    int optionY = 240;

    if (menuChoice == 0)
    {
        drawRect(70, optionY - 15, img.W - 140, 55, 43, 51, 68);
    }
    else if (menuChoice == 1)
    {
        drawRect(70, optionY + 55, img.W - 140, 55, 43, 51, 68);
    }
    else
    {
        drawRect(70, optionY + 125, img.W - 140, 55, 43, 51, 68);
    }

    drawCenteredText("START GAME", centerX, optionY);
    drawCenteredText("HOW TO PLAY", centerX, optionY + 70);
    drawCenteredText("EXIT GAME", centerX, optionY + 140);
}

void drawHowToPlayScreen()
{
    drawRect(0, 0, img.W, img.H, 10, 20, 30);
    drawRect(25, 25, img.W - 50, img.H - 50, 58, 95, 140);
    drawRect(28, 28, img.W - 56, img.H - 56, 12, 25, 50);
    drawLargeText("HOW TO PLAY", img.W / 2, 50);

    drawCenteredText("A D LEFT RIGHT", img.W / 2, 170);
    drawCenteredText("S DOWN", img.W / 2, 220);
    drawCenteredText("W ROTATE", img.W / 2, 270);
    drawCenteredText("SPACE HARD DROP", img.W / 2, 320);
    drawCenteredText("P  PAUSE", img.W / 2, 370);
    drawCenteredText("Q  QUIT", img.W / 2, 420);
    drawCenteredText("ENTER BACK", img.W / 2, 510);
}

void drawGameOverScreen()
{
    drawRect(0, 0, img.W, img.H, 55, 35, 45);
    drawRect(35, 35, img.W - 70, img.H - 70, 110, 75, 90);
    drawRect(38, 38, img.W - 76, img.H - 76, 55, 35, 45);
    drawLargeText("GAME OVER", img.W / 2, 70);

    drawCenteredText("SCORE", img.W / 2, 180);
    drawCenteredNumber(score, img.W / 2, 210);
    drawCenteredText("LEVEL", img.W / 2, 250);
    drawCenteredNumber(level, img.W / 2, 280);
    drawCenteredText("LINES", img.W / 2, 320);
    drawCenteredNumber(linesCleared, img.W / 2, 350);

    int optionY = 390;
    if (menuChoice == 0)
    {
        drawRect(90, optionY - 15, img.W - 180, 55, 43, 51, 68);
    }
    else if (menuChoice == 1)
    {
        drawRect(90, optionY + 55, img.W - 180, 55, 43, 51, 68);
    }
    else
    {
        drawRect(90, optionY + 125, img.W - 180, 55, 43, 51, 68);
    }

    drawCenteredText("PLAY AGAIN", img.W / 2, optionY);
    drawCenteredText("MAIN MENU", img.W / 2, optionY + 70);
    drawCenteredText("EXIT GAME", img.W / 2, optionY + 140);
}

void drawWinningScreen()
{
    drawRect(0, 0, img.W, img.H, 25, 55, 65);
    drawRect(35, 35, img.W - 70, img.H - 70, 70, 125, 125);
    drawRect(38, 38, img.W - 76, img.H - 76, 25, 55, 65);
    drawCenteredText("CONGRATULATIONS", img.W / 2, 80);
    drawCenteredText("YOU WIN", img.W / 2, 150);

    drawCenteredText("SCORE", img.W / 2, 220);
    drawCenteredNumber(score, img.W / 2, 250);
    drawCenteredText("LEVEL", img.W / 2, 285);
    drawCenteredNumber(level, img.W / 2, 315);
    drawCenteredText("LINES", img.W / 2, 350);
    drawCenteredNumber(linesCleared, img.W / 2, 380);

    int optionY = 430;
    if (menuChoice == 0)
    {
        drawRect(90, optionY - 15, img.W - 180, 55, 43, 51, 68);
    }
    else if (menuChoice == 1)
    {
        drawRect(90, optionY + 55, img.W - 180, 55, 43, 51, 68);
    }
    else
    {
        drawRect(90, optionY + 125, img.W - 180, 55, 43, 51, 68);
    }

    drawCenteredText("PLAY AGAIN", img.W / 2, optionY);
    drawCenteredText("MAIN MENU", img.W / 2, optionY + 70);
    drawCenteredText("EXIT GAME", img.W / 2, optionY + 140);
}

void drawThankYouScreen()
{
    drawRect(0, 0, img.W, img.H, 15, 30, 55);
    drawRect(35, 35, img.W - 70, img.H - 70, 58, 95, 140);
    drawRect(38, 38, img.W - 76, img.H - 76, 15, 30, 55);
    drawLargeText("THANK YOU", img.W / 2, 150);
    drawCenteredText("FOR PLAYING", img.W / 2, 250);
    drawCenteredText("ENTER OR Q TO EXIT", img.W / 2, 380);
}


int main()
{
    srand(time(0));

    img.W = gridCols * cellSize + 160;
    img.H = gridRows * cellSize;

    menu();

    resetGame();
    gameState = 0;
    menuChoice = 0;
    double lastTime = 0.0;

    while (display(img, 60))
    {
        double currentTime = get_time();

        if (gameState == 0)
        {
            if (is_key_pressed(265) || is_key_pressed('W'))
            {
                menuChoice--;
                if (menuChoice < 0)
                {
                    menuChoice = 2;
                }
            }

            if (is_key_pressed(264) || is_key_pressed('S'))
            {
                menuChoice++;
                if (menuChoice > 2)
                {
                    menuChoice = 0;
                }
            }

            if (is_key_pressed(257) || is_key_pressed(32))
            {
                if (menuChoice == 0)
                {
                    resetGame();
                    gameState = 2;
                    lastTime = currentTime;
                }
                else if (menuChoice == 1)
                {
                    gameState = 1;
                }
                else
                {
                            gameState = 5;
                }
            }

            if (is_key_pressed('Q'))
            {
                gameState = 5;
            }


            Position mouse = get_mouse_pos();

            if (is_mouse_left_pressed())
            {
                int optionY = 240;

                if (mouse.x >= 70 && mouse.x <= img.W - 70 &&
                    mouse.y >= optionY - 15 && mouse.y <= optionY + 40)
                {
                    resetGame();
                    gameState = 2;
                    lastTime = currentTime;
                }
                else if (mouse.x >= 70 && mouse.x <= img.W - 70 &&
                         mouse.y >= optionY + 55 && mouse.y <= optionY + 110)
                {
                    gameState = 1;
                }
                else if (mouse.x >= 70 && mouse.x <= img.W - 70 &&
                         mouse.y >= optionY + 125 && mouse.y <= optionY + 180)
                {
                    gameState = 5;
                }
            }

            drawStartScreen();
        }
        else if (gameState == 1)
        {
            if (is_key_pressed(257) || is_key_pressed(32))
            {
                gameState = 0;
                menuChoice = 0;
            }

            if (is_key_pressed('Q'))
            {
                gameState = 5;
            }

            drawHowToPlayScreen();
        }
        else if (gameState == 2)
        {
            if (is_key_pressed('Q'))
            {
                gameState = 5;
            }

            if (is_key_pressed('P'))
            {
                paused = !paused;
            }

            Position mouse = get_mouse_pos();
            int panelX = gridCols * cellSize + 10;
            int boxX = panelX + 15;
            int boxWidth = 150 - 30;

            if (is_mouse_left_pressed())
            {
                if (mouse.x >= boxX && mouse.x <= boxX + boxWidth &&
                    mouse.y >= 558 && mouse.y <= 595)
                {
                    paused = !paused;
                }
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

            if (gameOver)
            {
                gameState = 3;
                menuChoice = 0;
            }
            else if (winPending)
            {
                winPending = false;
                gameState = 4;
                menuChoice = 0;
            }

            drawBoard();
        }
        else if (gameState == 3 || gameState == 4)
        {
            if (is_key_pressed(265) || is_key_pressed('W'))
            {
                menuChoice--;
                if (menuChoice < 0)
                {
                    menuChoice = 2;
                }
            }

            if (is_key_pressed(264) || is_key_pressed('S'))
            {
                menuChoice++;
                if (menuChoice > 2)
                {
                    menuChoice = 0;
                }
            }

            if (is_key_pressed(257) || is_key_pressed(32))
            {
                if (menuChoice == 0)
                {
                    resetGame();
                    gameState = 2;
                    lastTime = currentTime;
                }
                else if (menuChoice == 1)
                {
                    gameState = 0;
                    menuChoice = 0;
                }
                else
                {
                    gameState = 5;
                }
            }

            if (is_key_pressed('Q'))
            {
                gameState = 5;
            }

            Position mouse = get_mouse_pos();

            if (is_mouse_left_pressed())
            {
                int optionY = 390;
                if (gameState == 4)
                {
                    optionY = 430;
                }

                if (mouse.x >= 90 && mouse.x <= img.W - 90 &&
                    mouse.y >= optionY - 15 && mouse.y <= optionY + 40)
                {
                    resetGame();
                    gameState = 2;
                    lastTime = currentTime;
                }
                else if (mouse.x >= 90 && mouse.x <= img.W - 90 &&
                         mouse.y >= optionY + 55 && mouse.y <= optionY + 110)
                {
                    gameState = 0;
                    menuChoice = 0;
                }
                else if (mouse.x >= 90 && mouse.x <= img.W - 90 &&
                         mouse.y >= optionY + 125 && mouse.y <= optionY + 180)
                {
                    gameState = 5;
                }
            }

            if (gameState == 3)
            {
                drawGameOverScreen();
            }
            else if (gameState == 4)
            {
                drawWinningScreen();
            }
        }
        else
        {
            if (is_key_pressed(257) || is_key_pressed(32) || is_key_pressed('Q'))
            {
                break;
            }

            drawThankYouScreen();
        }
    }

    cout << "\n===== GAME OVER =====\n";
    cout << "Final Score: " << score << endl;
    cout << "Thanks for playing!" << endl;
    close_display();

    return 0;
}