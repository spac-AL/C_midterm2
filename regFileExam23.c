#include <stdio.h>
#include <stdlib.h>

#define check(a,b) ( ( (a) == NULL) || ( (b) == NULL) )
// run it with this
// ./a.exe sample.txt res.txt y !

int main(int argc , char** argv){
    
    if(argc < 5){
        exit(1);
    }

    FILE* fp_in = fopen(argv[1], "r");
    FILE* fp_o  = fopen(argv[2], "w");

    if(check(fp_in,fp_o)){
        perror("FILE not opened");
        exit(1);
    }

    int count = 0;
    char a = argv[3][0];
    char b = argv[4][0];
    char buf;
    int size = 0;

    while(fscanf(fp_in,"%c",&buf) != EOF){
        if(buf == a){
            buf = b;
            count++;
        }
        fprintf(fp_o,"%c",buf);
        size++;
    }

   
    fprintf(stdout,"%d\n%d\n",count,size);


    return 0;

}