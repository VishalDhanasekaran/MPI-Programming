# Ping Pong Game - Bidirectional Communication

## Program File
`ping-pong.c`

## Concept
This program demonstrates **bidirectional communication** where two processes continuously exchange messages (like a ping-pong ball). It showcases how to implement iterative communication patterns in MPI.

## How It Works
1. Two processes (Rank 0 and Rank 1) pass an integer back and forth
2. Each "pass" increments a counter
3. The game continues until one process reaches the maximum count (`max_count = 10`)
4. This simulates a ping-pong ball being hit back and forth

## Communication Pattern
- Process 0 starts by sending the "ball" to Process 1
- Process 1 receives, increments counter, and sends it back
- This continues in a loop until one process decides it's "bored"

## MPI Functions Used
- `MPI_Init(&argc, &argv)` - Initialize MPI
- `MPI_Comm_rank(MPI_COMM_WORLD, &rank)` - Get process rank
- `MPI_Send(...)` - Send the ball to the other process
- `MPI_Recv(...)` - Receive the ball from the other process
- `MPI_Status` - Status object for checking received messages

## Compilation & Execution
```bash
mpicc ping-pong.c -o a.out
mpirun --allow-run-as-root -np 2 ./a.out
```

## Key Learning Points
- Demonstrates continuous message passing between two processes
- Shows how to implement loops with communication inside
- The `MPI_Status` object contains information about the received message
- Each iteration requires both send and receive operations
- The loop terminates based on a local condition (boredom threshold)

## Note
The program contains a syntax error (missing semicolon at line 47). It should be fixed for proper execution.
