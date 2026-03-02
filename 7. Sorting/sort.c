#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000

typedef struct {
    char date[20];
    char event[50];
    char mode[20];
    int participants;
} Record;

/* Comparator for qsort */
int compare(const void *a, const void *b) {
    Record *r1 = (Record *)a;
    Record *r2 = (Record *)b;
    return r1->participants - r2->participants;
}


void print_local_participants(int rank, Record *records, int n, const char *msg)
{
    printf("\nRank %d %s: ", rank, msg);
    for (int i = 0; i < n; i++) {
        printf("%d ", records[i].participants);
    }
    printf("\n");
}
int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    Record records[MAX_ROWS];
    int total_rows = 0;

    /* Step 1: Root reads CSV */
    if (rank == 0) {
        FILE *file = fopen("club_events_2025.csv", "r");
        if (!file) {
            printf("File open error\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        char line[256];
        fgets(line, 256, file); // skip header

        while (fgets(line, 256, file)) {
            sscanf(line, "%19[^,],%49[^,],%19[^,],%d",
                   records[total_rows].date,
                   records[total_rows].event,
                   records[total_rows].mode,
                   &records[total_rows].participants);
            total_rows++;
        }
        fclose(file);
    }

    /* Step 2: Broadcast total rows */
    MPI_Bcast(&total_rows, 1, MPI_INT, 0, MPI_COMM_WORLD);

    /* Step 3: Compute distribution */
    int base = total_rows / size;
    int rem  = total_rows % size;

    int local_n = base + (rank < rem ? 1 : 0);
    int start = rank * base + (rank < rem ? rank : rem);

    /* Step 4: Allocate local buffer */

    Record *local_records = (Record *)malloc(local_n * sizeof(Record));

    /* Step 5: Scatter manually */
    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            int count = base + (i < rem ? 1 : 0);
            int offset = i * base + (i < rem ? i : rem);

            if (i == 0)
                memcpy(local_records, records, count * sizeof(Record));
            else
                MPI_Send(records + offset, count * sizeof(Record),
                         MPI_BYTE, i, 0, MPI_COMM_WORLD);
        }
    } else {
        MPI_Recv(local_records, local_n * sizeof(Record),
                 MPI_BYTE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
    
    /* Step 6: Local sort */
    print_local_participants(rank, local_records, local_n, "before sort");

    qsort(local_records, local_n, sizeof(Record), compare);
    print_local_participants(rank, local_records, local_n, "after sort");

    /* Step 7: Gather sorted chunks */
    if (rank == 0) {
        Record *all_records = (Record *)malloc(total_rows * sizeof(Record));
        int pos = 0;

        memcpy(all_records, local_records, local_n * sizeof(Record));
        pos += local_n;

        for (int i = 1; i < size; i++) {
            int count = base + (i < rem ? 1 : 0);
            MPI_Recv(all_records + pos, count * sizeof(Record),
                     MPI_BYTE, i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            pos += count;
        }

        /* Final global sort */
        qsort(all_records, total_rows, sizeof(Record), compare);

        /* Output sorted CSV */
        printf("date,event_name,mode,participants_count\n");
        for (int i = 0; i < total_rows; i++) {
            printf("%s,%s,%s,%d\n",
                   all_records[i].date,
                   all_records[i].event,
                   all_records[i].mode,
                   all_records[i].participants);
        }

        free(all_records);
    } else {
        MPI_Send(local_records, local_n * sizeof(Record),
                 MPI_BYTE, 0, 1, MPI_COMM_WORLD);
    }

    free(local_records);
    MPI_Finalize();
    return 0;
}

