#include "types.h"
#include "stat.h"
#include "user.h"

int main(void){
    int up_time;
    up_time = uptime();
    printf(2, "Uptime: %d seconds\n", up_time/10);
    exit();
}