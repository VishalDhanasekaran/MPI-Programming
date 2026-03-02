
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int n, key;
    int i;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int *arr = NULL;
    int *local_arr = NULL;

    int chunk;

    if (rank == 0)
    {
        printf("Enter number of elements: ");
        fflush(stdout);
        scanf("%d", &n);

        arr = (int *)malloc(n * sizeof(int));

        printf("Enter %d elements:\n", n);
        fflush(stdout);
        for (i = 0; i < n; i++)
            scanf("%d", &arr[i]);

        printf("Enter element to search: ");
        fflush(stdout);
        scanf("%d", &key);
    }

    /* Broadcast size and key */
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&key, 1, MPI_INT, 0, MPI_COMM_WORLD);

    chunk = n / size;

    local_arr = (int *)malloc(chunk * sizeof(int));

    /* Distribute array */
    MPI_Scatter(arr, chunk, MPI_INT,
                local_arr, chunk, MPI_INT,
                0, MPI_COMM_WORLD);

    int local_index = -1;
    int global_index = -1;

    for (i = 0; i < chunk; i++)
    {
        if (local_arr[i] == key)
        {
            local_index = i + rank * chunk;
            break;
        }
    }

    MPI_Reduce(&local_index, &global_index, 1, MPI_INT,
               MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        if (global_index != -1)
            printf("Element %d found at index %d\n", key, global_index);
        else
            printf("Element %d not found\n", key);
    }

    MPI_Finalize();
    return 0;
}

