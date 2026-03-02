
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N;
    int *array = NULL;


    if (rank == 0) {
        printf("Enter number of array elements: ");
        scanf("%d", &N);

        array = (int *)malloc(N * sizeof(int));

        printf("Enter %d elements:\n", N);
        for (int i = 0; i < N; i++)
            scanf("%d", &array[i]);
    }


    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int *sendcounts = (int *)malloc(size * sizeof(int));
    int *displs = (int *)malloc(size * sizeof(int));

    int base = N / size;
    int rem  = N % size;

    for (int i = 0; i < size; i++)
        sendcounts[i] = base + (i < rem ? 1 : 0);

    displs[0] = 0;
    for (int i = 1; i < size; i++)
        displs[i] = displs[i - 1] + sendcounts[i - 1];

    
    int local_n = sendcounts[rank];
    int *sub_array = (int *)malloc(local_n * sizeof(int));

    
    MPI_Scatterv(array,
                 sendcounts,
                 displs,
                 MPI_INT,
                 sub_array,
                 local_n,
                 MPI_INT,
                 0,
                 MPI_COMM_WORLD);

    // Local sum
    int local_sum = 0;
    printf("\nReceived %d elements\n", local_n);
    for (int i = 0; i < local_n; i++)
        local_sum += sub_array[i];

    printf("Rank %d local sum = %d\n", rank, local_sum);

    int *all_sums = NULL;
    if (rank == 0)
        all_sums = (int *)malloc(size * sizeof(int));

    MPI_Gather(&local_sum,
               1,
               MPI_INT,
               all_sums,
               1,
               MPI_INT,
               0,
               MPI_COMM_WORLD);

    if (rank == 0) {
        int total_sum = 0;
        for (int i = 0; i < size; i++)
            total_sum += all_sums[i];

        printf("Final Sum = %d\n", total_sum);
        free(all_sums);
    }

    free(sub_array);
    free(sendcounts);
    free(displs);
    if (rank == 0)
        free(array);

    MPI_Finalize();
    return 0;
}

