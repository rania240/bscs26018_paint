// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture canvas;
Picture screen;

void line(int x1, int y1, int x2, int y2, int colour[], int rad){

    int changeX = x2 - x1;
    int changeY = y2 - y1;

    int distanceX = changeX;
    int distanceY = changeY;

    if (distanceX < 0){
        distanceX = -distanceX;
    }

    if (distanceY < 0){
        distanceY = -distanceY;
    }

    int steps = distanceX;

    if (distanceY > distanceX){
        steps = distanceY;
    }

    if (steps == 0){
        steps = 1;
    }

    int i = 0;

    while (i <= steps){

        int x = x1 + changeX * i / steps;
        int y = y1 + changeY * i / steps;

        int dy = -rad;

        while (dy <= rad){
            int dx = -rad;

            while (dx <= rad){

                int px = x + dx;
                int py = y + dy;

                if (px >= 0 && px < canvas.W &&
                    py >= 0 && py < canvas.H){

                    canvas.pic[py][px][0] = colour[0];
                    canvas.pic[py][px][1] = colour[1];
                    canvas.pic[py][px][2] = colour[2];
                }

                dx++;
            }

            dy++;
        }

        i++;
    }
}

int main(){

    screen.W = 900;
    screen.H = 700;
    canvas.W = 850;
    canvas.H = 530;

    int colours[12][3] = {
        {0, 0, 0},         // Black
        {255, 255, 255},   // White
        {230, 70, 80},     // Red
        {255, 155, 80},    // Orange
        {255, 220, 70},    // Yellow
        {80, 180, 110},    // Green
        {70, 130, 230},    // Blue
        {155, 100, 210},   // Purple
        {255, 155, 195},   // Pink
        {195, 170, 245},   // Lavender
        {150, 230, 190},   // Mint
        {145, 215, 245}    // Sky blue
    };

    int chosenColour = 0;
    bool drawing = false;

    int previousX = -1;
    int previousY = -1;
    int rad = 2;

    int y = 0;

    while (y < screen.H){
        int x = 0;

        while (x < screen.W){

            if (y < 60 || y >= 640){
                screen.pic[y][x][0] = 255;
                screen.pic[y][x][1] = 220;
                screen.pic[y][x][2] = 235;
            }

            else{
                screen.pic[y][x][0] = 255;
                screen.pic[y][x][1] = 245;
                screen.pic[y][x][2] = 200;
            }

            x++;
        }

        y++;
    }

    y = 0;

    while (y < canvas.H){
        int x = 0;

        while (x < canvas.W){

            canvas.pic[y][x][0] = 255;
            canvas.pic[y][x][1] = 255;
            canvas.pic[y][x][2] = 255;

            x++;
        }

        y++;
    }

    while (true){

        int i = 0;

        while (i < 12){

            int startX = 155 + i * 50;
            int startY = 652;

            int py = 0;

            while (py < 36){
                int px = 0;

                while (px < 36){

                    int x = startX + px;
                    int y = startY + py;

                    if (i == chosenColour &&
                        (px < 3 || px >= 33 || py < 3 || py >= 33)){

                        screen.pic[y][x][0] = 90;
                        screen.pic[y][x][1] = 65;
                        screen.pic[y][x][2] = 80;
                    }

                    else{
                        screen.pic[y][x][0] = colours[i][0];
                        screen.pic[y][x][1] = colours[i][1];
                        screen.pic[y][x][2] = colours[i][2];
                    }

                    px++;
                }

                py++;
            }

            i++;
        }

        y = 0;

        while (y < canvas.H){
            int x = 0;

            while (x < canvas.W){

                screen.pic[y + 85][x + 25][0] = canvas.pic[y][x][0];
                screen.pic[y + 85][x + 25][1] = canvas.pic[y][x][1];
                screen.pic[y + 85][x + 25][2] = canvas.pic[y][x][2];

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

        int mouseX = pos.x - 25;
        int mouseY = pos.y - 85;

        bool inside = mouseX >= 0 && mouseX < canvas.W &&
                      mouseY >= 0 && mouseY < canvas.H;

        if (is_mouse_left_pressed()){

            drawing = inside;
            previousX = -1;

            i = 0;

            while (i < 12){

                int startX = 155 + i * 50;

                if (pos.x >= startX && pos.x < startX + 36 &&
                    pos.y >= 652 && pos.y < 688){

                    chosenColour = i;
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
                 colours[chosenColour], rad);

            previousX = mouseX;
            previousY = mouseY;
        }

        else{
            previousX = -1;
        }
    }

    return 0;
}