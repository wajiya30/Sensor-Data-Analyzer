#include <mpi.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cstdlib>

// Stops the whole program if any MPI call fails
void checkMPI(int error, int rank) {
    if (error != MPI_SUCCESS) {
        char error_string[MPI_MAX_ERROR_STRING];
        int length;

        MPI_Error_string(error, error_string, &length);

        std::cerr << "MPI Error on process " << rank
                  << ": " << error_string << std::endl;

        MPI_Abort(MPI_COMM_WORLD, error);
        std::exit(EXIT_FAILURE);
    }
}

int main(int argc, char* argv[]) {

    checkMPI(MPI_Init(&argc, &argv), 0);

    int rank, size;
    checkMPI(MPI_Comm_rank(MPI_COMM_WORLD, &rank), 0);
    checkMPI(MPI_Comm_size(MPI_COMM_WORLD, &size), rank);

    const int N = 100003;
    const int threshold = 70;

    std::vector<int> readings;
    std::vector<int> counts(size);
    std::vector<int> displacements(size);

    // Split N readings across processes. The first (N % size)
    // processes get one extra reading, so the load stays balanced.
    for (int i = 0; i < size; i++) {
        counts[i] = N / size + (i < N % size ? 1 : 0);
        displacements[i] = i == 0
            ? 0
            : displacements[i - 1] + counts[i - 1];
    }

    // Only the root process creates the full sensor data
    if (rank == 0) {
        readings.resize(N);

        for (int i = 0; i < N; i++) {
            readings[i] = i % 101;
        }

        std::cout << "Distributed Sensor Data Analyzer\n";
        std::cout << "Total readings: " << N << "\n";
        std::cout << "Processes: " << size << "\n";
    }

    int local_count = counts[rank];
    std::vector<int> local_data(local_count);

    // Start timing after all processes are ready
    checkMPI(MPI_Barrier(MPI_COMM_WORLD), rank);
    double start_time = MPI_Wtime();

    // Send each process its own chunk of the data
    checkMPI(MPI_Scatterv(readings.data(), counts.data(),
                          displacements.data(), MPI_INT,
                          local_data.data(), local_count, MPI_INT,
                          0, MPI_COMM_WORLD), rank);

    // Each process analyzes only its own chunk
    long long local_sum = 0;
    int local_min = INT_MAX;
    int local_max = INT_MIN;
    int local_alerts = 0;

    for (int i = 0; i < local_count; i++) {
        int value = local_data[i];

        local_sum += value;
        local_min = std::min(local_min, value);
        local_max = std::max(local_max, value);

        if (value > threshold) {
            local_alerts++;
        }
    }

    // Combine the partial results on the root process
    long long global_sum = 0;
    int global_min = 0, global_max = 0, global_alerts = 0;

    checkMPI(MPI_Reduce(&local_sum, &global_sum, 1,
                        MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD), rank);

    checkMPI(MPI_Reduce(&local_min, &global_min, 1,
                        MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD), rank);

    checkMPI(MPI_Reduce(&local_max, &global_max, 1,
                        MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD), rank);

    checkMPI(MPI_Reduce(&local_alerts, &global_alerts, 1,
                        MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD), rank);

    // Collect how many readings each process handled
    std::vector<int> workloads(size);
    checkMPI(MPI_Gather(&local_count, 1, MPI_INT,
                        workloads.data(), 1, MPI_INT,
                        0, MPI_COMM_WORLD), rank);

    // Stop timing after every process has finished
    checkMPI(MPI_Barrier(MPI_COMM_WORLD), rank);
    double local_time = (MPI_Wtime() - start_time) * 1000.0;  // in ms

    double max_time = 0.0;
    checkMPI(MPI_Reduce(&local_time, &max_time, 1,
                        MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD), rank);

    if (rank == 0) {
        double average = static_cast<double>(global_sum) / N;

        std::cout << "\n--- Distributed Results ---\n";
        std::cout << "Sum: " << global_sum << "\n";
        std::cout << "Average: " << average << "\n";
        std::cout << "Minimum: " << global_min << "\n";
        std::cout << "Maximum: " << global_max << "\n";
        std::cout << "Above threshold: " << global_alerts << "\n";

        std::cout << "\n--- Workload Distribution ---\n";
        for (int i = 0; i < size; i++) {
            std::cout << "Process " << i << ": "
                      << workloads[i] << " readings\n";
        }

        std::cout << "\nDistributed execution time: "
                  << max_time << " ms\n";
    }

    MPI_Finalize();
    return 0;
}
