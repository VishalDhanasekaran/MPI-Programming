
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

/* Comparator */
int compare(const Record *a, const Record *b) {
    return a->participants - b->participants;
}

/* Merge function */
void merge(Record *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Record *L = malloc(n1 * sizeof(Record));
    Record *R = malloc(n2 * sizeof(Record));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (compare(&L[i], &R[j]) <= 0)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

/* Merge sort */
void merge_sort(Record *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void print_local_participants(int rank, Record *records, int n, const char *msg) {
    printf("\nRank %d %s: ", rank, msg);
    for (int i = 0; i < n; i++)
        printf("%d ", records[i].participants);
    printf("\n");
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    Record records[MAX_ROWS];
    int total_rows = 0;

    /* Root reads CSV */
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

    MPI_Bcast(&total_rows, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int base = total_rows / size;
    int rem = total_rows % size;
    int local_n = base + (rank < rem ? 1 : 0);
    int start = rank * base + (rank < rem ? rank : rem);

    Record *local_records = malloc(local_n * sizeof(Record));

    /* Manual scatter */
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

    /* Local merge sort */
    print_local_participants(rank, local_records, local_n, "before sort");
    merge_sort(local_records, 0, local_n - 1);
    print_local_participants(rank, local_records, local_n, "after sort");

    /* Gather sorted chunks */
    if (rank == 0) {
        Record *all_records = malloc(total_rows * sizeof(Record));
        int pos = 0;

        memcpy(all_records, local_records, local_n * sizeof(Record));
        pos += local_n;

        for (int i = 1; i < size; i++) {
            int count = base + (i < rem ? 1 : 0);
            MPI_Recv(all_records + pos, count * sizeof(Record),
                     MPI_BYTE, i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            pos += count;
        }

        /* Final merge sort */
        merge_sort(all_records, 0, total_rows - 1);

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

