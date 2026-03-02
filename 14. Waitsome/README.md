# MPI_Waitsome - Handling Multiple Non-Blocking Operations

## Program File
`ex14_waitsome.c`

## Concept
This program demonstrates **`MPI_Waitsome`**, which allows handling multiple non-blocking receive operations efficiently. It returns as soon as any subset of the requests completes.

## Why Waitsome?
When you have multiple pending non-blocking operations, `MPI_Waitsome` is useful because:
- It returns as soon as **at least one** operation completes
- Allows processing completed operations while others are pending
- More efficient than waiting for all operations

## Function Signature
```c
int MPI_Waitsome(int incount, MPI_Request *array_of_requests,
                 int *outcount, int *array_of_indices,
                 MPI_Status *array_of_statuses)
```

## How the Program Works

### Sender Side (Non-root processes)
```c
if (rank != 0) {
    value = rank * 10;
    MPI_Send(&value, 1, MPI_INT, 0, rank, MPI_COMM_WORLD);
}
```
- Each process (1 to size-1) sends its rank × 10 to root

### Receiver Side (Root)
```c
// Post non-blocking receives
for (i = 1; i < size; i++) {
    MPI_Irecv(&recv_buf[i], 1, MPI_INT, i, i, MPI_COMM_WORLD, &requests[i-1]);
}

// Wait for completions
while (remaining > 0) {
    MPI_Waitsome(remaining, requests, &completed, indices, statuses);
    // Process completed receives
}
```

## Key Differences

| Function | Behavior |
|----------|----------|
| `MPI_Waitall` | Waits until ALL requests complete |
| `MPI_Waitany` | Waits until ONE request completes |
| `MPI_Waitsome` | Waits until AT LEAST ONE completes, returns array of completed ones |

## Process Flow
```
P1 ──[send 10]──> Root: posted Irecv for P1
P2 ──[send 20]──> Root: posted Irecv for P2
P3 ──[send 30]──> Root: posted Irecv for P3
                       │
                       ▼
              MPI_Waitsome returns
              (some may complete)
                       │
                       ▼
            Process completed requests
            Mark them as NULL
                       │
                       ▼
            Repeat until all done
```

## Compilation & Execution
```bash
mpicc ex14_waitsome.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Expected Output
```
Root received 10 from process 1
Root received 20 from process 2
Root received 30 from process 3
```

## Key Learning Points
- `MPI_Waitsome` is useful when you want to process results as they arrive
- Allows for dynamic load balancing in certain scenarios
- The `indices` array maps completed requests back to their original positions
- Must handle variable number of completions
- Useful in producer-consumer patterns with multiple producers
