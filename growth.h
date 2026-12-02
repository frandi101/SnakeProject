// This file will allow snake.c and movemnt.c to share the same structure

#ifndef GROWTH_H
#define GROWTH_H

#define WIDTH 55
#define HEIGHT 22
#define INITIAL_LENGTH 3
#define MAX_LEN (WIDTH * HEIGHT)

#define BOARD_WIDTH (WIDTH + 2)
#define BOARD_HEIGHT (HEIGHT + 2)
#define WIN_LENGTH 79

struct Point {
    int x, y;
};

enum Direction {
    UP, DOWN, LEFT, RIGHT
};

struct Snake {
    struct Point body[MAX_LEN];
    int length;
    enum Direction dir;
};


void grow_snake(struct Snake *snake, struct Point oldTail);

int check_win(const struct Snake *snake);

#endif
