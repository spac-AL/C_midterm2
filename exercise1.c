#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char ** argv){
    if(argc < 3){exit(1);} //not enough args given!
    
    FILE* fp = fopen(argv[1], "r");
    if(fp == NULL){
        perror("file not found!");
        exit(1);
    }

    char x = argv[2][0];
    char word[10];
    int count = 0;
    while(fscanf(fp,"%9s",word) != EOF){
        printf("%s\n", word);
        if(strlen(word) <= 4){
            count++;
        }
    }

    printf("%d\n", count);

    rewind(fp);
    count = 0;

    while(fscanf(fp,"%9s", word) != EOF){
        if(strchr(word,x) != NULL){
            count++;
        }
    }
    printf("%d", count);
    return 0;
}