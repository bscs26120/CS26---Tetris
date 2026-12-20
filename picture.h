// ROLLNO:BSCS26120
#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];   // [row y][column x][colour: 0 = red, 1 = green, 2 = blue]
    int W;                              // width of the picture in use
    int H;                              // height of the picture in use
};


void setPixel(int x, int y, int r, int g, int b);
void drawRect(int x, int y, int w, int h, int r, int g, int b);
void clearPicture();
void drawBoard();
/*

display() in helper.h shows a Picture in the window. Everything you want on the
screen (the board, the falling pieces, the score, ...) must be drawn into a
Picture by your own code.

You may change and extend this file. You design the rest of the game yourself.

*/
#endif // PICTURE_H
