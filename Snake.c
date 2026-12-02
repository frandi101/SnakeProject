#include <stdio.h>
#include <ncurses.h>
#include "growth.h"
#include <stdlib.h>
#include <time.h>


#define GAME_SPEED_MS 100

#define BORDER '#'
#define HEAD_CHAR '@'
#define BODY_CHAR 'o'

int board_top = 0;
int board_left = 0;
int foodX = 0;
int foodY = 0;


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
        mvaddch(board_top + 1 + snake -> body[i].y, board_left + 1 + snake -> body[i].x, ch);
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

int hit_self(const struct Snake *snake){

    for(int i=1; i<snake->length; i++){
        if(snake->body[i].x == snake->body[0].x && snake->body[i].y == snake->body[0].y){
            return 1;
        }
    }
    return 0;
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
void init_game(void){
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    srand(time(NULL));
}

void spawn_food(const struct Snake *snake){
    int i, on_snake;

    do{
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
        on_snake = 0;
        for(i=0; i < snake -> length; i++){
            if(snake -> body[i].x == foodX && snake -> body[i].y == foodY){
                on_snake = 1;
                break;
            }
        }
    }while(on_snake);


}



int main (void){

    struct Snake snake;
    int running = 1;
    int won = 0;
    init_game();

    if(!setup_board()){
        endwin();
        fprintf(stderr, "Terminal not large enough");
        return 1;
    }

    init_snake(&snake);
    spawn_food(&snake);

    while(running){
        draw_board(&snake);
        napms(GAME_SPEED_MS);
        running = handle_input(&snake);
        struct Point old_tail = snake.body[snake.length - 1];
        update_snake(&snake);

        if(snake.body[0].x == foodX && snake.body[0].y == foodY){
            grow_snake(&snake, old_tail);
            spawn_food(&snake);
        }
        if(hit_wall(&snake) || hit_self(&snake)){
            running = 0;
        }
        if(check_win(&snake)){
            won = 1;
            running = 0;
        }
        //getch();
    }


    endwin();
    if(won){
        printf("You win!!!!! Length : %d \n", snake.length);
    }
    else{
        printf("GAME OVER !!! Length : %d \n", snake.length);
    }
    return 0;
}
