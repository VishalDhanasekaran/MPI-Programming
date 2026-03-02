# Blocking vs Non-Blocking Communication

## Program File
`ex12_blocking_nonblocking.c`

## Concept
This program demonstrates the critical difference between **blocking** and **non-blocking** communication in MPI, which is essential for writing efficient parallel programs.

## Blocking Communication
- `MPI_Send` - Blocks until the message is sent (buffer can be reused)
- `MPI_Recv` - Blocks until a message is received

**Properties:**
- The program waits (blocks) until the operation completes
- Simple to use but can cause inefficiency
- Can lead to deadlock if not carefully ordered

## Non-Blocking Communication
- `MPI_Isend` - Initiates send, returns immediately (returns a request handle)
- `MPI_Irecv` - Initiates receive, returns immediately (returns a request handle)
- `MPI_Wait` - Waits for a specific request to complete
- `MPI_Waitall` - Waits for all specified requests to complete

**Properties:**
- Returns immediately, allowing other computation
- Requires explicit wait to ensure completion
- Enables overlapping computation and communication

## Program Demonstrates

### Part 1: Blocking Communication
```c
MPI_Send(send_data, N, MPI_INT, 1, 0, MPI_COMM_WORLD);
```
- Process blocks until send completes

### Part 2: Non-Blocking Send
```c
MPI_Isend(send_data, N, MPI_INT, 1, 1, MPI_COMM_WORLD, &request);
// Do other work...
MPI_Wait(&request, &status);
```
- Initiates send, does work, then waits

### Part 3: Non-Blocking Receive
```c
MPI_Irecv(recv_data, N, MPI_INT, 1, 2, MPI_COMM_WORLD, &request);
// Do other work...
MPI_Wait(&request, &status);
```

### Part 4: Combined Send + Recv
```c
MPI_Irecv(recv_data, N, MPI_INT, 1, 3, MPI_COMM_WORLD, &requests[0]);
MPI_Isend(send_data, N, MPI_INT, 1, 3, MPI_COMM_WORLD, &requests[1]);
// Do other work...
MPI_Waitall(2, requests, statuses);
```
- Both operations initiated simultaneously
- More efficient for bidirectional exchange

## Performance Comparison
Non-blocking communication can significantly improve performance by:
1. Overlapping computation with communication
2. Enabling pipelining of messages
3. Reducing idle time

## Compilation & Execution
```bash
mpicc ex12_blocking_nonblocking.c -o a.out
mpirun --allow-run-as-root -np 2 ./a.out
```

## Key Learning Points
- Always match sends with receives
- Use non-blocking for overlap computation and communication
- Never reuse send buffer before MPI_Wait completes
- `MPI_Wait` or `MPI_Test` is required to guarantee completion
- Avoid deadlock by carefully ordering operations
