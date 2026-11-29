#include <stdio.h>
#include <ncurses.h>

#define WIDTH 55
#define HEIGHT 22
#define INITIAL_LENGTH 3
#define MAX_LEN (WIDTH * HEIGHT) 

#define BOARD_WIDTH (WIDTH + 2)
#define BOARD_HEIGHT (HEIGHT + 2)

#define BORDER '#'
#define HEAD_CHAR '@'
#define BODY_CHAR 'o'

int board_top = 0;
int board_left = 0;

struct Point {
    int x, y;
};

enum Direction{ UP, DOWN, LEFT, RIGHT };

struct Snake {
    struct Point body[MAX_LEN];
    int length;
    enum Direction dir;
};

int setup_board(void){

    //if(LINES < BOARD_HEIGHT + 2 || COLS < BOARD_WIDTH){
        //return 0;
    //}
    board_top = (LINES - BOARD_HEIGHT) / 2;
    board_left = (COLS - BOARD_WIDTH) / 2;
  
}

void init_snake(struct Snake *snake){
    int i;
    snake -> length = INITIAL_LENGTH;
    snake -> dir = RIGHT;

    for(i=0; i < snake -> length; i++){
        snake -> body[i].x = WIDTH / 2-1;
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

void draw_board(const struct Snake *snake){
    erase();
    draw_border();
    draw_snake(snake);
    mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "TEST");
    refresh();

}


int main (void){

    struct Snake snake;
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    if(!setup_board()){
        endwin();
        fprintf(stderr, "Terminal not large enough");
        return 1;
    }
    init_snake(&snake);
    draw_board(&snake);
    getch();

    endwin();
    return 0;
}