#include <stdio.h>
#include <ncurses.h>
#include "growth.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>


#define GAME_SPEED_MS 100

#define BORDER '#'
#define HEAD_CHAR '@'
#define BODY_CHAR 'o'

#define RESULT_QUIT 0
#define RESULT_WIN 1
#define RESULT_WALL 2
#define RESULT_SELF 3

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

void draw_hud(const struct Snake *snake){
    mvprintw(board_top + BOARD_HEIGHT, board_left, "Length : %d / %d", snake -> length, WIN_LENGTH);
    mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "Arrows/WASD : move   q: quit ");

}

/* This clears the screen and */
void draw_board(const struct Snake *snake){
    erase();
    draw_border();
    draw_snake(snake);
    
    mvaddch(board_top + 1 + foodY, board_left + 1 + foodX, '*'); //Display the food. 
    draw_hud(snake);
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

void print_centered(int row, const char *text){
    int col = board_left + (BOARD_WIDTH - (int)strlen(text)) / 2;
    mvprintw(row, col, "%s", text);
}

int show_end_screen(const struct Snake *snake, int result){
    char line[64];
    const char *title;
    int key, i;
    int row = board_top + HEIGHT / 2 - 1;

    if(result == RESULT_WIN){
        title = "YOU WIN!";
    } else if(result == RESULT_WALL){
        title = "GAME OVER - you hit the wall";
    } else {
        title = "GAME OVER - you hit yourself";
    }

    draw_board(snake);                       /* show the final frame */
    for(i = 0; i < 5; i++){                  /* blank a strip for the message */
        mvhline(row - 1 + i, board_left + 1, ' ', WIDTH);
    }

    snprintf(line, sizeof(line), "Final length: %d / %d", snake -> length, WIN_LENGTH);
    print_centered(row, title);
    print_centered(row + 1, line);
    print_centered(row + 3, "R: play again   Q: quit");
    refresh();

    nodelay(stdscr, FALSE);                  /* wait for a key press */
    flushinp();                              /* ignore keys pressed mid-game */
    do{
        key = getch();
    }while(key != 'r' && key != 'R' && key != 'q' && key != 'Q');
    nodelay(stdscr, TRUE);                   /* back to non-blocking for the game */

    return (key == 'r' || key == 'R');
}

int play_game(struct Snake *snake){
    struct Point old_tail;
    init_snake(snake);
    spawn_food(snake);
    while(1){
        draw_board(snake);
        napms(GAME_SPEED_MS);
        if(!handle_input(snake)){
            return RESULT_QUIT;
        }
        old_tail = snake ->body[snake -> length -1];
        update_snake(snake);

        if(snake -> body[0].x == foodX && snake -> body[0].y ==foodY){
            grow_snake(snake, old_tail);
            spawn_food(snake);
        }
        if(hit_wall(snake)){
            return RESULT_WALL;
        }
        if(hit_self(snake)){
            return RESULT_SELF;
        }
        if(check_win(snake)){
            return RESULT_WIN;
        }
    }
}


int main (void){

    struct Snake snake;
    //int running = 1;
    //int won = 0;
    int result;
    init_game();

    if(!setup_board()){
        endwin();
        fprintf(stderr, "Terminal not large enough");
        return 1;
    }

    while(1){
        result = play_game(&snake);
        if(result == RESULT_QUIT){
            break;
        }
        if(!show_end_screen(&snake, result)){
            break;
        }
    }


    endwin();
    //if(won){
        //printf("You win!!!!! Length : %d \n", snake.length);
    //}
    //else{
        //printf("GAME OVER !!! Length : %d \n", snake.length);
    //}
    return 0;
}
