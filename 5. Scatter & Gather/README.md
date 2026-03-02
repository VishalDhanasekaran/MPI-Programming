# Scatter & Gather - Data Distribution and Collection

## Program File
`sum-of-arrays.c`

## Concept
This program demonstrates **collective communication** operations - specifically `MPI_Scatterv` and `MPI_Gather` which are used to distribute data across processes and collect results back.

## How It Works
1. **Rank 0** reads an array of N elements from the user
2. **MPI_Bcast** broadcasts N to all processes
3. **MPI_Scatterv** distributes the array chunks to all processes (handling unequal distribution)
4. Each process computes the **local sum** of its chunk
5. **MPI_Gather** collects all local sums back to rank 0
6. Rank 0 computes the final total sum

## Key Functions Used
- `MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD)` - Broadcast array size to all processes
- `MPI_Scatterv(...)` - Variable scatter (handles unequal chunk sizes)
- `MPI_Gather(...)` - Gather local sums back to root

## Uneven Distribution Handling
The program calculates:
- `base = N / size` - Base chunk size
- `rem = N % size` - Remaining elements
- Each process gets `base + (rank < rem ? 1 : 0)` elements

## Compilation & Execution
```bash
mpicc sum-of-arrays.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Example
```
Enter number of array elements: 10
Enter 10 elements:
1 2 3 4 5 6 7 8 9 10

Received 3 elements
Rank 0 local sum = 6
Received 3 elements
Rank 1 local sum = 15
Received 2 elements
Rank 2 local sum = 19
Received 2 elements
Rank 3 local sum = 21
Final Sum = 55
```

## Key Learning Points
- **Scatter**: Distributes array elements to all processes
- **Gather**: Collects results from all processes back to one
- **Scatterv/Gatherv**: Handle variable-sized distributions
- Both are collective operations - all processes must participate
- These are fundamental patterns for parallel data processing
