#include <kernel/types.h>
#include <kernel/param.h>
#include <user/user.h>

//feed more than one argument 
//读取 stdin，tokenize, 作为参数喂给右边
// 例如 find '*.txt' | rm 
// rm a.txt b.txt
//MAXARG       32  // max exec arguments                    rm, ./file/a, ./file/b
//stdout(find) → pipe → stdin(xargs) → argv(rm)→ exec("rm", argv=[…])
// read >0 get n bytes; =0 EOF, <0 err

//xargs rm

void batch_submit(char *f_argv[], int cur, 
    char *prefix[], int prefix_count)
{
    
    f_argv[cur] = 0;
    if (fork() == 0) {
        exec(f_argv[0], f_argv);
        fprintf(2, "xargs: exec %s failed\n", f_argv[0]);
        exit(1);
     } else {
        wait(0);  
    }
    cur = prefix_count;
    for (int i=0; i<prefix_count; i++){
        f_argv[i]= prefix[i];
    }
    
}

//submit single command
void submit(char *f_argv[]) {
    if (fork() == 0) {
        exec(f_argv[0], f_argv);
        fprintf(2, "xargs: exec %s failed\n", f_argv[0]);
        exit(1);
     } else {
        wait(0);  
    }
}
int main (int argc, char* argv[]) {
    if (argc <2) {
        printf("usage: xargs command [args...]\n");
        exit(1);
    }

    char buff[256];
    char token[512];
    int in_token = 0; // whether construct a token in progress.
    int token_start = 0;
    int tlen = 0;
    int n;

     //先得到 ["rm"] 形式
    char* prefix_argv[MAXARG];
    int prefix_count = argc -1;
    for (int i=1; i < argc; i++) {
        prefix_argv[i-1] = argv[i];
    }
    // prefix 填写入最终提交
    char* f_argv[MAXARG];
    int cur_argv_counter = 0;
        
    for(int i = 0; i<prefix_count;i++) {
        f_argv[i] = prefix_argv[i];
        cur_argv_counter++;
    }

    //final = prefix + line 这里我们保证总大小为 size of buf 但每次大小
    //是不一定的。语义：一次 read 等于一批而不是一次 while 代表一批

    //插入 token
    while ((n = read(0, buff, sizeof(buff))) > 0) {
        for (int i = 0; i<n; i++){
            if (buff[i] == ' ' || buff[i] == '\n') {
                if(in_token == 1) {
                    token[tlen++] = '\0';
                     //本批至少一个 token
                    /*if(cur_argv_counter > prefix_count && cur_argv_counter >= MAXARG - 1) {
                        batch_submit(f_argv, cur_argv_counter, prefix_argv, prefix_count);
                    }*/
                    char *tok = &token[token_start];//newesrt token
                    //这个 argv 
                    f_argv[prefix_count] = tok;
                    //submit f_argv[0,最新的]
                    submit(f_argv);
                    in_token = 0;
                   
                }
                
            } else {
                //开启一个新的 token
                if (in_token == 0) {
                    in_token = 1;
                    token_start = tlen;
                }
                token[tlen++] = buff[i];
                
            }
        }
    }
    
    exit(0);
}