// Check if the player can survive for more than 25second 


#include "timer.h"

int checkWin(time_t startTime) { 
  
  if(diffTime(time(NULL), startTime) >25) {
    return 1;
  }

return 0;

}
