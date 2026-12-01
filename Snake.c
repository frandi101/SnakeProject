#include <stdio.h>
#include <ncurses.h>
#include "growth.h"
#include <stdlib.h>
#include <time.h>


#define WIDTH 55
#define HEIGHT 22
#define INITIAL_LENGTH 3
#define MAX_LEN (WIDTH * HEIGHT)
#define GAME_SPEED_MS 100

#define BOARD_WIDTH (WIDTH + 2)
#define BOARD_HEIGHT (HEIGHT + 2)

#define BORDER '#'
#define HEAD_CHAR '@'
#define BODY_CHAR 'o'

int board_top = 0;
int board_left = 0;
int foodX = 13;
int foodY = 7;

// struct Point {
//     int x, y;
// };

// enum Direction{ UP, DOWN, LEFT, RIGHT };

// struct Snake {
//     struct Point body[MAX_LEN];
//     int length;
//     enum Direction dir;
// };

int setup_board(void){

    //if(LINES < BOARD_HEIGHT + 2 || COLS < BOARD_WIDTH){
        //return 0;
    //}
    board_top = (LINES - BOARD_HEIGHT) / 2;
    board_left = (COLS - BOARD_WIDTH) / 2;
    return 1;
}

void init_snake(struct Snake *snake){
    int i;
    snake -> length = INITIAL_LENGTH;
    snake -> dir = RIGHT;

    for(i=0; i < snake -> length; i++){
        snake -> body[i].x = WIDTH / 2 - 1 - i;
        snake -> body[i].y = HEIGHT / 2;
    }
}

void draw_snake(const struct Snake *snake){
    int i;

    for(i=0; i < snake -> length; i++){
        char ch = (i==0) ? HEAD_CHAR : BODY_CHAR;
        mvaddch(board_top + 1 + snake -> body[i].y, board_left + 1 +
        snake -> body[i].x, ch);
    }

}

int handle_input(struct Snake *snake){
    int k = getch();
    flushinp();

    switch(k){
        case KEY_UP:
        case 'w':
            if(snake -> dir != DOWN) snake -> dir = UP;
            break;
        case KEY_DOWN:
        case 's':
            if(snake -> dir != UP) snake -> dir = DOWN;
            break;
        case KEY_LEFT:
        case 'a':
            if(snake -> dir != RIGHT) snake -> dir = LEFT;
            break;
        case KEY_RIGHT:
        case 'd':
            if(snake -> dir != LEFT) snake -> dir = RIGHT;
            break;
        case 'q':
            return 0;
    }
    return 1;
}

void update_snake(struct Snake *snake){

    for(int i = snake -> length - 1; i > 0; i--){
        snake -> body[i] = snake -> body[i-1];
    }
    switch(snake -> dir){
        case UP : snake -> body[0].y--; break;
        case DOWN : snake -> body[0].y++; break;
        case LEFT : snake -> body[0].x--; break;
        case RIGHT : snake -> body[0].x++; break;
    }
}

int hit_wall(const struct Snake *snake){
    return snake->body[0].x < 0 || snake -> body[0].x >= WIDTH ||
        snake -> body[0].y < 0 || snake -> body[0].y >= HEIGHT;
}

void draw_border(void){
    int row, col;

    for(col = 0; col < BOARD_WIDTH; col++){
        mvaddch(board_top, board_left + col, BORDER);
        mvaddch(board_top + BOARD_HEIGHT - 1, board_left + col, BORDER);
    }
    for(row = 0; row < BOARD_HEIGHT; row++){
        mvaddch(board_top + row, board_left, BORDER);
        mvaddch(board_top + row, board_left + BOARD_WIDTH - 1, BORDER);
    }

}
/* This clears the screen and */
void draw_board(const struct Snake *snake){
    erase();
    draw_border();
    draw_snake(snake);
    
    mvaddch(board_top + 1 + foodY, board_left + 1 + foodX, '*'); //Display the food. 
    // mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "TEST");
    refresh();

}
/*  */
void init_game(){
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
}



int main (void){

    struct Snake snake;
    int running = 1;
    int won = 0;
    init_game == 0;

    if(!setup_board()){
        endwin();
        fprintf(stderr, "Terminal not large enough");
        return 1;
    }

    init_snake(&snake);
    srand (time(NULL));
    
    while(running){
        draw_board(&snake);
        napms(GAME_SPEED_MS);
        running = handle_input(&snake);

        struct Point oldTail = snake.body[snake.length - 1];
        
        update_snake(&snake);
        if(hit_wall(&snake)){
            running = 0;
        }
        else if (snake.body[0].x == foodX && snake.body[0].y == foodY) {

            grow_snake(&snake, oldTail);

            if(checkWin(&snake)) {
                won = 1;
                running = 0;
        }

            else {
                foodX = rand() % WIDTH;
                foodY = rand() % HEIGHT;
            }

        }
        //getch();
    }


    endwin();
        if (won) {
            printf("Congrats! You survived for 25seconds!\n");
        }
        else {
                printf("GameOver\n");
        }
    return 0;
}
