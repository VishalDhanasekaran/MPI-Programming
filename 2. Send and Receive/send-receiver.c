#include <mpi.h>
#include <stdio.h>
#include <string.h>
int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        char data[] = "Hi, I am from rank 0";
        MPI_Send(data, strlen(data) + 1, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
        printf("Process 0 sent message: %s\n", data);
    }
    else if (rank == 1) {
        char buffer[50];
        MPI_Recv(buffer, 50, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 1 received message: %s\n", buffer);
    }

    MPI_Finalize();
    return 0;
}
