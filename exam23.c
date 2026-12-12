#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>


int main(int argc, char **argv){

    if(argc < 3){exit(1);}

    int fd = open(argv[1],O_RDWR);
    if(fd < 0){
        perror("error!");
        exit(1);
    }

    lseek(fd,23,SEEK_SET);
    unsigned char byte;
    unsigned char exch = (unsigned char) argv[2][0];

    if(read(fd,&byte,1) <= 0 ){
        perror("error reading byte");
        exit(1);
    }
    lseek(fd,-1,SEEK_CUR);

    if(write(fd,&exch,1) <= 0){
        perror("error writing file!");
        exit(1);
    }

    int file_size = lseek(fd,0,SEEK_END);
    printf("FILE size is %d bytes: ", file_size);
    close(fd);
    return 0;
}