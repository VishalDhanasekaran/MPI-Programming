# Send and Receive - Point-to-Point Communication

## Program File
`send-receiver.c`

## Concept
This program demonstrates **point-to-point communication** in MPI, which is the most fundamental way for two processes to exchange data.

## MPI Functions Used
- `MPI_Send(buffer, count, datatype, dest, tag, comm)` - Sends data to a specific process
- `MPI_Recv(buffer, count, datatype, source, tag, comm, status)` - Receives data from a specific process

## How It Works
1. **Rank 0 (Sender)**: Creates a message string and sends it to Rank 1 using `MPI_Send`
2. **Rank 1 (Receiver)**: Uses `MPI_Recv` to receive the message and prints it
3. The communication uses:
   - **Tag**: A user-defined identifier to distinguish messages
   - **Status**: Contains information about the received message

## Parameters Explained
- `buffer`: Address of data to send/receive
- `count`: Number of elements
- `datatype`: Type of data (MPI_CHAR, MPI_INT, MPI_DOUBLE, etc.)
- `dest/source`: Rank of destination/source process
- `tag`: Message identifier (must match between send and receive)
- `comm`: Communicator (MPI_COMM_WORLD)

## Compilation & Execution
```bash
mpicc send-receiver.c -o a.out
mpirun -np 2 ./a.out
```

## Expected Output
```
Process 0 sent message: Hi, I am from rank 0
Process 1 received message: Hi, I am from rank 0
```

## Key Learning Points
- Point-to-point communication involves exactly one sender and one receiver
- `MPI_Send` is **blocking** - it waits until the message is sent
- `MPI_Recv` is **blocking** - it waits until a message is received
- Matching tags must be used for successful communication
- This is the foundation for more complex MPI patterns
