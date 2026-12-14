#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define check(a,b) ( ( (a) == NULL) || ( (b) == NULL) )

int main(int argc , char* argv[]){

    if(argc < 3){exit(1);}

    FILE* fp_in = fopen(argv[1], "r");
    FILE* fp_o  = fopen(argv[2], "w");

    if(check(fp_in,fp_o)){
        perror("FILE NOT FOUND!");
        exit(1);
    }
    
    char target[100];

    for(int i = 0; i<5; i++){

        if(fscanf(fp_in,"%99s", target) != 1){
            perror("FILE has fewer than 5 words!");
            fclose(fp_in);
            fclose(fp_o);
            exit(1);
        }

        if(i == 4){
            fprintf(fp_o,"%s",target);
        }
    }

    rewind(fp_in);
    char word[100];
    int count = 0;

    while( fscanf(fp_in,"%99s", word) != EOF){
        if(strcmp(word,target) == 0){
            count++;
        }
    }
    printf("%d\n", count);

    return 0;
}