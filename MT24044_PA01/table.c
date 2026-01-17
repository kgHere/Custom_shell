#include <stdio.h>
#include <stdlib.h>
int ta(int number);
int ta(int number){
   for(int i=1;i<=10;i++){
    int ans=0;
    ans=number*i;
    printf("%d x %d = %d",number,i,ans);
    printf("\n");
   }
   return 0;
   }
int main(int size, char *value[]) {
    int number;
    if (size != 2) { 
        printf("Wrong input require value to execute table function \n");
        return 0;
    }
    number = atoi(value[1]); 
    if (number < 0) {
        printf("Please enter non negative integer \n");
        return 0;
    }
    int f;
    f=ta(number);
    printf("\n");
    return 0;
}
