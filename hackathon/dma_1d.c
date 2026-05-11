#include<stdio.h>
#include<stdlib.h>

int main()
{
    int n;
    printf("Enter the size of the array: ");
    scanf("%d", n);

    int *arr = (int*) malloc(n*sizeof(int));

    //take einput
    free(arr);
}