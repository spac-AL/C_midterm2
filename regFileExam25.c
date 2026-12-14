#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main( int argc , char** argv){

    if(argc < 3){
        exit(1);
    }

    FILE* fp = fopen(argv[1], "r");
    if(fp == NULL){
        exit(1);
    }

    char* keyword = argv[2];
    char line[100];

        
    for(int i = 0; i<2; i++){
        if(fgets(line,sizeof(char)*100,fp) != NULL){
            printf("%s", line);
        }
    }

    rewind(fp);
    int count = 0;

    while( fgets(line, sizeof(char)*100, fp) != NULL){
        if(strstr(line,keyword) != NULL){
            count++;
        }
    }

    fprintf(stdout,"%d\n", count);
    fclose(fp);


    return 0;
}