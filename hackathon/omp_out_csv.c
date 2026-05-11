#include<omp.h>
#include<stdio.h>

int main()
{
    FILE *fp = fopen("out.csv", "w");
    #pragma omp parallel
	{
        int rank = omp_get_thread_num();
        #pragma omp critical
        {
            fprintf(fp, "%d, %d\n", rank, rank*10);
        }
    }
    fclose(fp);
    return 0;
}
