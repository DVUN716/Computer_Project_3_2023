#include <stdio.h>

int main() {
    
    int n = 0;
    scanf("%d", &n);

    int factorial = 1;
    int i;

    for(i = n; i>0; i--){
        factorial *= i;
    }

    printf("%d\n", factorial);
    
    return 0;
}