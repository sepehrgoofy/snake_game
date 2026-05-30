#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SNAKE_LEN 100
#define FRAME_DELAY_TICKS (CLOCKS_PER_SEC / 10)

typedef struct {
    int x;
    int y;
}position;

int main(){

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(0);
    srand((unsigned int)clock());

    int max_y , max_x;
    getmaxyx(stdscr, max_y, max_x);

    position snake[MAX_SNAKE_LEN];
    int snake_len = 3;

    int start_y = max_y / 2;
    int start_x = max_x / 2;
    for(int i = 0; i < snake_len; i++) {
        snake[i].y=start_y;
        snake[i].x=start_x - i;
    }
    int dir_y = 0;
    int dir_x = 1;

    position food;
    food.y;
    food.x;

    int spawn_invalid;
    do {
        spawn_invalid = 0;
        food.y = rand() % (max_y - 2)+ 1;
        food.x = rand() % (max_x - 2)+ 1;
        for (int i = 0; i < snake_len; i++) {
            if (food.y == snake[i].y && food.x == snake[i].x) {
                spawn_invalid = 1;
                break;
            }
        }
    }while (spawn_invalid);

    int score = 0;
    int game_over = 0;

    clock_t last_frame_time = clock();

    while (!game_over) {
        int ch;
        int last_valid_input = -1;

        while ((ch = getch()) != ERR) {
            if (ch == 'q') {
                game_over = 1;
                break;
            }
            if (ch == KEY_UP || ch == KEY_DOWN || ch == KEY_LEFT || ch == KEY_RIGHT) {
                last_valid_input = ch;
            }
        }

        if (last_valid_input != -1) {
            switch (last_valid_input) {
                case KEY_UP:
                    if (dir_y == 0){dir_y = -1 ; dir_x = 0;}
                    break;
                case KEY_DOWN:
                    if (dir_y == 0) { dir_y = 1; dir_x = 0; }
                    break;
                case KEY_LEFT:
                    if (dir_x == 0) { dir_y = 0; dir_x = -1; }
                    break;
                case KEY_RIGHT:
                    if (dir_x == 0) { dir_y = 0; dir_x = 1; }
                    break;
            }
        }
        clock_t current_time = clock();

        if (current_time - last_frame_time < FRAME_DELAY_TICKS) {
            continue;
        }
        last_frame_time = current_time;

        position new_head;
        new_head.y = snake[0].y + dir_y;
        new_head.x = snake[0].x + dir_x;

        if (new_head.x < 0) {
            new_head.x = max_x - 1;
        }else if (new_head.x >= max_x) {
            new_head.x = 0;
        }
        if (new_head.y < 1) {
            new_head.y = max_y - 1;
        }else if (new_head.y >= max_y) {
            new_head.y = 1;
        }

        for (int i = 0; i < snake_len; i++) {
            if (new_head.y == snake[i].y && new_head.x == snake[i].x) {
                game_over = 1;
                break;
            }
        }

        if (new_head.y == food.y && new_head.x == food.x) {
            score += 10;
            if (snake_len < MAX_SNAKE_LEN) {
                snake_len++;
            }
            do {
                spawn_invalid = 0;
                food.y = rand() % (max_y - 2)+ 1;
                food.x = rand() % (max_x - 2)+ 1;
                for (int i = 0 ; i < snake_len; i++) {
                    if (food.y == snake[i].y && food.x == snake[i].x) {
                        spawn_invalid = 1;
                        break;
                    }
                }
            }while (spawn_invalid);
        }

        for (int i = snake_len - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
        snake[0] = new_head;

        clear();

        mvaddch(food.y , food.x , '@');

        for (int i = 1 ; i < snake_len; i++) {
            mvaddch(snake[i].y , snake[i].x , 'o');
        }
        mvaddch(snake[0].y , snake[0].x , 'O');

        mvprintw(0,0,"Score: %d | press 'q' to quit",score);

        refresh();
    }
    clear();
    mvprintw(max_y / 2 , (max_x / 2)-5 , "GAME OVER!");
    mvprintw((max_y / 2)+1 , (max_x / 2)-7 , "Final Score: %d" , score);
    refresh();

    timeout(-1);
    getch();
    endwin();
    return 0;
}