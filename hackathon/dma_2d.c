#include<stdio.h>
#include<stdlib.h>

int main()
{
    int row = 5;
    int cols = 5;

    int **arr = (int**) malloc(row*sizeof(int*));
    for(int i = 0; i<row; i++)
    {
        arr[i] = (int*) malloc(cols*sizeof(int));
    }
    for(int i = 0; i<row; i++)
    {
        free(arr[i]);
    }

    free(arr);
}