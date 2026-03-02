# Average Using MPI_Reduce

## Program File
`avg.c`

## Concept
This program demonstrates **MPI_Reduce**, a collective operation that performs reduction operations (like sum, max, min, etc.) across all processes and collects the result at a designated root process.

## How It Works
1. **Rank 0** reads participant data from a CSV file (`club_events_2025.csv`)
2. The data is broadcast to all processes using `MPI_Bcast`
3. Each process computes its **local portion** of the data
4. **MPI_Reduce** with `MPI_SUM` computes the total sum of participants
5. **MPI_Reduce** with `MPI_SUM` computes the total count
6. Rank 0 calculates the average: `total_sum / total_count`

## MPI_Reduce Function
```c
MPI_Reduce(&local_value, &global_value, count, datatype, op, root, comm)
```

Parameters:
- `local_value`: Value to reduce (from each process)
- `global_value`: Result stored here (only at root)
- `count`: Number of elements
- `datatype`: Data type
- `op`: Reduction operation (MPI_SUM, MPI_MAX, MPI_MIN, MPI_PROD, etc.)
- `root`: Rank that receives the result
- `comm`: Communicator

## Available Reduction Operations
- `MPI_SUM` - Sum of values
- `MPI_MAX` - Maximum value
- `MPI_MIN` - Minimum value
- `MPI_PROD` - Product of values
- `MPI_LAND` - Logical AND
- And many more...

## Compilation & Execution
```bash
mpicc avg.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Input File
Requires `club_events_2025.csv` with columns: date, event_name, mode, participants_count

## Expected Output
```
Average number of participants in 2025: XX.XX
```

## Key Learning Points
- `MPI_Reduce` is essential for parallel reduction operations
- All processes must participate in the reduction
- Multiple reductions can be done in parallel (sum and count in this case)
- The root process receives the final result
- This pattern is fundamental for parallel summation, finding min/max, etc.
