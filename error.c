#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>


int main(void){
    //diafaneia 9 apo to binfiles.pdf
    char *msg;
    FILE *fp;
    
    fp = fopen("test.txt", "r"); // the file dooesnt exist "r" doesnt CREATE it

    if(fp == NULL){
        msg = strerror(errno); //strerror uses the error code(an integer in a table) to get the message
        fprintf(stderr, "Egine lathos (%d): [%s]", errno, msg);
        exit(errno); // terminate the program returning the exit code from the error
    }

    // Since the file doesnt exist the error will be "NO such file or directory"
    // this error it has exit code 2 and with that strerror gets the msg that we print below.
    // Keep in mind each error has its own exit code (int) that differentiates each error msg

    return 0;
}