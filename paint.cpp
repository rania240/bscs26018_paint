// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture canvas, screen;

void line(int x1, int y1, int x2, int y2, int colour[], int rad){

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

                    canvas.pic[py][px][0] = colour[0];
                    canvas.pic[py][px][1] = colour[1];
                    canvas.pic[py][px][2] = colour[2];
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

void grey(){

    int y = 0;

    while (y < canvas.H){
        int x = 0;
        while (x < canvas.W){
            int average = (canvas.pic[y][x][0] +
                           canvas.pic[y][x][1] +
                           canvas.pic[y][x][2]) / 3;

            canvas.pic[y][x][0] = average;
            canvas.pic[y][x][1] = average;
            canvas.pic[y][x][2] = average;

            x++;
        }

        y++;
    }
}

int main(){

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
    int rad = 2;
    int number = 0;

    int previousX = -1;
    int previousY = -1;

    bool drawing = false;
    bool erasing = false;
    bool typing = false;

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

    cout << "B brush, E eraser, N radius 0-12, Enter apply, Esc cancel, Q quit" << endl;

    while (true){

        int brushColour = chosenColour;

        if (erasing){
            brushColour = 1;
        }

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

                    if ((i == 0 && !erasing) ||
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

                    if (i == 5 && x >= 20-rad &&
                        x <= 20+rad && y >= 20-rad &&
                        y <= 20+rad){

                        r = colours[brushColour][0];
                        g = colours[brushColour][1];
                        b = colours[brushColour][2];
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
                        (x < 3 || x >= 33 || y < 3 || y >= 33)){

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

        y = 0;

        while (y < canvas.H){

            int x = 0;

            while (x < canvas.W){

                int c = 0;

                while (c < 3){

                    screen.pic[y+85][x+25][c] = canvas.pic[y][x][c];

                    c++;
                }

                x++;
            }

            y++;
        }

        if (!display(screen, 60)){
            break;
        }

        if (is_key_pressed('Q')){
            close_display();
            break;
        }

        Position pos = get_mouse_pos();

        bool click = is_mouse_left_pressed();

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
        }

        if (button == 1 || is_key_pressed('E')){
            erasing = true;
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
            grey();
            drawing = false;
        }

        int mouseX = pos.x - 25;
        int mouseY = pos.y - 85;

        bool inside = mouseX >= 0 && mouseX < canvas.W &&
                      mouseY >= 0 && mouseY < canvas.H;

        if (click){

            drawing = inside;
            previousX = -1;

            i = 0;

            while (i < 12){

                int left = 155 + i * 50;

                if (pos.x >= left && pos.x < left + 36 &&
                    pos.y >= 652 && pos.y < 688){

                    chosenColour = i;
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

            line(previousX, previousY, mouseX, mouseY,
                 colours[brushColour], rad);

            previousX = mouseX;
            previousY = mouseY;
        }

        else{
            previousX = -1;
        }
    }

    return 0;
}