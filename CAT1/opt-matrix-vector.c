#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int N;
    int i, j;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int *A = NULL, *x = NULL, *y = NULL;

    if (rank == 0)
    {
        printf("Enter size N of matrix (NxN): ");
        fflush(stdout);
        scanf("%d", &N);

        A = (int *)malloc(N * N * sizeof(int));
        x = (int *)malloc(N * sizeof(int));
        y = (int *)malloc(N * sizeof(int));

        printf("Enter matrix A elements:\n");
        for (i = 0; i < N * N; i++)
            scanf("%d", &A[i]);

        printf("Enter vector x elements:\n");
        for (i = 0; i < N; i++)
            scanf("%d", &x[i]);
    }

    /* Broadcast N and vector x */
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank != 0)
        x = (int *)malloc(N * sizeof(int));

    MPI_Bcast(x, N, MPI_INT, 0, MPI_COMM_WORLD);

    int rows_per_proc = N / size;

    int *local_A = (int *)malloc(rows_per_proc * N * sizeof(int));
    int *local_y = (int *)malloc(rows_per_proc * sizeof(int));

    /* Scatter matrix rows */
    MPI_Scatter(A, rows_per_proc * N, MPI_INT,
                local_A, rows_per_proc * N, MPI_INT,
                0, MPI_COMM_WORLD);

    /* Local computation */
    for (i = 0; i < rows_per_proc; i++)
    {
        local_y[i] = 0;
        for (j = 0; j < N; j++)
            local_y[i] += local_A[i * N + j] * x[j];
    }
    printf("\nlocal_y in rank %d: [", rank);
    for(int i=0; i<N; i++){
    	printf("%d ", local_y[i]);
    }
    printf("]\n");

    /* Gather result vector */
    MPI_Gather(local_y, rows_per_proc, MPI_INT,
               y, rows_per_proc, MPI_INT,
               0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("Result vector y:\n");
        for (i = 0; i < N; i++)
            printf("%d ", y[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}

