#include<omp.h>
#include<stdio.h>

int main()
{
    FILE *fp = fopen("data.csv", "r");
    int arr[100], n = 0,a, b,c,d;
    while(fscanf(fp, "%d,%d,%d,%d", &a, &b, &c, &d)==4){
        arr[n++] = a;
        arr[n++] = b;
        arr[n++] = c;
        arr[n++] = d;
    }

    fclose(fp);

    int sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for(int i = 0; i<n; i++)
    {
        sum+=arr[i];
    }
    printf("Total sum: %d\n", sum);

    fp = fopen("data.csv", "a");
    fprintf(fp, "Total: %d\n", sum);
    fclose(fp);
    return 0;
}
