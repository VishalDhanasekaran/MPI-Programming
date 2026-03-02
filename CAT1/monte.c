
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>

int main(int argc, char *argv[])
{
    int rank, size;
    long long N;
    long long local_N;
    long long local_count = 0, total_count = 0;
    double x, y;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        printf("Enter total number of random points (N): ");
        fflush(stdout);
        scanf("%lld", &N);
    }

    MPI_Bcast(&N, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    local_N = N / size;

    srand(time(NULL) + rank);

    /* Monte Carlo simulation */
    for (long long i = 0; i < local_N; i++)
    {
        x = (double)rand() / RAND_MAX;
        y = (double)rand() / RAND_MAX;

        if (x * x + y * y <= 1.0)
            local_count++;
    }

    printf("Process %d:\n", rank);
    printf("  Points generated = %lld\n", local_N);
    printf("  Points inside circle = %lld\n\n", local_count);

    MPI_Reduce(&local_count, &total_count, 1,
               MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    /* Root computes PI */
    if (rank == 0)
    {
        double pi = 4.0 * total_count / N;
        printf("Total points inside circle = %lld\n", total_count);
        printf("Estimated value of PI = %lf\n", pi);
    }

    MPI_Finalize();
    return 0;
}

