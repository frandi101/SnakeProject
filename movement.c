// Elerd Likaj
// Snake movement and keyboard controls

#include <ncurses.h>

void changedirection(int key) {
  switch (key) {
    case KEY_UP:
    case "w":
        if (direction != DOWN)
          direction = UP;
        break;

case KEY_DOWN;
case "s":
  if (direction != UP)
    direction = DOWN;
  break;

case KEY_LEFT;
case "a": 
if (direction !=RIGHT)
  direction = LEFT;
break; 

case KEY_RIGHT: 
case "d": 
if (direction !=LEFT) 
  direction = RIGHT;
break; 
  
  }

}

void moveSnake(){
for(int i = snakeLength -1; i > 0; i--) {
    snake[i] = snakeX[i - 1];
    snake[i] = snakeY[i - 1];
//Move the snake around the board
switch (direction) {
  case UP:
    snakeY[0]--;
    break;

  case DOWN:
    snakeY[0]++;
    break;

case LEFT:
    snake[0]--;
    break;

case RIGHT:
    snakeX[0]++;
    break;

  }

}

