# Parallel Sorting - Quicksort Approach

## Program File
`sort.c`

## Concept
This program demonstrates **parallel sorting** using a divide-and-conquer approach. Each process sorts its local chunk using quicksort, then the results are gathered and sorted again at the root.

## Algorithm Steps
1. **Data Distribution**: 
   - Root (rank 0) reads CSV data into records
   - Data is manually distributed to all processes using MPI_Send/MPI_Recv

2. **Local Sorting**:
   - Each process sorts its local chunk using `qsort()`
   - Sorting is based on the `participants` field

3. **Gathering**:
   - Each process sends its sorted chunk to rank 0
   - Rank 0 collects all chunks

4. **Global Sorting**:
   - Rank 0 performs a final qsort on all collected records
   - Outputs the fully sorted data

## Data Structure
```c
typedef struct {
    char date[20];
    char event[50];
    char mode[20];
    int participants;
} Record;
```

## How Sorting Works
- **Phase 1**: Each process independently sorts its local data
- **Phase 2**: Gather all sorted chunks to root
- **Phase 3**: Root merges and sorts all data

This is a simple but effective parallel sorting approach.

## Compilation & Execution
```bash
mpicc sort.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Input File
Requires `club_events_2025.csv` with format:
```
date,event_name,mode,participants_count
2025-01-15,Tech Talk,Online,50
...
```

## Expected Output
Sorted CSV by participants count (ascending):
```
date,event_name,mode,participants_count
2025-01-20,Workshop,Offline,20
2025-02-10,Seminar,Online,35
...
```

## Key Learning Points
- Demonstrates parallel sorting with local sorting + gathering
- Uses `qsort()` for local sorting (quicksort algorithm)
- Manual scatter/gather pattern for flexibility
- Not a true parallel merge sort (all data goes to root for final sort)
- Suitable for datasets that fit in memory on the root process
