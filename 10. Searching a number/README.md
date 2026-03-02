# Parallel Searching

## Program File
`search_number.c`

## Concept
This program demonstrates **parallel searching** where multiple processes search for a key element in an array simultaneously. It uses data decomposition to divide the search space.

## How It Works
1. **Rank 0 (Root)**:
   - Reads the array size N
   - Reads N elements from the user
   - Reads the key to search for

2. **Broadcast**:
   - Broadcasts N and the key to all processes using `MPI_Bcast`

3. **Distribution**:
   - Uses `MPI_Scatter` to distribute equal chunks of the array to each process
   - Each process receives `chunk = N / size` elements

4. **Local Search**:
   - Each process searches its local chunk linearly
   - If found, stores the global index; otherwise stores -1

5. **Reduction**:
   - `MPI_Reduce` with `MPI_MAX` finds the maximum index (if found by any process)
   - This effectively finds if any process found the element

## Algorithm Complexity
- **Sequential**: O(n)
- **Parallel**: O(n/p) where p is the number of processes

## MPI Functions Used
- `MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD)` - Broadcast size and key
- `MPI_Scatter(arr, chunk, MPI_INT, local_arr, chunk, MPI_INT, 0, MPI_COMM_WORLD)` - Distribute array
- `MPI_Reduce(&local_index, &global_index, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD)` - Find global result

## Compilation & Execution
```bash
mpicc search_number.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Example
```
Enter number of elements: 8
Enter 8 elements:
10 20 30 40 50 60 70 80
Enter element to search: 40
Element 40 found at index 3
```

## Key Learning Points
- Demonstrates data-parallel search
- Uses scatter to distribute work evenly
- Uses reduce with MPI_MAX to combine boolean results
- If key appears multiple times, returns first occurrence
- Simple but effective parallel search pattern
