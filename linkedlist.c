#include <stdio.h>
#include <stdlib.h>

typedef struct linkedList {
    struct linkedList * nextNode;
    int x;
    
} linkedList;

void main() {
    int a[5] = {0,1,2,3,4};
    linkedList l1 = {.nextNode = NULL, .x = -1};
    linkedList *tempLL = &l1;

    for(int i = 0; i<5; i++){
        linkedList * newLL = (linkedList *)malloc(sizeof(linkedList));
        newLL->nextNode = NULL;
        newLL->x = i;
        tempLL-> nextNode = newLL;
        tempLL = newLL;
    }
    tempLL = &l1.nextNode;
    while(tempLL){
        printf("%d\n", tempLL->x);
        tempLL = tempLL->nextNode;
    }
}