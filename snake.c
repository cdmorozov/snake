#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>


int main(void) {
    initscr();

    cbreak();
    noecho();
    curs_set(0);

    int dir = 0; // 0 left; 1 right; 2 up; 3 down;
    int key = 0;
    int x = 0;
    int y = 0;

    int height = 10;
    int width = 20;

    int now = time(NULL);
    srand(now);

    WINDOW *game = newwin(height + 2, width + 2, 2, 4);

    refresh();
    wrefresh(game);

    timeout(0);

    // first apple place
    int apple_x = rand() % width + 1;
    int apple_y = rand() % height + 1;

    int score = 0;

    while (key != 'q') {
        napms(150);

        // input
        key = getch();
        flushinp();
        
        switch (key) {
            case 'a': if (dir != 1) dir = 0; break;
            case 'd': if (dir != 0) dir = 1; break;
            case 'w': if (dir != 3) dir = 2; break;
            case 's': if (dir != 2) dir = 3; break;
        }

        switch (dir) {
            case 0: x--; break;
            case 1: x++; break;
            case 2: y--; break;
            case 3: y++; break;
        }

        if (y < 1) y = height;
        else if (y > height) y = 1;

        if (x < 1) x = width;
        else if (x > width) x = 1; 

        werase(game);
        
        // redrawn every frame
        box(game, 0, 0);
        mvwaddch(game, apple_y, apple_x, 'a');
        mvwaddch(game, y, x, '#');

        if (y == apple_y && x == apple_x) {
            apple_x = rand() % width + 1;
            apple_y = rand() % height + 1;
            
            score++;
        }

        wrefresh(game);
    }

    endwin();
    return 0;
}