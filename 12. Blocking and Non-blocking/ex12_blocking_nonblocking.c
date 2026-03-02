#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1000

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        if (rank == 0) printf("Error: Need at least 2 processes\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    int send_data[N], recv_data[N];
    MPI_Request request, requests[2];
    MPI_Status status, statuses[2];

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < N; i++) send_data[i] = i;
        printf("[rank %d] Blocking Communication - Sending data to rank 1\n", rank);
        double start = MPI_Wtime();
        MPI_Send(send_data, N, MPI_INT, 1, 0, MPI_COMM_WORLD);
        double end = MPI_Wtime();
        printf("[rank %d] Blocking Send completed in %f seconds\n", rank, end - start);
    } else if (rank == 1) {
        double start = MPI_Wtime();
        MPI_Recv(recv_data, N, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        double end = MPI_Wtime();
        printf("[rank %d] Blocking Recv completed in %f seconds, first element: %d\n", rank, end - start, recv_data[0]);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < N; i++) send_data[i] = i + 1000;
        printf("[rank %d] Non-blocking Communication - Initiating send to rank 1\n", rank);
        double start = MPI_Wtime();
        MPI_Isend(send_data, N, MPI_INT, 1, 1, MPI_COMM_WORLD, &request);
        printf("[rank %d] Non-blocking Send initiated immediately, doing other work...\n", rank);
        int work_sum = 0;
        for (int i = 0; i < 100000; i++) work_sum += i;
        MPI_Wait(&request, &status);
        double end = MPI_Wtime();
        printf("[rank %d] Non-blocking Send completed after wait in %f seconds\n", rank, end - start);
    } else if (rank == 1) {
        double start = MPI_Wtime();
        MPI_Recv(recv_data, N, MPI_INT, 0, 1, MPI_COMM_WORLD, &status);
        double end = MPI_Wtime();
        printf("[rank %d] Recv completed in %f seconds, first element: %d\n", rank, end - start, recv_data[0]);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < N; i++) send_data[i] = i + 2000;
        printf("[rank %d] Non-blocking Recv - Initiating receive from rank 1\n", rank);
        double start = MPI_Wtime();
        MPI_Irecv(recv_data, N, MPI_INT, 1, 2, MPI_COMM_WORLD, &request);
        printf("[rank %d] Non-blocking Recv initiated immediately, doing other work...\n", rank);
        int work_sum = 0;
        for (int i = 0; i < 100000; i++) work_sum += i;
        MPI_Wait(&request, &status);
        double end = MPI_Wtime();
        printf("[rank %d] Non-blocking Recv completed after wait in %f seconds, first element: %d\n", rank, end - start, recv_data[0]);
    } else if (rank == 1) {
        for (int i = 0; i < N; i++) send_data[i] = i + 2000;
        MPI_Send(send_data, N, MPI_INT, 0, 2, MPI_COMM_WORLD);
        printf("[rank %d] Send completed to rank 0\n", rank);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < N; i++) send_data[i] = i + 3000;
        printf("[rank %d] Non-blocking Send + Recv - Exchanging data with rank 1\n", rank);
        double start = MPI_Wtime();
        MPI_Irecv(recv_data, N, MPI_INT, 1, 3, MPI_COMM_WORLD, &requests[0]);
        MPI_Isend(send_data, N, MPI_INT, 1, 3, MPI_COMM_WORLD, &requests[1]);
        printf("[rank %d] Both non-blocking ops initiated, doing other work...\n", rank);
        int work_sum = 0;
        for (int i = 0; i < 100000; i++) work_sum += i;
        MPI_Waitall(2, requests, statuses);
        double end = MPI_Wtime();
        printf("[rank %d] Non-blocking Send + Recv completed in %f seconds, received: %d\n", rank, end - start, recv_data[0]);
    } else if (rank == 1) {
        for (int i = 0; i < N; i++) send_data[i] = i + 4000;
        double start = MPI_Wtime();
        MPI_Irecv(recv_data, N, MPI_INT, 0, 3, MPI_COMM_WORLD, &requests[0]);
        MPI_Isend(send_data, N, MPI_INT, 0, 3, MPI_COMM_WORLD, &requests[1]);
        printf("[rank %d] Both non-blocking ops initiated, doing other work...\n", rank);
        int work_sum = 0;
        for (int i = 0; i < 100000; i++) work_sum += i;
        MPI_Waitall(2, requests, statuses);
        double end = MPI_Wtime();
        printf("[rank %d] Non-blocking Send + Recv completed in %f seconds, received: %d\n", rank, end - start, recv_data[0]);
    }

    MPI_Finalize();
    return EXIT_SUCCESS;
}
