// This file will allow snake.c and movemnt.c to share the same structure
// Elerd

#ifndef GROWTH_H
#define GROWTH_H

#define WIDTH 30
#define HEIGHT 22
#define CELL_W 2
#define INITIAL_LENGTH 3
#define MAX_LEN (WIDTH * HEIGHT)

#define BOARD_WIDTH (WIDTH * CELL_W + 2)
#define BOARD_HEIGHT (HEIGHT + 2)
#define WIN_LENGTH 54

// Elerd
/* sets the structure for the snake */
struct Point {
    int x, y;
};

/* Sets declarations for the snake movement */
enum Direction {
    UP, DOWN, LEFT, RIGHT
};

// Elerd
/* This initializes the snake structure */
struct Snake {
    struct Point body[MAX_LEN];
    int length;
    enum Direction dir;
};

// Elerd
/* Sets function that will be used to increase snake size */
void grow_snake(struct Snake *snake, struct Point oldTail);

// Elerd
/* Function checks if we are at a win state */
int check_win(const struct Snake *snake);

#endif
