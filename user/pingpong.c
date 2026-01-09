#include <kernel/types.h>
#include <user/user.h>

int main() {
    int p_child[2];
    pipe(p_child);
    int p_parent[2];
    pipe(p_parent);

    //子进程会继承所有 fd 指向 i/o object
    //p_child_read
    //p_child_write
    //p_parent_read
    //p_parent_write
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "fork failed\n");
        exit(1);
    } 
    //0: read end, 1: write end
    if (pid == 0) {
        //关子读
        close(p_child[0]);
        //关父写
        close(p_parent[1]);
        //buffer 值决定读写内容
        char buf;
        if(read(p_parent[0], &buf, 1) != 1){
            fprintf(2, "child read failed\n");
            exit(1);
        }
        printf("%d: received ping\n", getpid());
        if(write(p_child[1], &buf, 1) != 1){
            fprintf(2, "child write failed\n");
            exit(1);
        }
        close(p_parent[0]);
        close(p_child[1]);
        
    } else {
        //关子写
        close(p_child[1]);
        //关父读
        close(p_parent[0]);
        char buf;
        if(write(p_parent[1], &buf, 1) != 1){
            fprintf(2, "parent write failed\n");
            exit(1);
        }
        if(read(p_child[0], &buf, 1) != 1){
            fprintf(2, "parent read failed\n");
            exit(1);
        }
        printf("%d: received pong\n", getpid());
        close(p_parent[1]);
        close(p_child[0]);
    }
    exit(0);
}