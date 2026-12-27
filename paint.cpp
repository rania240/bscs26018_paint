// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

Picture canvas, screen, resized, original;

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

void text(int x, int y, char letter, int colour[], int size){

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

                line(x+col, y+row, x+col, y+row, colour, 0);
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

    char icons[6][8][9] = {
        {
            "......##",
            ".....###",
            "....###.",
            "...###..",
            "..###...",
            ".###....",
            ".##.....",
            "##......"
        },
        {
            "....##..",
            "...####.",
            "..######",
            ".##..###",
            "##....#.",
            ".##..#..",
            "..###...",
            "...#####"
        },
        {
            "........",
            "........",
            "........",
            ".######.",
            ".######.",
            "........",
            "........",
            "........"
        },
        {
            "........",
            "........",
            "........",
            "........",
            "........",
            "........",
            "........",
            "........"
        },
        {
            "........",
            "...##...",
            "...##...",
            ".######.",
            ".######.",
            "...##...",
            "...##...",
            "........"
        },
        {
            "........",
            "........",
            "........",
            "........",
            "........",
            "........",
            "........",
            "........"
        }
    };

    char digits[10][5][4] = {
        {"###","#.#","#.#","#.#","###"},
        {".#.","##.",".#.",".#.","###"},
        {"###","..#","###","#..","###"},
        {"###","..#","###","..#","###"},
        {"#.#","#.#","###","..#","..#"},
        {"###","#..","###","..#","###"},
        {"###","#..","###","#.#","###"},
        {"###","..#","..#","..#","..#"},
        {"###","#.#","###","#.#","###"},
        {"###","#.#","###","..#","###"}
    };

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

        int i = 0;

        while (i < 6){

            int startX = 300 + i * 52;

            y = 0;

            while (y < 40){

                int x = 0;

                while (x < 40){

                    int r = 255;
                    int g = 250;
                    int b = 247;

                    if (i == 5){

                        r = 208;
                        g = 192;
                        b = 206;
                    }

                    if ((i == 0 && !erasing && tool == 'B') ||
                        (i == 1 && erasing)){

                        g = 171;
                        b = 201;
                    }

                    if (i == 3 && typing){

                        g = 236;
                        b = 145;

                        if (number > 12){

                            g = 125;
                        }
                    }

                    bool ink = false;

                    if (x >= 8 && x < 32 &&
                        y >= 8 && y < 32){

                        ink = icons[i][(y-8)/3][(x-8)/3] == '#';
                    }

                    if (i == 3 && y >= 10 && y < 30){

                        int digit = shown % 10;
                        int left = 14;

                        if (shown >= 10){

                            left = 22;

                            if (x < 20){

                                digit = shown / 10;
                                left = 6;
                            }
                        }

                        if (x >= left && x < left + 12){

                            ink = digits[digit][(y-10)/4][(x-left)/4] == '#';
                        }
                    }

                    if (ink){

                        r = 83;
                        g = 55;
                        b = 74;
                    }

                    if (i == 5 &&
                        x >= 20-rad && x <= 20+rad &&
                        y >= 20-rad && y <= 20+rad){

                        r = activeColour[0];
                        g = activeColour[1];
                        b = activeColour[2];

                        if (erasing){

                            r = 255;
                            g = 255;
                            b = 255;
                        }
                    }

                    screen.pic[y+10][startX+x][0] = r;
                    screen.pic[y+10][startX+x][1] = g;
                    screen.pic[y+10][startX+x][2] = b;

                    x++;
                }

                y++;
            }

            i++;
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

                        screen.pic[652+y][startX+x][c] = colours[i][c];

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

        if (!typing && tool != 'W' && tool != 'P' &&
            (is_key_pressed('W') || is_key_pressed('P'))){

            resized = canvas;

            drawing = false;
            erasing = false;

            firstX = -1;
            count = 0;

            if (is_key_pressed('W')){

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

            if (is_key_pressed(256)){

                canvas = resized;
                tool = 'B';

                continue;
            }

            if (is_key_pressed(257)){

                if (tool == 'P' && count < 3){

                    cout << "Choose at least 3 corners." << endl;
                }

                else{

                    tool = 'B';
                }

                continue;
            }

            bool changed = false;

            if (is_key_pressed(259) && count > 0){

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

                            text(firstX+j*6*size, firstY,
                                 word[j], activeColour, size);

                            j++;
                        }
                    }
                }
            }

            continue;
        }

        if (is_key_pressed('Q')){

            close_display();

            break;
        }

        if (!typing && is_key_pressed('I')){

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

        int button = -1;

        if (click && pos.y >= 10 && pos.y < 50){

            i = 0;

            while (i < 5){

                int left = 300 + i * 52;

                if (pos.x >= left && pos.x < left + 40){

                    button = i;
                }

                i++;
            }
        }

        if (button >= 0 || is_key_pressed('B') ||
            is_key_pressed('E')){

            typing = false;
            drawing = false;
        }

        if (button == 0 || is_key_pressed('B')){

            erasing = false;
            tool = 'B';
        }

        if (button == 1 || is_key_pressed('E')){

            erasing = true;
            tool = 'B';
        }

        if (button == 2 && rad > 0){

            rad--;
        }

        if (button == 4 && rad < 12){

            rad++;
        }

        if (button == 3 || is_key_pressed('N')){

            typing = true;
            drawing = false;

            number = 0;
        }

        if (typing){

            number = read_number(number);

            if (is_key_pressed(256)){

                typing = false;
            }

            if (is_key_pressed(257) && number <= 12){

                rad = number;
                typing = false;
            }

            continue;
        }

        if (is_key_pressed('G')){

            grey(canvas);
            grey(original);

            drawing = false;
        }

        if (is_key_pressed('R')){

            red(canvas);
            red(original);

            drawing = false;
        }

        if (is_key_pressed('T')){

            tint(activeColour);

            erasing = false;
            drawing = false;
        }

        if (is_key_pressed('M') ||
            is_key_pressed('O') ||
            is_key_pressed('F')){

            if (is_key_pressed('M')){

                mirror(canvas);
                mirror(original);
            }

            else if (is_key_pressed('O')){

                border(activeColour, rad+1);
            }

            else{

                frame(activeColour, rad+1);
            }

            drawing = false;
            tool = 'B';

            continue;
        }

        if (is_key_pressed('S') ||
            is_key_pressed('U') ||
            is_key_pressed('X') ||
            is_key_pressed('V') ||
            is_key_pressed('Z')){

            if (is_key_pressed('S')){

                scale(50);
            }

            else if (is_key_pressed('U')){

                scale(200);
            }

            else{

                int newW = 850;
                int newH = 530;

                if (is_key_pressed('X')){

                    newW = canvas.W / 2;
                    newH = canvas.H;
                }

                else if (is_key_pressed('V')){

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

        if (is_key_pressed('K')){

            key = 'K';

            cout << "Click two opposite corners to crop." << endl;
        }

        if (is_key_pressed('D')) key = 'D';
        if (is_key_pressed('Y')) key = 'Y';
        if (is_key_pressed('C')) key = 'C';
        if (is_key_pressed('A')) key = 'A';
        if (is_key_pressed('L')) key = 'L';
        if (is_key_pressed(256)) key = 'B';

        if (key != ' '){

            tool = key;

            firstX = -1;
            secondX = -1;

            drawing = false;
            erasing = false;
        }

        if (click){

            drawing = inside && tool == 'B';

            if (inside && tool != 'B'){

                if (firstX == -1){

                    firstX = mouseX;
                    firstY = mouseY;
                }

                else if (tool == 'Y' && secondX == -1){

                    secondX = mouseX;
                    secondY = mouseY;
                }

                else{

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

        if (drawing && inside){

            if (previousX == -1){

                previousX = mouseX;
                previousY = mouseY;
            }

            line(previousX, previousY,
                 mouseX, mouseY,
                 activeColour, rad, erasing);

            previousX = mouseX;
            previousY = mouseY;
        }

        else{

            previousX = -1;
        }
    }

    return 0;
}