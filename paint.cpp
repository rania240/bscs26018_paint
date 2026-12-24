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

    // Creating the interface
    int y = 0;

    while (y < screen.H){
        int x = 0;

        while (x < screen.W){

            // Baby pink toolbar and palette
            if (y < 60 || y >= 640){
                screen.pic[y][x][0] = 255;
                screen.pic[y][x][1] = 220;
                screen.pic[y][x][2] = 235;
            }

            // Butter yellow background
            else{
                screen.pic[y][x][0] = 255;
                screen.pic[y][x][1] = 245;
                screen.pic[y][x][2] = 200;
            }

            x++;
        }

        y++;
    }

    // Creating white canvas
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

    // Main application loop
    while (true){

        // Displaying canvas on screen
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

        // Quit application
        if (is_key_pressed('Q')){
            close_display();
            break;
        }

        // Drawing with mouse
        if (is_mouse_left_down()){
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

                            canvas.pic[py][px][0] = 0;
                            canvas.pic[py][px][1] = 0;
                            canvas.pic[py][px][2] = 0;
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