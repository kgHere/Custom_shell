#include <stdio.h>
#include <stdlib.h>
float fact(int number);
float fact(int number){
    if(number ==1||number ==0){
        return 1;
    }
    return number * fact(number-1);
}
int main(int size, char *value[]) {
    int number;
    if (size != 2) { 
        printf("Wrong input require value to execute factorial function \n");
        return 0;
    }
    number = atoi(value[1]); 
    if (number < 0) {
        printf("Please enter non negative integer \n");
        return 0;
    }
    float f=fact(number);
    printf("Factorial of %d is %f\n", number,f);
    return 0;
}
