
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, N;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int *A = NULL, *x = NULL, *y = NULL;

    if (rank == 0)
    {
        printf("Enter matrix size N: ");
        scanf("%d", &N);

        if (N < size)
        {
            printf("Error: N must be >= number of processes\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        A = malloc(N * N * sizeof(int));
        x = malloc(N * sizeof(int));
        y = malloc(N * sizeof(int));

        printf("Enter matrix A:\n");
        for (int i = 0; i < N * N; i++)
            scanf("%d", &A[i]);

        printf("Enter vector x:\n");
        for (int i = 0; i < N; i++)
            scanf("%d", &x[i]);
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int rows = N / size;

    int *local_A = malloc(rows * N * sizeof(int));
    int *local_y = malloc(rows * sizeof(int));

    if (rank != 0)
        x = malloc(N * sizeof(int));

    MPI_Bcast(x, N, MPI_INT, 0, MPI_COMM_WORLD);

    MPI_Scatter(A, rows * N, MPI_INT,
                local_A, rows * N, MPI_INT,
                0, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    printf("\nProcess %d local matrix:\n", rank);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", local_A[i * N + j]);
        printf("\n");
    }
    MPI_Barrier(MPI_COMM_WORLD);

    for (int i = 0; i < rows; i++)
    {
        local_y[i] = 0;
        for (int j = 0; j < N; j++)
            local_y[i] += local_A[i * N + j] * x[j];
    }

    MPI_Gather(local_y, rows, MPI_INT,
               y, rows, MPI_INT,
               0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("\nResult vector y:\n");
        for (int i = 0; i < N; i++)
            printf("%d ", y[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}

