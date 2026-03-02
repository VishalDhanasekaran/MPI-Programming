# Broadcasting and Reduction

## Program File
`ex13_bcast_mcast_reduce.c`

## Concept
This program demonstrates **collective communication** operations in MPI: broadcasting and reduction.

## MPI_Bcast - Broadcast
**Function:** `MPI_Bcast(buffer, count, datatype, root, comm)`

Broadcasts data from one process (root) to all other processes in the communicator.

```
Before Bcast:              After Bcast:
Root: [10]                  All: [10]
P1: [?]          =>        P1: [10]
P2: [?]                     P2: [10]
P3: [?]                     P3: [10]
```

## Program Demonstrates

### 1. Standard Broadcast
```c
if (rank == 0) value = 10;
MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
```
- All processes receive the value 10

### 2. Simulated Multicast
```c
if (rank % 2 == 0) {
    MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
}
```
- Only even-ranked processes participate in the broadcast
- Note: True multicast requires MPI 3.0 or custom group-based operations

### 3. MPI_Reduce
```c
local_value = rank + 1;
MPI_Reduce(&local_value, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
```
- Each process contributes its local value
- Reduction operation (MPI_SUM) combines all values
- Result stored at root (rank 0)

```
Reduction with MPI_SUM:
P0: 1  ─┐
P1: 2  ─┼─> Sum = 10 (at root)
P2: 3  ─┤
P3: 4  ─┘
```

## Common Reduction Operations
- `MPI_SUM` - Sum of values
- `MPI_PROD` - Product of values
- `MPI_MAX` - Maximum value
- `MPI_MIN` - Minimum value
- `MPI_LAND` - Logical AND

## Compilation & Execution
```bash
mpicc ex13_bcast_mcast_reduce.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Expected Output
```
Broadcast: Root sending value 10 to all processes
Process 0 received broadcast value 10
Process 1 received broadcast value 10
Process 2 received broadcast value 10
Process 3 received broadcast value 10
Process 0 received multicast value 20
Process 2 received multicast value 20
Reduce: Sum of values from all processes = 10
```

## Key Learning Points
- Broadcast is efficient for sharing identical data with all processes
- Reduction is essential for aggregating results (sum, max, etc.)
- Both are collective - all processes must participate
- Order of operations is synchronized across all processes
- These are fundamental building blocks for parallel algorithms
