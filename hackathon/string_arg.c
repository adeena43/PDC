#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Check if string argument is provided
    if (argc < 2) {
        if (rank == 0)
            printf("Usage: %s <message>\n", argv[0]);

        MPI_Finalize();
        return 1;
    }

    // String argument
    char *message = argv[1];

    printf("Process %d received string: %s\n", rank, message);

    MPI_Finalize();
    return 0;
}

