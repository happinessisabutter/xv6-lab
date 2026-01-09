#include "kernel/types.h"
#include "user/user.h"

#define MAX_SIZE 280

void primes_filter(int) __attribute__((noreturn));

void primes_filter(int left_fd){
    int prime;
    if(read(left_fd, &prime, sizeof(int)) != sizeof(int)){
        close(left_fd);
        exit(0);
    }
    printf("prime %d\n", prime);
    int next_pipe[2];
    pipe(next_pipe);
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "fork failed\n");
        exit(1);
    }

    if (pid == 0) {
        close(left_fd);
        close(next_pipe[1]);
        primes_filter(next_pipe[0]);
    }

    if (pid > 0) {
        close(next_pipe[0]);
        int num;
        while(read(left_fd, &num, sizeof(int)) == sizeof(int)){
            if (num % prime != 0) {
                write(next_pipe[1], &num, sizeof(int));
            }
        }
        close(left_fd);
        close(next_pipe[1]);
        wait(0);
        exit(0);
    }
    exit(0);
}

//prime seives
int main(int argc, char *argv[]) {
    if (argc != 1) {
        fprintf(2, "usage: primes\n");
        exit(1);
    }

    int p[2];
    pipe(p);
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "fork failed\n");
        exit(1);
    }

    
    //child print primes and drop non-primes
    //get first (smallest) prime
    //drop multiples of that prime
    //达到并发需要两个进程 父子共享 fd.
    if (pid ==0) {
        close(p[1]);
        // pipe 是FIFO
        primes_filter(p[0]);
        
    }

    // sh
    if (pid >0) {
        close(p[0]);
        for(int i=2; i<=MAX_SIZE; i++){
            write(p[1], &i, sizeof(int));
        }

        close(p[1]);
        wait(0);
    }
    exit(0);
}