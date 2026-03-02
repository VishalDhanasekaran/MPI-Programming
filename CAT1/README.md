# CAT1 - MPI Assignment Programs

This directory contains multiple MPI programs demonstrating various parallel computing concepts.

## Programs Included

### 1. Matrix-Vector Multiplication (`matrix-vector.c`)

**Concept:** Computes `y = A × x` where A is an N×N matrix and x is a vector.

**Algorithm:**
1. Root reads matrix A and vector x from user
2. Broadcasts vector x to all processes
3. Distributes rows of A to each process using `MPI_Scatter`
4. Each process computes its portion of result vector y
5. Results are gathered back using `MPI_Gather`

**Key Functions:** `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`

---

### 2. Monte Carlo PI Estimation (`monte.c`)

**Concept:** Uses random sampling to estimate the value of π.

**Algorithm:**
1. Each process generates random points (x, y) in [0,1] × [0,1]
2. Counts points that fall inside the unit circle (x² + y² ≤ 1)
3. Uses `MPI_Reduce` with `MPI_SUM` to get total count
4. Root calculates: π ≈ 4 × (points inside circle) / (total points)

**Mathematical Principle:**
- Ratio of circle area to square area = π/4
- π ≈ 4 × (circle points / total points)

**Key Functions:** `MPI_Reduce`, `MPI_Bcast`

---

### 3. Optimized Matrix-Vector Multiplication (`opt-matrix**Concept:** Similar-vector.c`)

 to matrix-vector.c but with optimizations and cleaner implementation.

**Differences from matrix-vector.c:**
- Simplified matrix distribution
- Cleaner output formatting
- Removed unnecessary barriers

**Key Functions:** `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`

---

## Compilation & Execution

### Matrix-Vector Multiplication
```bash
mpicc matrix-vector.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
# Enter matrix size N (must be >= number of processes)
# Enter matrix elements
# Enter vector elements
```

### Monte Carlo PI
```bash
mpicc monte.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
# Enter number of random points (e.g., 1000000)
```

### Optimized Matrix-Vector
```bash
mpicc opt-matrix-vector.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Key Learning Points

| Program | Concept | MPI Functions |
|---------|---------|----------------|
| matrix-vector.c | Row-wise matrix distribution | Scatter, Gather, Bcast |
| monte.c | Parallel random sampling + reduction | Reduce, Bcast |
| opt-matrix-vector.c | Optimized matrix-vector | Scatter, Gather, Bcast |

## Concepts Demonstrated

1. **Data Decomposition**: Breaking large data into chunks for parallel processing
2. **Collective Communication**: Broadcast, Scatter, Gather for data distribution
3. **Reduction Operations**: Aggregating results from multiple processes
4. **Load Balancing**: Distributing work evenly across processes

## Notes

- Ensure N (matrix size) is divisible by the number of processes for proper distribution
- Monte Carlo accuracy improves with more random points
- All programs use rank 0 as the root process for I/O
