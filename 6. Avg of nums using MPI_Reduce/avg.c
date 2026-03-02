#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_ROWS 1000

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int participants[MAX_ROWS];
    int total_rows = 0;

    if (rank == 0) {
        FILE *file = fopen("club_events_2025.csv", "r");
        if (!file) {
            printf("Error opening file\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        char line[MAX_LINE];
        fgets(line, MAX_LINE, file); 

        while (fgets(line, MAX_LINE, file)) {
            char *token;
            int column = 0;

            token = strtok(line, ",");
            while (token != NULL) {
                if (column == 3) { 
                    participants[total_rows] = atoi(token);
                    total_rows++;
                    break;
                }
                token = strtok(NULL, ",");
                column++;
            }
        }
        fclose(file);
    }

    MPI_Bcast(&total_rows, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(participants, total_rows, MPI_INT, 0, MPI_COMM_WORLD);


    int base = total_rows / size;
    int rem  = total_rows % size;

    int local_count = base + (rank < rem ? 1 : 0);
    int start = rank * base + (rank < rem ? rank : rem);

    int local_sum = 0;
    for (int i = 0; i < local_count; i++) {
        local_sum += participants[start + i];
    }

    int global_sum = 0;
    int global_count = 0;

    MPI_Reduce(&local_sum, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_count, &global_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double average = (global_count > 0)
                         ? (double)global_sum / global_count
                         : 0.0;

        printf("Average number of participants in 2025: %.2f\n", average);
    }

    MPI_Finalize();
    return 0;
}
