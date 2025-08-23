#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    int seconds;
    
    // Check if user provided an argument
    if(argc != 2) {
        printf(2, "Enter time length for pause.\n");
        exit();
    }

    // Check for too many arguments
    if(argc > 2){
        printf(2, "pause: too many arguments, expected 1\n");
        exit();
    }
    
    // Convert string argument to integer
    seconds = atoi(argv[1]);
    
    // Check for invalid input (negative numbers)
    if(seconds < 0) {
        printf(2, "pause: invalid time '%s'\n", argv[1]);
        exit();
    }
    
    // Sleep for the specified number of seconds
    // Note: sleep() takes ticks, and there are 10 ticks per second
    printf(1, "Pausing for %d seconds...\n", seconds);
    sleep(seconds * 10);  // Convert seconds to ticks
    printf(1, "Awake!\n");
    
    exit();
}