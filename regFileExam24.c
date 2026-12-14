#include <stdio.h>
#include <stdlib.h>


// run it with this command
// ./a.exe int.txt 3

int main(int argc , char** argv){

    if(argc < 3){exit(1);}
    int n = atoi(argv[2]);

    FILE* fp = fopen(argv[1],"r");

    if(fp == NULL){
        perror("error");
        exit(1);
    }

    int min, max, buf;
    int c = fscanf(fp,"%d",&buf);

    if(c == EOF){
        exit(1);
    }

    min = buf;
    max = buf;
    int size = 1;

    while(fscanf(fp,"%d", &buf) != EOF){
        if(buf > max){
            max = buf;
        }

        if(buf < min){
            min = buf;
        }
        size++;
    }

    printf("%d %d\n", min , max);
    
    if(n > size || n <= 0){
        perror("n is invalid!");
        exit(1);
    }

    rewind(fp);
    int i = 1;
    while(fscanf(fp,"%d", &buf) != EOF){
        if(i == n){
            printf("%d\n", buf);
            break;
        }
        i++;
    }
    fclose(fp);
    return 0;
}