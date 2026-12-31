#include <stdio.h>
#include <ncurses.h>
#include <string.h>

int main(void) {
    initscr();

    cbreak();
    noecho();        
    curs_set(0);


    int dir = 0; // 0 left; 1 right; 2 up; 3 down;
    int key = 0;
    int x = 0;
    int y = 0;

    int width = 20 - 1;
    int height = 10 - 1;

    timeout(250);

    while (key != 'q') {
        key = getch();
        
        switch (key) {
            case 'a': dir = 0; break;
            case 'd': dir = 1; break;
            case 'w': dir = 2; break;
            case 's': dir = 3; break;
        }

        switch (dir) {
            case 0: x--; break;
            case 1: x++; break;
            case 2: y--; break;
            case 3: y++; break;
        }

        if (y < 0) y = height;
        else if (y > height) y = 0;

        if (x < 0) x = width;
        else if (x > width) x = 0;

        erase();
        mvaddch(y, x, '#');
        refresh();
    }

    endwin();
    return 0;
}