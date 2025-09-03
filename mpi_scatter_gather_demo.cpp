#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int *send_buffer = NULL;   // Buffer for data to scatter (used by root)
    int *recv_buffer = NULL;   // Buffer for data to gather (used by root)
    int local_data;            // Local data for each process after scatter
    double start_time, end_time;

    // Initialize MPI
    MPI_Init(&argc, &argv);
    
    // Get the rank of the process
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    // Get the total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Allocate buffers on the root process (rank 0)
    if (rank == 0) {
        send_buffer = (int *)malloc(size * sizeof(int));
        recv_buffer = (int *)malloc(size * sizeof(int));
        if (send_buffer == NULL || recv_buffer == NULL) {
            printf("Memory allocation failed on root process.\n");
            MPI_Finalize();
            return 1;
        }

        // Initialize the send buffer with data (e.g., 0, 1, 2, ..., size-1)
        for (int i = 0; i < size; i++) {
            send_buffer[i] = i;
        }

        printf("Root process (0) scattering data: ");
        for (int i = 0; i < size; i++) {
            printf("%d ", send_buffer[i]);
        }
        printf("\n");
    }

    // Record start time for scatter and gather operations
    start_time = MPI_Wtime();

    // Scatter the data: each process gets one element from send_buffer
    MPI_Scatter(send_buffer, 1, MPI_INT, &local_data, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process modifies its local data (e.g., doubles it)
    local_data *= 2;
    printf("Process %d: Received %d, Modified to %d\n", rank, local_data / 2, local_data);

    // Gather the modified data back to the root process
    MPI_Gather(&local_data, 1, MPI_INT, recv_buffer, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Record end time
    end_time = MPI_Wtime();

    // Root process prints the gathered data
    if (rank == 0) {
        printf("Root process (0) gathered data: ");
        for (int i = 0; i < size; i++) {
            printf("%d ", recv_buffer[i]);
        }
        printf("\nScatter and Gather time: %f seconds\n", end_time - start_time);

        // Free allocated memory
        free(send_buffer);
        free(recv_buffer);
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}
