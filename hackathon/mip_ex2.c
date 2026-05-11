#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (argc < 2) {
        if (rank == 0)
            printf("Usage: %s <number>\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    int num = atoi(argv[1]);

    printf("Process %d received %d\n", rank, num);

    MPI_Finalize();
    return 0;
}
