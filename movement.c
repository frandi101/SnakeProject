// Elerd Likaj
// Snake movement and keyboard controls

#include <ncurses.h>

void changedirection(int key) {
  switch (key) {
    case KEY_UP:
    case "w":
        if (direction != Down)
          direction = Up
        break;

case KEY_DOWN;
case "s":
  if (direction != Up)
    direction = Down;
  break;

case KEY_LEFT;
case "a": 
if (direction !=Right)
  direction = Left;
break; 

case KEY_RIGHT: 
case "d": 
if (direction !=Left) 
  direction = Right;
break; 
  
  }

}

//Move the snake around the board
switch (direction) {
  case Up;
    snakeY[0]--;
    break;

  case Down;
    snakeY[0]++;
    break;

case Left;
    snake[0]--;
    break;

