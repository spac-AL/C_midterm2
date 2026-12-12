#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define check ((fpr == NULL) || (fpw == NULL))

int main(int argc, char **argv){

    if(argc < 4){exit(1);}

    FILE *fpr = fopen(argv[1], "r");
    FILE *fpw = fopen(argv[2], "w");

    if(check){
        perror("FILE not found exit...");
        exit(1);
    }

    char line[50];
    char *keyword = argv[3];
    int idx = 1;
    int matches = 0;
    while(fgets(line, sizeof(line), fpr) != NULL){
        
        if(strstr(line, keyword) != NULL){
            fprintf(fpw,"Line %d: %s", idx, line);
            matches++;
        }
        idx++;
    }
    printf("%d\n", matches);
    fclose(fpr);
    fclose(fpw);
    return 0;
}