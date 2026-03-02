# Ring Program - Token Passing

## Program File
`ring.c`

## Concept
This program demonstrates the **Ring Topology** pattern in MPI where processes are arranged in a logical ring and pass data (a "token") to their neighbor in a circular manner.

## How It Works
1. Process 0 starts with a token (initialized to -1)
2. Each process (except rank 0) receives the token from its left neighbor (rank-1)
3. Each process sends the token to its right neighbor ((rank+1) % size)
4. Process 0 waits until the end to receive the token back from the last process
5. This creates a complete ring where the token travels through all processes

## Key Design Pattern
- The modulo operator `(rank + 1) % world_size` wraps around from the last process to process 0
- Special handling for process 0 (the starting point) to avoid deadlock
- Process 0 sends first, then receives last

## MPI Functions Used
- `MPI_Recv(&token, 1, MPI_INT, world_rank - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE)` - Receive from left neighbor
- `MPI_Send(&token, 1, MPI_INT, (world_rank + 1) % world_size, 0, MPI_COMM_WORLD)` - Send to right neighbor
- `MPI_Barrier(MPI_COMM_WORLD)` - Synchronization (optional)

## Why This Pattern Matters
- Demonstrates circular data movement in process networks
- Used in many parallel algorithms (e.g., distributed summation, election algorithms)
- Shows how to avoid deadlock in circular communication

## Compilation & Execution
```bash
mpicc ring.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Expected Output
```
Process 1 received token -1 from process 0
Process 2 received token -1 from process 1
Process 3 received token -1 from process 2
Process 0 received token -1 from process 3
```

## Key Learning Points
- Ring topology is a common pattern in parallel computing
- The modulo operator creates circular wrapping
- Order of send/receive operations is crucial to prevent deadlock
- Process 0 acts as the initiator and final receiver
