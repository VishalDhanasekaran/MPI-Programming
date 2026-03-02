# Parallel Matrix Multiplication

## Program File
`matrix_mpi.c`

## Concept
This program demonstrates **parallel matrix multiplication** using a row-wise decomposition approach. The matrix A is distributed across processes, while matrix B is broadcast to all processes.

## Problem
Given two matrices A (n×n) and B (n×n), compute C = A × B

## Algorithm
1. **Data Distribution**:
   - Matrix A: Rows are scattered across processes using `MPI_Scatter`
   - Matrix B: Broadcast to all processes using `MPI_Bcast`

2. **Parallel Computation**:
   - Each process has `n/size` rows of A and the complete matrix B
   - Each process computes its portion of C: `C[i][j] = Σ(A[i][k] × B[k][j])`

3. **Result Collection**:
   - Results are gathered back to root using `MPI_Gather`

## Key Functions
- `MPI_Scatter(A, rows_per_proc * n, MPI_DOUBLE, local_A, rows_per_proc * n, MPI_DOUBLE, 0, MPI_COMM_WORLD)` - Distribute rows of A
- `MPI_Bcast(B, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD)` - Broadcast matrix B
- `MPI_Gather(local_C, rows_per_proc * n, MPI_DOUBLE, C, rows_per_proc * n, MPI_DOUBLE, 0, MPI_COMM_WORLD)` - Gather results

## Matrix Layout
```
Matrix A (n×n)          Matrix B (n×n)
[A0] ─┐                 [B full]
[A1] ─┼─ Scatter        [B full]
[A2] ─┤                 [B full]
...   │                 ...

Each process gets n/size rows of A, full B
```

## Compilation & Execution
```bash
mpicc matrix_mpi.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out 4
```
(Last argument is matrix size - must be divisible by number of processes)

## Example
```
Matrix A (Input):
1.00  2.00  3.00  4.00 
2.00  3.00  4.00  5.00 
3.00  4.00  5.00  6.00 
4.00  5.00  6.00  7.00 

Matrix B (Input):
1.00  0.00 -1.00 -2.00 
0.00  1.00  0.00 -1.00 
-1.00  0.00  1.00  0.00 
0.00 -1.00  0.00  1.00 

Resulting Matrix C:
...
```

## Key Learning Points
- Row-wise decomposition is simple and efficient
- Matrix B must be available to all processes (broadcast)
- Each process computes a portion of the result independently
- Gather combines all partial results
- The algorithm is load-balanced when n is divisible by the number of processes
