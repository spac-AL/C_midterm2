#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#define check(a,b) ( ((a) < 0) || ((b) < 0) )

int main(int argc, char* argv[]){

    if(argc < 3){exit(1);}

    int fd1 = open(argv[1], O_RDONLY);
    int fd2 = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0755);
    if(check(fd1,fd2)){
        perror("FILE ERROR exit...");
        exit(1);
    }

    lseek(fd1,4,SEEK_SET);
    unsigned char b;
    if(read(fd1,&b, 1 ) <= 0 ){
        perror("error while reading byte");
        exit(1);
    }
    
    if(write(fd2,&b, 1 ) < 0){
        perror("error while writing file");
        exit(1);
    }

    lseek(fd1,0,SEEK_SET);
    unsigned char byte;
    int counter = 0;

    while(read(fd1,&byte,1) > 0){
        if(byte == b){
            counter++;
        }
    }

    printf("%d\n",counter);

    close(fd1);
    close(fd2);

    return 0;
}