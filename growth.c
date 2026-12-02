//Snake growth 

#include "growth.h"

void grow_snake(struct Snake *snake, struct Point oldTail) {
  if (snake->length < MAX_LEN) {
    snake->body[snake->length] = oldTail;
    snake->length++;
  }

}

int check_win(const struct Snake *snake) {
  if (snake->length >= WIN_LENGTH) {
    return 1;
  }
return 0;
}
