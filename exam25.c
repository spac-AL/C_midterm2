#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc , char** argv){

    if(argc < 2){exit(1);}

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0){
        perror("FILE NOT FOUND!");
        exit(1);
    }

    unsigned char bytes[2] ;
    int bytes_read = read(fd,bytes,sizeof(bytes));

    if(bytes_read <= 0){
        perror("error reading bytes!");
        exit(1);
    }else{
        printf("the first 2 bytes are: %u %u\n", bytes[0], bytes[1]);
    }

    unsigned char byte;
    lseek(fd,1,SEEK_SET);
    unsigned char res = bytes[0];

    while( read(fd,&byte,sizeof(byte)) > 0){
        res ^= byte;
    }
    printf("the result of xor for the whole file is:%u\n",res);
    close(fd);
    return 0;
}