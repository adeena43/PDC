#include<mpi.h>
#include<stdio.h>

int main(int argc, char *argv[])
{
    int rank, size;
   
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

	int data[16];
	int row[4];

	int local_sum = 0;
	int total = 0;

    if(rank == 0)
    {
        FILE *fp = fopen("mpi_numbers.txt", "r");
        for(int i = 0; i< 16; i++)
	{
		fscanf(fp, "%d", &data[i]);
	}
        fclose(fp);
    }
    MPI_Scatter(data, 4, MPI_INT, row, 4, MPI_INT, 0, MPI_COMM_WORLD);

	for(int i = 0; i<4; i++)
	{
		local_sum += row[i];
	}
    MPI_Reduce(&local_sum, &total, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if(rank == 0)
    {
        printf("Total: %d", total);
        FILE *fp = fopen("mpi_numbers.txt", "a");
        fprintf(fp, "Total sum: %d\n", total);
        fclose(fp);
    }

    MPI_Finalize();
    return 0;
}
