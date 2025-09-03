#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int local_value;      // Value contributed by each process (rank + 1)
    int reduce_result;    // Result of MPI_Reduce (stored on root)
    int allreduce_result; // Result of MPI_Allreduce (stored on all processes)
    double start_time, end_time;

    // Initialize MPI
    MPI_Init(&argc, &argv);
    
    // Get the rank of the process
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    // Get the total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Each process contributes its rank + 1 as the local value
    local_value = rank + 1;
    printf("Process %d: Local value = %d\n", rank, local_value);

    // Record start time for reduction operations
    start_time = MPI_Wtime();

    // --- MPI_Reduce Demonstrations ---
    if (rank == 0) {
        printf("\n=== MPI_Reduce Results (Root Process Only) ===\n");
    }

    // MPI_Reduce with MPI_MAX
    MPI_Reduce(&local_value, &reduce_result, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        printf("MPI_Reduce (MPI_MAX): %d\n", reduce_result);
    }

    // MPI_Reduce with MPI_MIN
    MPI_Reduce(&local_value, &reduce_result, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        printf("MPI_Reduce (MPI_MIN): %d\n", reduce_result);
    }

    // MPI_Reduce with MPI_SUM
    MPI_Reduce(&local_value, &reduce_result, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        printf("MPI_Reduce (MPI_SUM): %d\n", reduce_result);
    }

    // MPI_Reduce with MPI_PROD
    MPI_Reduce(&local_value, &reduce_result, 1, MPI_INT, MPI_PROD, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        printf("MPI_Reduce (MPI_PROD): %d\n", reduce_result);
    }

    // --- MPI_Allreduce Demonstrations ---
    printf("\n=== MPI_Allreduce Results (All Processes) ===\n");

    // MPI_Allreduce with MPI_MAX
    MPI_Allreduce(&local_value, &allreduce_result, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
    printf("Process %d: MPI_Allreduce (MPI_MAX): %d\n", rank, allreduce_result);

    // MPI_Allreduce with MPI_MIN
    MPI_Allreduce(&local_value, &allreduce_result, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);
    printf("Process %d: MPI_Allreduce (MPI_MIN): %d\n", rank, allreduce_result);

    // MPI_Allreduce with MPI_SUM
    MPI_Allreduce(&local_value, &allreduce_result, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    printf("Process %d: MPI_Allreduce (MPI_SUM): %d\n", rank, allreduce_result);

    // MPI_Allreduce with MPI_PROD
    MPI_Allreduce(&local_value, &allreduce_result, 1, MPI_INT, MPI_PROD, MPI_COMM_WORLD);
    printf("Process %d: MPI_Allreduce (MPI_PROD): %d\n", rank, allreduce_result);

    // Record end time
    end_time = MPI_Wtime();

    // Root process prints the total time for reductions
    if (rank == 0) {
        printf("\nTotal time for reductions: %f seconds\n", end_time - start_time);
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}
