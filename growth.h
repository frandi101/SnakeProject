// This file will allow snake.c and movemnt.c to share the same structure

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

void place_food(const struct Snake *snake, struct Point *food);
int ate_food(const struct Snake *snake, struct Point *food);
void grow_snake(struct Snake *snake, struct Point oldTail);
int hit_self((struct Snake *snake);
int_checkWin((struct Snake *snake);

#endif
