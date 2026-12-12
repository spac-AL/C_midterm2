#include <stdio.h>
#include <unistd.h> // for open() and ect...
#include <fcntl.h> // for the flags 0_xxx


int main(void){
    /*
    Diafanies 11-23 binfiles.pdf
    Use of two versions of open the second is needed if we want to create a binary file and open it
    the second param of open holds the flags of what is the program allowed to so like WRITE or READ 
    the third param that is used only when we create the file is the permissions given 
    think of it like the instruction ls -l in the terminal
    */
    unlink("binfile"); // delete the file to illistrate each time the if statement!
    int fd = open("binfile", O_RDWR ); //this will fail at first since the binary file doesnt exist
    if(fd < 0){
        fd = open("binfile", O_CREAT | O_RDWR, 0644); //create the file and give permissions to each group
        printf("Made it here!\n");
    }
    
    if(fd < 0){
        perror("Unexpected error!\n");
        exit(1); //exit since open couldnt give a int > 0
    }

    int bf[20]; // has garbage, in the example the if will not be triggered
    int size = write(fd, bf, 20 * sizeof(int)); // write(and read) return the num of byted written(or read)
    if(size < 0){
        printf("Nothing was written\n");
    }

    close(fd);
    return 0;
}