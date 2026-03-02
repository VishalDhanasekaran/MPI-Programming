      #include <stdio.h>
      #include <mpi.h>

      int main(int argc, char** argv) {
         int rank, neighbour;
         int max_count = 10;
         int counter;
         int bored;
         int ball = 1; // A dummy message to simulate the ball
         MPI_Status status;

         // First call MPI_Init
         MPI_Init(&argc, &argv);

         // Get my rank
         MPI_Comm_rank(MPI_COMM_WORLD, &rank);

         // Call the other rank the neighbour
         if( rank == 0 ){
            neighbour = 1;
         } else {
            neighbour = 0;
         }

           if( rank == 0 ){
              // Rank 0 starts with the ball. Send it to rank 1
              MPI_Send(&ball, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
              printf("\nPasssing the ball to rank=1", ball);
           }

           // Now run a send and receive in a loop untill someone gets bored
           counter = 0;
           bored = 0;
           while( !bored )
           {
              // Receive the ball
              MPI_Recv(&ball, 1, MPI_INT, neighbour, 0, MPI_COMM_WORLD, &status);
              
              // Increment the counter and send the ball back
              counter += 1;
              MPI_Send(&ball, 1, MPI_INT, neighbour, 0, MPI_COMM_WORLD);
              printf("\nPasssing the ball to rank=%d => Counter=%d", ball, rank, counter);

              // Check if the rank is bored
              bored = counter >= max_count;
              printf("\nbored when counter=%d, bored%d\n",counter, bored);
              l
           }
           printf("\nrank %d is bored and giving up \n", rank);

           // Call finalize at the end
           return MPI_Finalize();
        }