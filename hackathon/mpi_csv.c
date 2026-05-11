#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int data[200];
    int n = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    FILE *fp;
    int a, b;

    if (rank == 0)
    {
        fp = fopen("out.csv", "r");

        while (fscanf(fp, "%d,%d", &a, &b) == 2)
        {
            data[n++] = a;
            data[n++] = b;
        }

        fclose(fp);
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int chunk = n / size;   // assuming n is divisible by size
    int local_data[200];
    int local_sum = 0, total = 0;

    MPI_Scatter(data, chunk, MPI_INT,
                local_data, chunk, MPI_INT,
                0, MPI_COMM_WORLD);

    for (int i = 0; i < chunk; i++)
    {
        local_sum += local_data[i];
    }

    MPI_Reduce(&local_sum, &total, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("CSV Total = %d\n", total);
    }

    MPI_Finalize();
    return 0;
}
