
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int data = 0;
    MPI_Request request;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2)
    {
        if (rank == 0)
            printf("Run with at least 2 processes\n");
        MPI_Finalize();
        return 0;
    }

    /* -------- BLOCKING COMMUNICATION -------- */
    if (rank == 0)
    {
        data = 100;
        printf("Blocking Send: Process 0 sending %d\n", data);
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
    }
    else if (rank == 1)
    {
        MPI_Recv(&data, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        printf("Blocking Receive: Process 1 received %d\n", data);
    }

    MPI_Barrier(MPI_COMM_WORLD);   // Synchronization

    /* -------- NON-BLOCKING COMMUNICATION -------- */
    if (rank == 0)
    {
        data = 200;
        printf("Non-Blocking Send: Process 0 sending %d\n", data);
        MPI_Isend(&data, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, &request);

        /* Do some computation while sending */
        printf("Process 0 doing computation...\n");

        MPI_Wait(&request, &status);
        printf("Non-Blocking Send completed\n");
    }
    else if (rank == 1)
    {
        MPI_Irecv(&data, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, &request);

        /* Do some computation while receiving */
        printf("Process 1 doing computation...\n");

        MPI_Wait(&request, &status);
        printf("Non-Blocking Receive: Process 1 received %d\n", data);
    }

    MPI_Finalize();
    return 0;
}

