#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

void print_matrix(double *matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%6.2f ", matrix[i * cols + j]);
        }
        printf("\n");
    }
}

int main(int argc, char** argv) {
    int rank, size;
    int n = 4; // Default size of the matrix (n x n)
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Command line argument to specify matrix size (number of rows/columns)
    if (argc > 1) {
        n = atoi(argv[1]);
        if (n <= 0) {
            if (rank == 0) {
                printf("[ERROR] Matrix size must be positive.\n");
                printf("Usage: %s <matrix_size>\n", argv[0]);
                printf("Example: %s 8  (creates an 8x8 matrix)\n", argv[0]);
            }
            MPI_Finalize();
            return 1;
        }
    } else {
        if (rank == 0) {
            printf("[INFO] No matrix size provided. Using default size: %d x %d\n\n", n, n);
        }
    }

    // Ensure the matrix size is divisible by the number of processes
    if (n % size != 0) {
        if (rank == 0) {
            printf("[ERROR] Matrix size %d must be divisible by number of processes %d.\n", n, size);
            printf("Suggested matrix sizes for %d processes: ", size);
            for (int i = 1; i <= 5; i++) {
                printf("%d ", size * i);
            }
            printf("...\n");
        }
        MPI_Finalize();
        return 1;
    }

    int rows_per_proc = n / size;

    // Allocate memory for full matrices A and C only on root
    double *A = NULL;
    double *C = NULL;

    // Allocate memory for matrix B on ALL ranks (needed for broadcast)
    double *B = (double *)malloc(n * n * sizeof(double));
    if (B == NULL) {
        printf("[ERROR] Rank %d: Memory allocation failed for B\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Allocate memory for local chunks
    double *local_A = (double *)malloc(rows_per_proc * n * sizeof(double));
    double *local_C = (double *)malloc(rows_per_proc * n * sizeof(double));
    
    if (local_A == NULL || local_C == NULL) {
        printf("[ERROR] Rank %d: Memory allocation failed for local arrays\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    if (rank == 0) {
        A = (double *)malloc(n * n * sizeof(double));
        C = (double *)malloc(n * n * sizeof(double));
        
        if (A == NULL || C == NULL) {
            printf("[ERROR] Root: Memory allocation failed for A or C\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        // Initialize Matrix A and B
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i * n + j] = i + j + 1;
            }
        }
        printf("Matrix A (Input):\n");
        print_matrix(A, n, n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                B[i * n + j] = i - j + 1;
            }
        }
        printf("\nMatrix B (Input):\n");
        print_matrix(B, n, n);
        printf("\n");
    }

    // 1. Distribute Data
    MPI_Scatter(A, rows_per_proc * n, MPI_DOUBLE, 
                local_A, rows_per_proc * n, MPI_DOUBLE, 
                0, MPI_COMM_WORLD);
    
    MPI_Bcast(B, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    // Show what each process received
    printf("[RANK %d] Received rows %d to %d of matrix A\n", 
           rank, rank * rows_per_proc, (rank + 1) * rows_per_proc - 1);



    for (int i = 0; i < rows_per_proc; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            
            // Matrix multiplication: C[i][j] = sum(A[i][k] * B[k][j])
            for (int k = 0; k < n; k++) {
                sum += local_A[i * n + k] * B[k * n + j];
            }
            
            local_C[i * n + j] = sum;
        }
    }
    



    // 3. Gather Results
    MPI_Gather(local_C, rows_per_proc * n, MPI_DOUBLE, 
               C, rows_per_proc * n, MPI_DOUBLE, 
               0, MPI_COMM_WORLD);

    // 4. Output Results
    if (rank == 0) {
        printf("\n========================================\n");
        printf("RESULTS - Matrix size: %d x %d\n", n, n);
        printf("========================================\n\n");
        printf("Resulting Matrix C:\n");
        print_matrix(C, n, n);
        
        free(A);
        free(C);
    }

    // Cleanup
    free(local_A);
    free(local_C);
    free(B);

    MPI_Finalize();
    
    return 0;
}
