// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

Picture canvas, screen, resized, original;

Picture saved[6], backgrounds[6];
int current = 0, latest = 0;

void remember(Picture& image){
    if (current == 5){
        int i = 0;
        while (i < 4){
            saved[i] = saved[i+1];
            backgrounds[i] = backgrounds[i+1];
            i++;
        }
        current--;
    }
    saved[current] = image;
    backgrounds[current] = original;
    current++;
    latest = current;
}

void line(int x1, int y1, int x2, int y2,
          int colour[], int rad, bool restore = false){

    int changeX = x2 - x1;
    int changeY = y2 - y1;

    int distanceX = changeX;
    int distanceY = changeY;

    if (distanceX < 0) distanceX = -distanceX;
    if (distanceY < 0) distanceY = -distanceY;

    int steps = distanceX;

    if (distanceY > steps) steps = distanceY;
    if (steps == 0) steps = 1;

    int i = 0;

    while (i <= steps){

        int x = x1 + changeX * i / steps;
        int y = y1 + changeY * i / steps;

        int py = y - rad;

        while (py <= y + rad){

            int px = x - rad;

            while (px <= x + rad){

                if (px >= 0 && px < canvas.W &&
                    py >= 0 && py < canvas.H){

                    int c = 0;

                    while (c < 3){

                        if (restore){
                            canvas.pic[py][px][c] =
                                original.pic[py][px][c];
                        }
                        else{
                            canvas.pic[py][px][c] = colour[c];
                        }

                        c++;
                    }
                }

                px++;
            }

            py++;
        }

        i++;
    }
}

int read_number(int number){

    int digit = 0;

    while (digit <= 9){

        if (is_key_pressed('0' + digit) && number < 10){
            number = number * 10 + digit;
        }

        digit++;
    }

    if (is_key_pressed(259)){
        number = number / 10;
    }

    return number;
}

void grey(Picture& img){

    int y = 0;

    while (y < img.H){

        int x = 0;

        while (x < img.W){

            int average = (img.pic[y][x][0] +
                           img.pic[y][x][1] +
                           img.pic[y][x][2]) / 3;

            img.pic[y][x][0] = average;
            img.pic[y][x][1] = average;
            img.pic[y][x][2] = average;

            x++;
        }

        y++;
    }
}

void red(Picture& img){

    int y = 0;

    while (y < img.H){

        int x = 0;

        while (x < img.W){

            if (img.pic[y][x][0] != 255 ||
                img.pic[y][x][1] != 255 ||
                img.pic[y][x][2] != 255){

                img.pic[y][x][1] = 0;
                img.pic[y][x][2] = 0;
            }

            x++;
        }

        y++;
    }
}

void tint(int colour[]){

    int c = 0;

    while (c < 3){

        colour[c] = (colour[c] + 255) / 2;

        c++;
    }
}

void rectangle(int x1, int y1, int x2, int y2,
               int colour[], int rad){

    line(x1, y1, x2, y1, colour, rad);
    line(x2, y1, x2, y2, colour, rad);
    line(x2, y2, x1, y2, colour, rad);
    line(x1, y2, x1, y1, colour, rad);
}

void triangle(int x1, int y1, int x2, int y2,
              int x3, int y3, int colour[], int rad){

    line(x1, y1, x2, y2, colour, rad);
    line(x2, y2, x3, y3, colour, rad);
    line(x3, y3, x1, y1, colour, rad);
}

void circle(int cx, int cy, int edgeX, int edgeY,
            int colour[], int rad, bool half){

    int dx = edgeX - cx;
    int dy = edgeY - cy;

    int size = 0;

    while ((size + 0.5) * (size + 0.5) < dx * dx + dy * dy){
        size++;
    }

    double outer = size + rad + 0.5;
    double inner = size - rad - 0.5;

    if (inner < 0){
        inner = 0;
    }

    int y = 0;

    while (y < canvas.H){

        int x = 0;

        while (x < canvas.W){

            dx = x - cx;
            dy = y - cy;

            int distance = dx * dx + dy * dy;

            if (distance >= inner * inner &&
                distance <= outer * outer &&
                (!half || y <= cy)){

                canvas.pic[y][x][0] = colour[0];
                canvas.pic[y][x][1] = colour[1];
                canvas.pic[y][x][2] = colour[2];
            }

            x++;
        }

        y++;
    }
}

void arc(int cx, int cy, int edgeX, int edgeY,
         int colour[], int rad){

    circle(cx, cy, edgeX, edgeY, colour, rad, true);
}

void mirror(Picture& img){

    int y = 0;

    while (y < img.H){

        int x = 0;

        while (x < img.W / 2){

            int other = img.W - 1 - x;

            int c = 0;

            while (c < 3){

                int temp = img.pic[y][x][c];

                img.pic[y][x][c] = img.pic[y][other][c];

                img.pic[y][other][c] = temp;

                c++;
            }

            x++;
        }

        y++;
    }
}

void border(int colour[], int width){

    int i = 0;

    while (i < width && 2*i < canvas.W && 2*i < canvas.H){

        rectangle(i, i, canvas.W-1-i, canvas.H-1-i,
                  colour, 0);

        i++;
    }
}

void frame(int colour[], int width){

    int middle[3] = {255,255,255};

    if (colour[0] + colour[1] + colour[2] > 600){

        middle[0] = 83;
        middle[1] = 55;
        middle[2] = 74;
    }

    border(colour, 3*width);
    border(middle, 2*width);
    border(colour, width);
}

void crop(Picture& img, int x1, int y1, int x2, int y2){

    if (x1 > x2){

        int temp = x1;
        x1 = x2;
        x2 = temp;
    }

    if (y1 > y2){

        int temp = y1;
        y1 = y2;
        y2 = temp;
    }

    img.W = x2 - x1 + 1;
    img.H = y2 - y1 + 1;

    int y = 0;

    while (y < img.H){

        int x = 0;

        while (x < img.W){

            int c = 0;

            while (c < 3){

                img.pic[y][x][c] = img.pic[y1+y][x1+x][c];

                c++;
            }

            x++;
        }

        y++;
    }
}

void stretch(Picture& img, int newW, int newH){

    if (newW < 1 || newH < 1 ||
        newW > 850 || newH > 530){

        cout << "Size must fit inside 850 x 530." << endl;

        return;
    }

    int y = 0;

    while (y < newH){

        int oldY = y * img.H / newH;

        int x = 0;

        while (x < newW){

            int oldX = x * img.W / newW;

            int c = 0;

            while (c < 3){

                resized.pic[y][x][c] = img.pic[oldY][oldX][c];

                c++;
            }

            x++;
        }

        y++;
    }

    resized.W = newW;
    resized.H = newH;

    img = resized;
}

void scale(int percent){

    stretch(canvas, canvas.W * percent / 100,
            canvas.H * percent / 100);

    stretch(original, original.W * percent / 100,
            original.H * percent / 100);
}

void text(Picture& img, int x, int y, char letter,
          int colour[], int size){

    char font[36][5][6] = {
        {".###.","#...#","#####","#...#","#...#"},
        {"####.","#...#","####.","#...#","####."},
        {".####","#....","#....","#....",".####"},
        {"####.","#...#","#...#","#...#","####."},
        {"#####","#....","####.","#....","#####"},
        {"#####","#....","####.","#....","#...."},
        {".####","#....","#.###","#...#",".###."},
        {"#...#","#...#","#####","#...#","#...#"},
        {"#####","..#..","..#..","..#..","#####"},
        {"..###","...#.","...#.","#..#.",".##.."},
        {"#...#","#..#.","###..","#..#.","#...#"},
        {"#....","#....","#....","#....","#####"},
        {"#...#","##.##","#.#.#","#...#","#...#"},
        {"#...#","##..#","#.#.#","#..##","#...#"},
        {".###.","#...#","#...#","#...#",".###."},
        {"####.","#...#","####.","#....","#...."},
        {".###.","#...#","#...#","#..#.",".##.#"},
        {"####.","#...#","####.","#..#.","#...#"},
        {".####","#....",".###.","....#","####."},
        {"#####","..#..","..#..","..#..","..#.."},
        {"#...#","#...#","#...#","#...#",".###."},
        {"#...#","#...#","#...#",".#.#.","..#.."},
        {"#...#","#...#","#.#.#","##.##","#...#"},
        {"#...#",".#.#.","..#..",".#.#.","#...#"},
        {"#...#",".#.#.","..#..","..#..","..#.."},
        {"#####","...#.","..#..",".#...","#####"},
        {".###.","#..##","#.#.#","##..#",".###."},
        {"..#..",".##..","..#..","..#..",".###."},
        {"####.","....#",".###.","#....","#####"},
        {"####.","....#",".###.","....#","####."},
        {"#..#.","#..#.","#####","...#.","...#."},
        {"#####","#....","####.","....#","####."},
        {".###.","#....","####.","#...#",".###."},
        {"#####","....#","...#.","..#..",".#..."},
        {".###.","#...#",".###.","#...#",".###."},
        {".###.","#...#",".####","....#",".###."}
    };

    int index = letter - 'A';

    if (letter >= '0' && letter <= '9'){

        index = 26 + letter - '0';
    }

    else if (letter < 'A' || letter > 'Z'){

        return;
    }

    int row = 0;

    while (row < 5 * size){

        int col = 0;

        while (col < 5 * size){

            if (font[index][row/size][col/size] == '#'){

                if (x+col >= 0 && x+col < img.W &&
                    y+row >= 0 && y+row < img.H){

                    int c = 0;

                    while (c < 3){

                        img.pic[y+row][x+col][c] = colour[c];

                        c++;
                    }
                }
            }

            col++;
        }

        row++;
    }
}

void shape(int xs[], int ys[], int count,
           int colour[], int rad){

    int i = 1;

    while (i < count){

        line(xs[i-1], ys[i-1],
             xs[i], ys[i], colour, rad);

        i++;
    }

    if (count >= 3){

        line(xs[count-1], ys[count-1],
             xs[0], ys[0], colour, rad);
    }
}

bool loadBMP(){

    ifstream file("image.bmp", ios::binary);

    if (!file){

        return false;
    }

    long long header[54];

    int i = 0;

    while (i < 54){

        header[i] = file.get();

        if (header[i] < 0){

            return false;
        }

        i++;
    }

    long long offset = header[10] + 256*header[11] +
                       65536*header[12] + 16777216*header[13];

    long long info = header[14] + 256*header[15] +
                     65536*header[16] + 16777216*header[17];

    long long width = header[18] + 256*header[19] +
                      65536*header[20] + 16777216*header[21];

    long long height = header[22] + 256*header[23] +
                       65536*header[24] + 16777216*header[25];

    if (header[0] != 'B' || header[1] != 'M' ||
        info < 40 || offset < 14 + info ||
        header[26] != 1 || header[27] != 0 ||
        header[28] != 24 || header[29] != 0 ||
        header[30] + header[31] +
        header[32] + header[33] != 0){

        return false;
    }

    bool topDown = height >= 2147483648LL;

    if (topDown){

        height = 4294967296LL - height;
    }

    if (width < 1 || width > 1000 ||
        height < 1 || height > 1000){

        return false;
    }

    file.seekg(offset);

    int padding = (4 - (width * 3) % 4) % 4;

    int row = 0;

    while (row < height){

        int y = height - 1 - row;

        if (topDown){

            y = row;
        }

        int x = 0;

        while (x < width){

            resized.pic[y][x][2] = file.get();
            resized.pic[y][x][1] = file.get();
            resized.pic[y][x][0] = file.get();

            if (!file){

                return false;
            }

            x++;
        }

        i = 0;

        while (i < padding){

            if (file.get() < 0){

                return false;
            }

            i++;
        }

        row++;
    }

    resized.W = width;
    resized.H = height;

    remember(canvas);
    canvas = resized;

    if (width > 850 || height > 530){

        if (width * 530 > height * 850){

            stretch(canvas, 850,
                    (height * 850 + width - 1) / width);
        }

        else{

            stretch(canvas,
                    (width * 530 + height - 1) / height, 530);
        }
    }

    original = canvas;

    return true;
}

void eyedropper(int x, int y, int colour[]){

    if (x < 0 || x >= canvas.W ||
        y < 0 || y >= canvas.H){

        return;
    }

    int c = 0;

    while (c < 3){

        colour[c] = canvas.pic[y][x][c];

        c++;
    }
}

int nextColour(int index){

    index++;

    if (index > 11){

        index = 2;
    }

    return index;
}

void pastel(Picture& img){

    int y = 0;

    while (y < img.H){

        int x = 0;

        while (x < img.W){

            int c = 0;

            while (c < 3){

                int value = img.pic[y][x][c];

                img.pic[y][x][c] = (value + 255) / 2;

                c++;
            }

            x++;
        }

        y++;
    }
}

void stamp(int x, int y, char pattern[][10], int colour[], int rad){
    int size = 2 + rad / 2;
    int width = 9 * size;
    int row = 0;
    while (row < width){
        int col = 0;
        while (col < width){
            int px = x + col - width / 2;
            int py = y + row - width / 2;
            if (px >= 0 && px < canvas.W && py >= 0 && py < canvas.H &&
                pattern[row / size][col / size] == '#'){
                int c = 0;
                while (c < 3){
                    canvas.pic[py][px][c] = colour[c];
                    c++;
                }
            }
            col++;
        }
        row++;
    }
}

int main(){

    int xs[30], ys[30];

    char word[150];

    int count = 0;

    screen.W = 900;
    screen.H = 700;

    canvas.W = 850;
    canvas.H = 530;

    int colours[12][3] = {
        {0,0,0},       // Black
        {255,255,255}, // White
        {230,70,80},   // Red
        {255,155,80},  // Orange
        {255,220,70},  // Yellow
        {80,180,110},  // Green
        {70,130,230},  // Blue
        {155,100,210}, // Purple
        {255,155,195}, // Pink
        {195,170,245}, // Lavender
        {150,230,190}, // Mint
        {145,215,245}  // Sky blue
    };

    char shortcuts[] = "IBELDYCAPWGRTMKOFSUXVZ-N+<!=HJ1234567";

    char hints[37][50] = {
        "I IMPORT BMP",
        "B BRUSH",
        "E ERASER",
        "L LINE  TWO POINTS",
        "D RECTANGLE  TWO CORNERS",
        "Y TRIANGLE  THREE POINTS",
        "C CIRCLE  CENTRE THEN EDGE",
        "A ARC  CENTRE THEN EDGE",
        "P POLYGON  CLICK CORNERS THEN ENTER",
        "W TEXT  CLICK THEN TYPE AND PRESS ENTER",
        "G GREY",
        "R RED FILTER",
        "T LIGHTER BRUSH",
        "M MIRROR",
        "K CROP  TWO CORNERS",
        "O BORDER",
        "F FRAME",
        "S HALF SIZE",
        "U DOUBLE SIZE",
        "X HALF WIDTH",
        "V HALF HEIGHT",
        "Z FIT CANVAS",
        "SMALLER BRUSH",
        "N RADIUS  TYPE 0 TO 12 THEN ENTER",
        "LARGER BRUSH",
        "BACKSPACE",
        "CANCEL",
        "APPLY",
        "H PICK A COLOUR",
        "J RAINBOW BRUSH",
        "1 PASTEL FILTER",
        "2 HEART BRUSH",
        "3 SPARKLE BRUSH",
        "4 FLOWER STAMP",
        "5 UNDO", "6 REDO", "7 CLEAR CANVAS"
    };

    char icons[37][9][10] = {
        {
            ".###.....",
            ".#..####.",
            ".#.....#.",
            ".#.###.#.",
            ".#..#..#.",
            ".#.###.#.",
            ".#.....#.",
            ".#######.",
            "........."
        },
        {
            ".......##",
            "......###",
            ".....###.",
            "....###..",
            "...###...",
            "..###....",
            ".###.....",
            ".##......",
            "#........"
        },
        {
            ".....#...",
            "....#.#..",
            "...#...#.",
            "..#.....#",
            ".#.#...#.",
            "#...#.#..",
            ".#...#...",
            "..###....",
            "....#####"
        },
        {
            "......###",
            "......###",
            "......###",
            ".....#...",
            "....#....",
            "...#.....",
            "###......",
            "###......",
            "###......"
        },
        {
            ".........",
            "#########",
            "#.......#",
            "#.......#",
            "#.......#",
            "#.......#",
            "#.......#",
            "#########",
            "........."
        },
        {
            "....#....",
            "....#....",
            "...#.#...",
            "...#.#...",
            "..#...#..",
            "..#...#..",
            ".#.....#.",
            ".#.....#.",
            "#########"
        },
        {
            "...###...",
            ".##...##.",
            ".#.....#.",
            "#.......#",
            "#.......#",
            "#.......#",
            ".#.....#.",
            ".##...##.",
            "...###..."
        },
        {
            ".........",
            ".........",
            "...###...",
            ".##...##.",
            ".#.....#.",
            "#.......#",
            "#.......#",
            ".........",
            "........."
        },
        {
            "....#....",
            "...#.#...",
            ".##...##.",
            "#.......#",
            "#.......#",
            ".#.....#.",
            ".#.....#.",
            "..#...#..",
            "..#####.."
        },
        {
            ".#######.",
            ".#..#..#.",
            "....#....",
            "....#....",
            "....#....",
            "....#....",
            "....#....",
            "...###...",
            "........."
        },
        {
            ".........",
            "#########",
            "##..#...#",
            "##.#....#",
            "##..#...#",
            "##.#....#",
            "##..#...#",
            "#########",
            "........."
        },
        {
            "....#....",
            "...###...",
            "...###...",
            "..#####..",
            ".#######.",
            ".##.####.",
            ".###.###.",
            "..#####..",
            "...###..."
        },
        {
            "....#....",
            ".#.....#.",
            "...###...",
            "..#...#..",
            "#.#...#.#",
            "..#...#..",
            "...###...",
            ".#.....#.",
            "....#...."
        },
        {
            "....#....",
            "#.......#",
            "##..#..##",
            "#.#...#.#",
            "#..###..#",
            "#.#...#.#",
            "##..#..##",
            "#.......#",
            "....#...."
        },
        {
            "..#......",
            "..#......",
            "########.",
            "..#....#.",
            "..#....#.",
            "..#....#.",
            "..#....#.",
            "..#######",
            ".......#."
        },
        {
            "#########",
            "#########",
            "##.....##",
            "##.....##",
            "##.....##",
            "##.....##",
            "##.....##",
            "#########",
            "#########"
        },
        {
            "#########",
            "#.......#",
            "#.#####.#",
            "#.#...#.#",
            "#.#...#.#",
            "#.#...#.#",
            "#.#####.#",
            "#.......#",
            "#########"
        },
        {
            "...####..",
            "..#....#.",
            ".#......#",
            ".#......#",
            ".#.####.#",
            ".#......#",
            "..#....#.",
            "...####.#",
            "........#"
        },
        {
            "...####..",
            "..#....#.",
            ".#...#..#",
            ".#...#..#",
            ".#.####.#",
            ".#...#..#",
            "..#....#.",
            "...####.#",
            "........#"
        },
        {
            ".#.....#.",
            ".#.....#.",
            ".#.....#.",
            ".#.#.#.#.",
            "###...###",
            ".#.#.#.#.",
            ".#.....#.",
            ".#.....#.",
            ".#.....#."
        },
        {
            ".........",
            "#########",
            "....#....",
            "...###...",
            ".........",
            "...###...",
            "....#....",
            "#########",
            "........."
        },
        {
            "####.####",
            "#.......#",
            "#.......#",
            "#.......#",
            ".........",
            "#.......#",
            "#.......#",
            "#.......#",
            "####.####"
        },
        {
            ".........",
            ".........",
            ".........",
            ".........",
            ".#######.",
            ".........",
            ".........",
            ".........",
            "........."
        },
        {
            ".........",
            ".........",
            ".........",
            ".........",
            ".........",
            ".........",
            ".........",
            ".........",
            "........."
        },
        {
            ".........",
            "....#....",
            "....#....",
            "....#....",
            ".#######.",
            "....#....",
            "....#....",
            "....#....",
            "........."
        },
        {
            ".........",
            "...######",
            "..#.....#",
            ".#..#.#.#",
            "#....#..#",
            ".#..#.#.#",
            "..#.....#",
            "...######",
            "........."
        },
        {
            ".........",
            ".#.....#.",
            "..#...#..",
            "...#.#...",
            "....#....",
            "...#.#...",
            "..#...#..",
            ".#.....#.",
            "........."
        },
        {
            ".........",
            "........#",
            ".......#.",
            "......#..",
            "#....#...",
            ".#..#....",
            "..##.....",
            "...#.....",
            "........."
        },
        {
            ".....###.",
            "....####.",
            "...#.###.",
            "..#.#..#.",
            ".#...#...",
            "#...#....",
            "#..#.....",
            "###......",
            "#........"
        },
        {
            "...###...",
            ".##...##.",
            ".#.###.#.",
            "#.#...#.#",
            "#.#.#.#.#",
            "#.#.#.#.#",
            "#.#.#.#.#",
            ".........",
            "........."
        },
        {
            "..#......",
            "..#...#..",
            "#####.#..",
            "..#..###.",
            "..#...#..",
            "....#....",
            "...###...",
            "....#....",
            "........."
        },
        {".##...##.","####.####","#########","#########",".#######.","..#####..","...###...","....#....","........."},
        {"....#....","....#....","...###...","..#####..","#########","..#####..","...###...","....#....","....#...."},
        {"...###...",".#.###.#.","..#####..","####.####","###...###","####.####","..#####..",".#.###.#.","...###..."},
        {"..#......",".##......","########.","#########",".##....##","..#....##",".......##",".....###.","........."},
        {"......#..","......##.",".########","#########","##....##.","##....#..","##.......",".###.....","........."},
        {"...###...",".#######.",".........",".#.....#.",".#.#.#.#.",".#.#.#.#.",".#.#.#.#.",".#.....#.","..#####.."}
    };

    int ink[3] = {84,51,75};

    int hover = -1;

    int bx[37];
    int by[37];

    int slot = 0;

    while (slot < 37){

        bx[slot] = 1 + slot * 29;
        by[slot] = 12;

        if (slot >= 22){

            bx[slot] = 20 + (slot-22) * 41;
            by[slot] = 652;
        }

        if (slot >= 25){

            bx[slot] = 762 + (slot-25) * 41;
        }

        if (slot >= 28){

            bx[slot] = 1 + (slot-6) * 29;
            by[slot] = 12;
        }

        slot++;
    }

    int rainbowIndex = 2;
    int moves = 0;

    int chosenColour = 0;
    int activeColour[3] = {0,0,0};

    int rad = 2;
    int number = 0;

    int previousX = -1;
    int previousY = -1;

    bool drawing = false;
    bool erasing = false;
    bool typing = false;

    char tool = 'B';

    int firstX = -1;
    int firstY = -1;

    int secondX = -1;
    int secondY = -1;

    int y = 0;

    while (y < screen.H){

        int x = 0;

        while (x < screen.W){

            screen.pic[y][x][0] = 255;
            screen.pic[y][x][1] = 245;
            screen.pic[y][x][2] = 200;

            if (y < 60 || y >= 640){

                screen.pic[y][x][1] = 220;
                screen.pic[y][x][2] = 235;
            }

            if (x < canvas.W && y < canvas.H){

                canvas.pic[y][x][0] = 255;
                canvas.pic[y][x][1] = 255;
                canvas.pic[y][x][2] = 255;
            }

            x++;
        }

        y++;
    }

    original = canvas;

    cout << "H eyedropper, J rainbow brush, 1 pastel filter" << endl;
    cout << "I import image.bmp" << endl;
    cout << "B brush, E eraser, N radius 0-12" << endl;
    cout << "G grey, R red, T tint" << endl;
    cout << "D rectangle, Y triangle, C circle, A arc, L line" << endl;
    cout << "M mirror, O border, F frame" << endl;
    cout << "K crop, S half, U double" << endl;
    cout << "X halve width, V halve height, Z fit canvas" << endl;
    cout << "W text, P polygon, Backspace undo last entry" << endl;
    cout << "Enter apply, Esc cancel, Q quit" << endl;

    while (true){

        int shown = rad;

        if (typing){
            shown = number;
        }

        char active = tool;

        if (erasing){
            active = 'E';
        }

        if (typing){
            active = 'N';
        }

        int hint = 1;

        int i = 0;

        while (i < 37){

            bool selected = shortcuts[i] == active;

            if (selected){
                hint = i;
            }

            y = 0;

            while (y < 36){

                int x = 0;

                while (x < 27){

                    int r = 255;
                    int g = 250;
                    int b = 246;

                    if (selected || hover == i){

                        g = 241;
                        b = 174;

                        if (selected){

                            g = 164;
                            b = 199;
                        }
                    }

                    if (i == 23 && shown > 12){

                        g = 100;
                    }

                    if (x >= 4 && x < 22 &&
                        y >= 9 && y < 27 &&
                        icons[i][(y-9)/2][(x-4)/2] == '#'){

                        r = 84;
                        g = 51;
                        b = 75;

                        if (i == 11 || i == 26){

                            r = 213;
                        }

                        if (i == 27){

                            g = 140;
                        }
                    }

                    if (x < 2 || x >= 25 ||
                        y < 2 || y >= 34){

                        if (selected || hover == i){

                            r = 146;
                            g = 78;
                            b = 108;
                        }
                    }

                    screen.pic[by[i]+y][bx[i]+x][0] = r;
                    screen.pic[by[i]+y][bx[i]+x][1] = g;
                    screen.pic[by[i]+y][bx[i]+x][2] = b;

                    x++;
                }

                y++;
            }

            i++;
        }

        int digitX = 74;

        if (shown >= 10){

            text(screen, 68, 665, '0'+shown/10, ink, 2);

            digitX = 80;
        }

        text(screen, digitX, 665, '0'+shown%10, ink, 2);

        y = 60;

        while (y < 85){

            int x = 0;

            while (x < 900){

                screen.pic[y][x][0] = 255;
                screen.pic[y][x][1] = 245;
                screen.pic[y][x][2] = 200;

                x++;
            }

            y++;
        }

        if (hover >= 0){

            hint = hover;
        }

        i = 0;

        while (hints[hint][i] != 0){

            text(screen, 25+i*12, 68,
                 hints[hint][i], ink, 2);

            i++;
        }

        y = -12;

        while (y <= 12){

            int x = -12;

            while (x <= 12){

                int c = 0;

                while (c < 3){

                    int value = 240;

                    if (x >= -rad && x <= rad &&
                        y >= -rad && y <= rad){

                        value = activeColour[c];

                        if (tool == 'J'){

                            value = colours[rainbowIndex][c];
                        }

                        if (erasing){

                            value = 255;
                        }
                    }

                    screen.pic[72+y][860+x][c] = value;

                    c++;
                }

                x++;
            }

            y++;
        }

        i = 0;

        while (i < 12){

            int startX = 155 + i * 50;

            y = 0;

            while (y < 36){

                int x = 0;

                while (x < 36){

                    int c = 0;

                    while (c < 3){

                        screen.pic[652+y][startX+x][c] =
                            colours[i][c];

                        c++;
                    }

                    if (i == chosenColour &&
                        (x < 3 || x >= 33 ||
                         y < 3 || y >= 33)){

                        screen.pic[652+y][startX+x][0] = 90;
                        screen.pic[652+y][startX+x][1] = 65;
                        screen.pic[652+y][startX+x][2] = 80;
                    }

                    x++;
                }

                y++;
            }

            i++;
        }

        int leftEdge = (screen.W - canvas.W) / 2;
        int topEdge = (screen.H - canvas.H) / 2;

        y = 0;

        while (y < 530){

            int x = 0;

            while (x < 850){

                screen.pic[y+85][x+25][0] = 255;
                screen.pic[y+85][x+25][1] = 245;
                screen.pic[y+85][x+25][2] = 200;

                x++;
            }

            y++;
        }

        y = 0;

        while (y < canvas.H){

            int x = 0;

            while (x < canvas.W){

                int c = 0;

                while (c < 3){

                    screen.pic[y+topEdge][x+leftEdge][c] =
                        canvas.pic[y][x][c];

                    c++;
                }

                x++;
            }

            y++;
        }

        if (!display(screen, 60)){

            break;
        }

        Position pos = get_mouse_pos();

        bool click = is_mouse_left_pressed();

        int mouseX = pos.x - leftEdge;
        int mouseY = pos.y - topEdge;

        bool inside = mouseX >= 0 && mouseX < canvas.W &&
                      mouseY >= 0 && mouseY < canvas.H;

        hover = -1;

        char pressed = 0;
        char action = 0;

        i = 0;

        while (i < 37){

            if (pos.x >= bx[i] && pos.x < bx[i]+27 &&
                pos.y >= by[i] && pos.y < by[i]+36){

                hover = i;

                if (click){

                    pressed = shortcuts[i];
                }
            }

            if ((i < 22 || i >= 28) &&
                is_key_pressed(shortcuts[i])){

                action = shortcuts[i];
            }

            i++;
        }

        if (is_key_pressed('N')) action = 'N';
        if (is_key_pressed('Q')) action = 'Q';
        if (is_key_pressed(256)) action = '!';
        if (is_key_pressed(257)) action = '=';
        if (is_key_pressed(259)) action = '<';

        if (pressed != 0){

            action = pressed;

            click = false;
            drawing = false;

            if (pressed != '!' &&
                pressed != '=' &&
                pressed != '<'){

                if (tool == 'W' || tool == 'P'){

                    continue;
                }

                typing = false;
            }
        }

        if (!typing && tool != 'W' && tool != 'P' &&
            (action == 'W' || action == 'P')){

            resized = canvas;

            drawing = false;
            erasing = false;

            firstX = -1;
            count = 0;

            if (action == 'W'){

                tool = 'W';

                cout << "Click to place text, type, then Enter." << endl;
            }

            else{

                tool = 'P';

                cout << "Click 3 to 30 corners, then Enter." << endl;
            }

            continue;
        }

        if (tool == 'W' || tool == 'P'){

            if (action == '!'){

                canvas = resized;

                tool = 'B';

                continue;
            }

            if (action == '='){

                if (tool == 'P' && count < 3){

                    cout << "Choose at least 3 corners." << endl;
                }

                else{

                    if (count > 0) remember(resized);
                    tool = 'B';
                }

                continue;
            }

            bool changed = false;

            if (action == '<' && count > 0){

                count--;

                changed = true;
            }

            if (tool == 'P'){

                if (click && inside && count < 30){

                    xs[count] = mouseX;
                    ys[count] = mouseY;

                    count++;

                    changed = true;
                }

                if (changed){

                    canvas = resized;

                    if (count == 1){

                        line(xs[0], ys[0], xs[0], ys[0],
                             activeColour, rad);
                    }

                    shape(xs, ys, count, activeColour, rad);
                }
            }

            else{

                int size = rad + 1;

                if (click && inside){

                    firstX = mouseX;
                    firstY = mouseY;

                    changed = true;
                }

                if (firstX >= 0){

                    int k = 32;

                    while (k <= 'Z'){

                        if ((k == 32 ||
                            (k >= '0' && k <= '9') ||
                            k >= 'A') &&
                            is_key_pressed(k) &&
                            count < 150 &&
                            firstX + (count*6+5)*size <= canvas.W &&
                            firstY + 5*size <= canvas.H){

                            word[count] = k;

                            count++;

                            changed = true;
                        }

                        k++;
                    }

                    if (changed){

                        canvas = resized;

                        int j = 0;

                        while (j < count){

                            text(canvas, firstX+j*6*size,
                                 firstY, word[j],
                                 activeColour, size);

                            j++;
                        }
                    }
                }
            }

            continue;
        }

        if (action == 'Q'){

            close_display();

            break;
        }

        if (!typing && (action == '5' || action == '6' || action == '7')){
            drawing = false;
            erasing = false;
            tool = 'B';
            previousX = -1;
            firstX = -1;
            secondX = -1;

            if (action == '7'){
                remember(canvas);
                canvas.W = 850;
                canvas.H = 530;
                int row = 0;
                while (row < canvas.H){
                    int col = 0;
                    while (col < canvas.W){
                        canvas.pic[row][col][0] = 255;
                        canvas.pic[row][col][1] = 255;
                        canvas.pic[row][col][2] = 255;
                        col++;
                    }
                    row++;
                }
                original = canvas;
            }
            else if (action == '5' && current > 0){
                saved[current] = canvas;
                backgrounds[current] = original;
                current--;
                canvas = saved[current];
                original = backgrounds[current];
            }
            else if (action == '6' && current < latest){
                current++;
                canvas = saved[current];
                original = backgrounds[current];
            }
            continue;
        }

        if (!typing && action == 'I'){

            if (loadBMP()){

                cout << "Loaded image.bmp" << endl;

                tool = 'B';

                erasing = false;
                drawing = false;

                previousX = -1;
            }

            else{

                cout << "Unable to load image.bmp" << endl;
                cout << "Use a 24-bit BMP up to 1000 x 1000." << endl;
            }

            continue;
        }

        if (action == 'B' || action == 'E'){

            typing = false;

            erasing = action == 'E';

            tool = 'B';

            drawing = false;
        }

        if (action == '-' && rad > 0){

            rad--;
        }

        if (action == '+' && rad < 12){

            rad++;
        }

        if (action == 'N'){

            typing = true;
            drawing = false;

            number = 0;
        }

        if (typing){

            number = read_number(number);

            if (pressed == '<'){

                number = number / 10;
            }

            if (action == '!'){

                typing = false;
            }

            if (action == '=' && number <= 12){

                rad = number;

                typing = false;
            }

            continue;
        }

        if (action == '1'){

            remember(canvas);
            pastel(canvas);
            pastel(original);

            drawing = false;

            continue;
        }

        if (action == 'H' || action == 'J' || (action >= '2' && action <= '4')){

            tool = action;
            previousX = -1;

            drawing = false;
            erasing = false;

            moves = 0;
            rainbowIndex = 2;

            firstX = -1;

            continue;
        }

        if (action == 'G'){

            remember(canvas);
            grey(canvas);
            grey(original);

            drawing = false;
        }

        if (action == 'R'){

            remember(canvas);
            red(canvas);
            red(original);

            drawing = false;
        }

        if (action == 'T'){

            if (tool == 'J' || tool == 'H'){

                tool = 'B';
            }

            tint(activeColour);

            erasing = false;
            drawing = false;
        }

        if (action == 'M' ||
            action == 'O' ||
            action == 'F'){

            remember(canvas);
            if (action == 'M'){

                mirror(canvas);
                mirror(original);
            }

            else if (action == 'O'){

                border(activeColour, rad+1);
            }

            else{

                frame(activeColour, rad+1);
            }

            drawing = false;

            tool = 'B';

            continue;
        }

        if (action == 'S' ||
            action == 'U' ||
            action == 'X' ||
            action == 'V' ||
            action == 'Z'){

            remember(canvas);
            if (action == 'S'){

                scale(50);
            }

            else if (action == 'U'){

                scale(200);
            }

            else{

                int newW = 850;
                int newH = 530;

                if (action == 'X'){

                    newW = canvas.W / 2;
                    newH = canvas.H;
                }

                else if (action == 'V'){

                    newW = canvas.W;
                    newH = canvas.H / 2;
                }

                stretch(canvas, newW, newH);

                stretch(original, newW, newH);
            }

            drawing = false;

            tool = 'B';

            continue;
        }

        char key = ' ';

        if (action == 'K'){

            key = 'K';

            cout << "Click two opposite corners to crop." << endl;
        }

        if (action == 'D') key = 'D';
        if (action == 'Y') key = 'Y';
        if (action == 'C') key = 'C';
        if (action == 'A') key = 'A';
        if (action == 'L') key = 'L';
        if (action == '!') key = 'B';

        if (key != ' '){

            tool = key;

            firstX = -1;
            secondX = -1;

            drawing = false;
            erasing = false;
        }

        if (click){

            if (inside && tool == 'H'){

                eyedropper(mouseX, mouseY, activeColour);

                chosenColour = -1;

                tool = 'B';

                drawing = false;

                previousX = -1;

                continue;
            }

            if (inside && (tool == 'B' || tool == 'J' || (tool >= '2' && tool <= '4'))){
                remember(canvas);
            }
            if (inside && tool >= '2' && tool <= '4'){
                stamp(mouseX, mouseY, icons[31 + (tool - '2')], activeColour, rad);
                drawing = tool != '4';
                previousX = mouseX;
                previousY = mouseY;
                continue;
            }
            drawing = inside && (tool == 'B' || tool == 'J');

            if (inside && tool != 'B' && tool != 'J'){

                if (firstX == -1){

                    firstX = mouseX;
                    firstY = mouseY;
                }

                else if (tool == 'Y' && secondX == -1){

                    secondX = mouseX;
                    secondY = mouseY;
                }

                else{

                    remember(canvas);
                    if (tool == 'K'){

                        tool = 'B';

                        crop(canvas, firstX, firstY,
                             mouseX, mouseY);

                        crop(original, firstX, firstY,
                             mouseX, mouseY);

                        continue;
                    }

                    if (tool == 'Y'){

                        triangle(firstX, firstY,
                                 secondX, secondY,
                                 mouseX, mouseY,
                                 activeColour, rad);
                    }

                    if (tool == 'D'){

                        rectangle(firstX, firstY,
                                  mouseX, mouseY,
                                  activeColour, rad);
                    }

                    if (tool == 'L'){

                        line(firstX, firstY,
                             mouseX, mouseY,
                             activeColour, rad);
                    }

                    if (tool == 'C'){

                        circle(firstX, firstY,
                               mouseX, mouseY,
                               activeColour, rad, false);
                    }

                    if (tool == 'A'){

                        arc(firstX, firstY,
                            mouseX, mouseY,
                            activeColour, rad);
                    }

                    tool = 'B';
                }
            }

            previousX = -1;

            i = 0;

            while (i < 12){

                int left = 155 + i * 50;

                if (pos.x >= left && pos.x < left + 36 &&
                    pos.y >= 652 && pos.y < 688){

                    if (tool == 'H' || tool == 'J'){

                        tool = 'B';
                    }

                    chosenColour = i;

                    activeColour[0] = colours[i][0];
                    activeColour[1] = colours[i][1];
                    activeColour[2] = colours[i][2];

                    erasing = false;
                }

                i++;
            }
        }

        if (!is_mouse_left_down()){

            drawing = false;
        }

        if (drawing && inside && (tool == '2' || tool == '3')){
            int dx = mouseX - previousX;
            int dy = mouseY - previousY;
            int gap = 10 * (2 + rad / 2);
            if (previousX == -1 || dx * dx + dy * dy >= gap * gap){
                stamp(mouseX, mouseY, icons[31 + (tool - '2')], activeColour, rad);
                previousX = mouseX;
                previousY = mouseY;
            }
            continue;
        }

        if (drawing && inside){

            if (previousX == -1){

                previousX = mouseX;
                previousY = mouseY;
            }

            if (tool == 'J'){

                line(previousX, previousY,
                     mouseX, mouseY,
                     colours[rainbowIndex], rad);

                if (previousX != mouseX ||
                    previousY != mouseY){

                    moves++;

                    if (moves == 5){

                        rainbowIndex = nextColour(rainbowIndex);

                        moves = 0;
                    }
                }
            }

            else{

                line(previousX, previousY,
                     mouseX, mouseY,
                     activeColour, rad, erasing);
            }

            previousX = mouseX;
            previousY = mouseY;
        }

        else{

            previousX = -1;
        }
    }

    return 0;
}
