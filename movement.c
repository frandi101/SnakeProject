// Elerd Likaj
// Snake movement and keyboard controls
/*
#include <ncurses.h>
#include "snake.h"

int handle_input(struct Snake * snake) {
  int key = getch();

  switch (key) {
    case KEY_UP:
    case 'w':
        if (snake->dir != DOWN)
            snake->dir = UP;
        break;

case KEY_DOWN:
case 's':
  if (snake->dir != UP)
      snake->dir = DOWN;
  break;

case KEY_LEFT;
case 'a': 
  if (snake->dir !=RIGHT)
      snake->dir = LEFT;
  break; 

case KEY_RIGHT: 
case 'd': 
  if (snake->dir !=LEFT) 
      snake->dir = RIGHT;
  break; 

case 'q':
  return 0;
  
  }

  return 1;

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

}*/

