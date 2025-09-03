#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int message = 0; // Message to be broadcast
    double start_time, end_time;

    // Initialize MPI
    MPI_Init(&argc, &argv);
    
    // Get the rank of the process
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    // Get the total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Process 0 sets the message to broadcast
    if (rank == 0) {
        message = 42; // Value to broadcast (can be modified)
        printf("Process 0 broadcasting message: %d\n", message);
    }

    // Record start time for the broadcast
    start_time = MPI_Wtime();

    // Broadcast the message from process 0 to all other processes
    MPI_Bcast(&message, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Record end time for the broadcast
    end_time = MPI_Wtime();

    // Each process prints the received message
    printf("Process %d received broadcast message: %d\n", rank, message);

    // Process 0 prints the broadcast time
    if (rank == 0) {
        printf("Broadcast time: %f seconds\n", end_time - start_time);
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}
