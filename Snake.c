#include <stdio.h>
#include <ncurses.h>

#define WIDTH 55
#define HEIGHT 22

#define BOARD_WIDTH (WIDTH + 2)
#define BOARD_HEIGHT (HEIGHT + 2)

#define BORDER '#'

int board_top = 0;
int board_left = 0;

int setup_board(void){

    //if(LINES < BOARD_HEIGHT + 2 || COLS < BOARD_WIDTH){
        //return 0;
    //}
    board_top = (LINES - BOARD_HEIGHT) / 2;
    board_left = (COLS - BOARD_WIDTH) / 2;
    return 1;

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

void draw_board(void){
    erase();
    draw_border();
    mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "TEST");
    refresh();

}



int main (){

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
    draw_board();
    getch();

    endwin();
    return 0;
}