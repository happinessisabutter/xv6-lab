#include <kernel/types.h>
#include <kernel/stat.h>
#include <user/user.h>
#include <kernel/fs.h>
#include <kernel/fcntl.h>

//cannot find back
void find(char *path, char *filename) {
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    
    if(stat(path, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        return;
    }

   
    for(p=path+strlen(path); p >= path && *p != '/'; p--)
      ;
      p++;
    if(strcmp(p, filename) == 0){
      printf("%s\n", path);
    }
      
    if(st.type == T_DIR){
      if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
          return;
        }

      if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
          printf("find: path too long\n");
          close(fd); 
          return;
      }
      strcpy(buf, path);
      p = buf+strlen(buf);
      *p++ = '/';

      while(read(fd, &de, sizeof(de)) == sizeof(de)){
          if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                continue;
          memmove(p, de.name, DIRSIZ);
          p[DIRSIZ] = 0;
          find(buf, filename);
      }
      close(fd);
    }
   
}

int main(int argc, char *argv[]) {
    if ( argc < 2 || argc > 3) {
        fprintf(2, "Usage: find [path] filename\n");
        exit(1);
    }

    // Implementation of find command goes here
    // find current dir
    if (argc == 2 ) {
      find(".", argv[1]);
      exit(0);
    } else {
      find(argv[1], argv[2]);
    }

    
    exit(0);

}