# Hello World - MPI Basics

## Program File
`hello-world.c`

## Concept
This program demonstrates the **fundamentals of MPI (Message Passing Interface)**. It is the most basic MPI program that every parallel programmer starts with.

## MPI Functions Used
- `MPI_Init(&argc, &argv)` - Initializes the MPI environment
- `MPI_Comm_size(MPI_COMM_WORLD, &world_size)` - Gets the total number of processes
- `MPI_Comm_rank(MPI_COMM_WORLD, &world_rank)` - Gets the rank (ID) of the current process
- `MPI_Get_processor_name(processor_name, &name_len)` - Gets the name of the processor
- `MPI_Finalize()` - Finalizes the MPI environment

## How It Works
1. Each process obtains its rank (0 to N-1) and the total number of processes
2. Each process prints a greeting message showing its processor name, rank, and total process count
3. This demonstrates basic process identification in MPI

## Compilation & Execution
```bash
mpicc hello-world.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Expected Output
```
Hello world from processor hostname, rank 0 out of 4 processors
Hello world from processor hostname, rank 1 out of 4 processors
...
```

## Key Learning Points
- MPI uses a SPMD (Single Program Multiple Data) model
- All processes run the same program but may have different data
- Process ranks are used to identify and distinguish between processes
