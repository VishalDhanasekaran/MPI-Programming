
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int value, local_value, sum;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        value = 10;
        printf("Broadcast: Root sending value %d to all processes\n", value);
    }

    MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("Process %d received broadcast value %d\n", rank, value);

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0)
        value = 20;

    /* Simulated multicast: only even ranks participate */
    if (rank % 2 == 0)
    {
        MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
        printf("Process %d received multicast value %d\n", rank, value);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    local_value = rank + 1;

    MPI_Reduce(&local_value, &sum, 1, MPI_INT,
               MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
        printf("Reduce: Sum of values from all processes = %d\n", sum);

    MPI_Finalize();
    return 0;
}

