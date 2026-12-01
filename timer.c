// Check if the player can survive for more than 25second 


#include "timer.h"

int checkWin(time_t startTime) { 
  
  if (difftime(time(NULL), startTime) >= 25) {
    return 1;
  }

return 0;

}
