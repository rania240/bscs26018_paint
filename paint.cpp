// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture canvas;
Picture screen;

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
        if (is_mouse_left_pressed()){

            Position pos = get_mouse_pos();

            drawing = false;

            int i = 0;

            while (i < 12){

                int startX = 155 + i * 50;

                if (pos.x >= startX && pos.x < startX + 36 &&
                    pos.y >= 652 && pos.y < 688){

                    chosenColour = i;
                }

                i++;
            }

            // Start drawing only inside the canvas
            if (pos.x >= 25 && pos.x < 25 + canvas.W &&
                pos.y >= 85 && pos.y < 85 + canvas.H){

                drawing = true;
            }
        }

        if (is_mouse_left_down() && drawing){

            Position pos = get_mouse_pos();

            int mouseX = pos.x - 25;
            int mouseY = pos.y - 85;

            if (mouseX >= 0 && mouseX < canvas.W &&
                mouseY >= 0 && mouseY < canvas.H){

                int dy = -2;

                while (dy <= 2){
                    int dx = -2;

                    while (dx <= 2){
                        int px = mouseX + dx;
                        int py = mouseY + dy;
                        if (px >= 0 && px < canvas.W &&
                            py >= 0 && py < canvas.H){

                            canvas.pic[py][px][0] = colours[chosenColour][0];
                            canvas.pic[py][px][1] = colours[chosenColour][1];
                            canvas.pic[py][px][2] = colours[chosenColour][2];
                        }
                         dx++;
                    }
                    dy++;
                }
            }
        }
    }

    return 0;
}