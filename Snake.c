// Frandi
#include <stdio.h>
#include <ncurses.h>
#include "growth.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>

//Frandi
#define GAME_SPEED_MS 100
#define BORDER '#'
#define HEAD_CHAR '@'
#define BODY_CHAR 'o'

// Frandi
#define RESULT_QUIT 0
#define RESULT_WIN 1
#define RESULT_WALL 2
#define RESULT_SELF 3

// Frandi
#define PAIR_BORDER 1
#define PAIR_HEAD   2
#define PAIR_BODY   3
#define PAIR_FOOD   4
#define PAIR_WIN    5
#define PAIR_LOSE   6

int board_top = 0;
int board_left = 0;
int foodX = 0;
int foodY = 0;

//Frandi
/* This function sets the board outline */
int setup_board(void){

    //if(LINES < BOARD_HEIGHT + 2 || COLS < BOARD_WIDTH){
        //return 0;
    //}
    board_top = (LINES - BOARD_HEIGHT) / 2;
    board_left = (COLS - BOARD_WIDTH) / 2;
    return 1;
}

// Frandi
/* This initializes the snake structure */
void init_snake(struct Snake *snake){
    int i;
    snake -> length = INITIAL_LENGTH;
    snake -> dir = RIGHT;

    for(i=0; i < snake -> length; i++){
        snake -> body[i].x = WIDTH / 2 - 1 - i;
        snake -> body[i].y = HEIGHT / 2;
    }
}

// Frandi
/* This draws the snake onto the board. We used '@@' for head and 'oo' for body */
void draw_snake(const struct Snake *snake){
    int i;

    for(i=0; i < snake -> length; i++){
        if(snake -> body[i].x < 0 || snake -> body[i].x >= WIDTH ||
           snake -> body[i].y < 0 || snake -> body[i].y >= HEIGHT){
            continue;
        }

        const char *cell = (i==0) ? "@@" : "oo";
        int pair = (i==0) ? PAIR_HEAD : PAIR_BODY;

        attron(COLOR_PAIR(pair) | A_BOLD);
        mvaddstr(board_top + 1 + snake -> body[i].y, board_left + 1 + snake -> body[i].x * CELL_W, cell);
        attroff(COLOR_PAIR(pair) | A_BOLD);
    }

}

// Frandi
/* This handles the inputs from either AWSD or arrows */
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

//Frandi
/* This helps update the snake after a food has been consumed */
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

// Frandi
/* If the head position hits a border it returns true to end game */
int hit_wall(const struct Snake *snake){
    return snake->body[0].x < 0 || snake -> body[0].x >= WIDTH ||
        snake -> body[0].y < 0 || snake -> body[0].y >= HEIGHT;
}

// Frandi
/* If the snake head touches a body part it returns true to end game */
int hit_self(const struct Snake *snake){

    for(int i=1; i<snake->length; i++){
        if(snake->body[i].x == snake->body[0].x && snake->body[i].y == snake->body[0].y){
            return 1;
        }
    }
    return 0;
}

// Frandi
/* */
void draw_border(void){
    int row, col;

    attron(COLOR_PAIR(PAIR_BORDER));

    for(col = 0; col < BOARD_WIDTH; col++){
        mvaddch(board_top, board_left + col, BORDER);
        mvaddch(board_top + BOARD_HEIGHT - 1, board_left + col, BORDER);
    }
    for(row = 0; row < BOARD_HEIGHT; row++){
        mvaddch(board_top + row, board_left, BORDER);
        mvaddch(board_top + row, board_left + BOARD_WIDTH - 1, BORDER);
    }

    attroff(COLOR_PAIR(PAIR_BORDER));

}
// Frandi
/* */
void draw_hud(const struct Snake *snake){
    mvprintw(board_top + BOARD_HEIGHT, board_left, "Length : %d / %d", snake -> length, WIN_LENGTH);
    mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "Arrows/WASD : move   q: quit ");

}

// Frandi
/* This clears the screen and */
void draw_board(const struct Snake *snake){
    erase();
    draw_border();
    draw_snake(snake);
    
    attron(COLOR_PAIR(PAIR_FOOD) | A_BOLD);
    mvaddstr(board_top + 1 + foodY, board_left + 1 + foodX * CELL_W, "**"); //Display the food. 
    attroff(COLOR_PAIR(PAIR_FOOD) | A_BOLD);
    draw_hud(snake);
    // mvprintw(board_top + BOARD_HEIGHT + 1, board_left, "TEST");
    refresh();

}

// Frandi
/* Initializes the screen, */
void init_game(void){
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    srand(time(NULL));

    if(has_colors()){
        start_color();
        use_default_colors();    /* lets -1 mean "the terminal's normal background" */
        init_pair(PAIR_BORDER, COLOR_CYAN,   -1);
        init_pair(PAIR_HEAD,   COLOR_YELLOW, -1);
        init_pair(PAIR_BODY,   COLOR_GREEN,  -1);
        init_pair(PAIR_FOOD,   COLOR_RED,    -1);
        init_pair(PAIR_WIN,    COLOR_GREEN,  -1);
        init_pair(PAIR_LOSE,   COLOR_RED,    -1);
    }


}

// Frandi
/* Spawns food at a random location on the board. Nothing outside */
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

// Frandi
/* This prints the current score of game and game instructions */
void print_centered(int row, const char *text){
    int col = board_left + (BOARD_WIDTH - (int)strlen(text)) / 2;
    mvprintw(row, col, "%s", text);
}

// Frandi
/* After the game either loses due to win, hit selft, or hit wall it declares what happened and show final score 
    with choice to restart or quit */
int show_end_screen(const struct Snake *snake, int result){
    char line[64];
    const char *title;
    int key, i;
    int title_pair;
    int row = board_top + HEIGHT / 2 - 1;

    if(result == RESULT_WIN){
        title = "YOU WIN!";
        title_pair = PAIR_WIN;
    } else if(result == RESULT_WALL){
        title = "GAME OVER - you hit the wall";
        title_pair = PAIR_LOSE;
    } else {
        title = "GAME OVER - you hit yourself";
        title_pair = PAIR_LOSE;
    }

    draw_board(snake);                       /* show the final frame */
    for(i = 0; i < 5; i++){                  /* blank a strip for the message */
        mvhline(row - 1 + i, board_left + 1, ' ', WIDTH * CELL_W);
    }

    snprintf(line, sizeof(line), "Final length: %d / %d", snake -> length, WIN_LENGTH);

    attron(COLOR_PAIR(title_pair) | A_BOLD);
    print_centered(row, title);
    attroff(COLOR_PAIR(title_pair) | A_BOLD);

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

// Frandi
/* This removes the call from main into its own function that sets the entire game ready to be played */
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
    return 0;
}
