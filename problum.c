#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct dict{
    char* key;
    char* value;
} dict;

int main(void) {
    int size;
    scanf("%d", &size);
    dict dictionary[size];

    for(int i = 0; i<size; i++){
        char input[10];
        scanf("%s", input);
        dictionary[i].key = malloc(strlen(input) + 1);
        strcpy(dictionary[i].key, input);
        scanf("%s", input);
        dictionary[i].value = malloc(strlen(input) + 1);
        strcpy(dictionary[i].value, input);
    }

    while (1){
        int bool = 0;
        char input[10];
        scanf("%s", input);
        if(strcmp("exit", input) == 0){
            break;
        }
        for(int i = 0; i<size; i++){
            if(strcmp(dictionary[i].key, input) == 0){
                printf("%s\n", dictionary[i].value);
                bool = 1;
                break;
            }
        }
        if(!bool){
            printf("No match key in dictionary\n");
        }
    }

    return 0;
}