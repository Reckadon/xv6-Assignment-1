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
    
    // no need to test for negative and non-numeric input since atoi() will return 0 for such cases
    
    // Sleep for the specified number of seconds
    // Note: sleep() takes ticks, and there are 10 ticks per second
    printf(1, "Pausing for %d seconds...\n", seconds);
    sleep(seconds * 10);  // Convert seconds to ticks
    printf(1, "Awake!\n");
    
    exit();
}