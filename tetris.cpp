// ROLLNO:BSCS26120
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

const int ROWS=20;
const int COLS=10;
const int CELL_SIZE=30;
void setPixel(int x, int y, int r, int g, int b) {
    if (x < 0 || x >= img.W || y < 0 || y >= img.H) 
    return;
    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;
}
void drawRect(int x, int y, int w, int h, int r, int g, int b) {
    
    int row=y;
    while(row<y+h ) {
        int col=x;
        while(col<x+w) {
            setPixel(col,row,r,g,b);
            col++;
        }
        row++;
    }
}
void drawBoard(){
   int row=0;
   while(row<ROWS) {
        int col=0;
        while(col < COLS) {
            int x=col*CELL_SIZE;
            int y=row*CELL_SIZE;
               
            drawRect(x,y,CELL_SIZE,CELL_SIZE,80,80,80);
            col++;
        }
        row++;
    }

}
void clearPicture()
{
    drawRect(0, 0, img.W, img.H, 0, 0, 0);
}

    

int main() {
    img.W = COLS * CELL_SIZE;
    img.H = ROWS * CELL_SIZE;
    clearPicture();
    drawBoard();
    
    cout << "Q: quit\n";

    while (display(img, 60)) {
         clearPicture();
         drawBoard();

        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        // Your game goes here.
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
