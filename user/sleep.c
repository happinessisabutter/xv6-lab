
#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage: sleep n\n");
        exit(1);
    }
    int n = atoi(argv[1]);
    // it could be 0 if input is characters
    sleep(n);
    exit(0);
}