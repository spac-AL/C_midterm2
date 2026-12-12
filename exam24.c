#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>


int main (int argc , char** argv){

    int fd = open(argv[1] , O_RDONLY);
    if(fd < 0){
        perror("FILE NOT FOUND!");
        exit(1);
    }
    unsigned char byte;
    unsigned char max_byte = 0;

    while( read(fd,&byte,1) > 0){
        if(byte >= max_byte){
            max_byte = byte;
        }
    }
    printf("the largest byte in the file is: %u\n", max_byte);


    int file_size = lseek(fd,0,SEEK_END);
    int n = atoi(argv[2]);
    if(n<=0 || n > file_size){exit(1);} //check if n is negative or bigger than the file size

    lseek(fd,n-1,SEEK_SET); //set the file at the n byte since the first byte is in index 0 the n-th byte is in n-1 spot
    int byte_read = read(fd,&byte,sizeof(byte));
    if(byte_read <= 0){
        perror("Error!");
        exit(1);
    }
    printf("the %dth byte of the file is: %u\n",n, byte);
    close(fd);
    return 0;
}
