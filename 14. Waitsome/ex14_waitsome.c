
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int value;
    MPI_Request requests[10];
    MPI_Status statuses[10];
    int indices[10];
    int completed, i;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* All non-root processes send data to root */
    if (rank != 0)
    {
        value = rank * 10;
        MPI_Send(&value, 1, MPI_INT, 0, rank, MPI_COMM_WORLD);
    }
    else
    {
        int recv_buf[10];

        /* Root posts non-blocking receives */
        for (i = 1; i < size; i++)
        {
            MPI_Irecv(&recv_buf[i], 1, MPI_INT,
                      i, i, MPI_COMM_WORLD,
                      &requests[i - 1]);
        }

        int remaining = size - 1;

        /* Fair reception using MPI_Waitsome */
        while (remaining > 0)
        {
            MPI_Waitsome(remaining, requests,
                         &completed, indices, statuses);

            for (i = 0; i < completed; i++)
            {
                int idx = indices[i];
                printf("Root received %d from process %d\n",
                       recv_buf[idx + 1], idx + 1);

                /* Mark request as completed */
                requests[idx] = MPI_REQUEST_NULL;
                remaining--;
            }
        }
    }

    MPI_Finalize();
    return 0;
}

