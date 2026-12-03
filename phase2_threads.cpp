#include <iostream>
#include <vector>
#include <thread>
#include <random>
#include <chrono>
#include <iomanip>

struct PartialResult {
    long long sum = 0;
    int min_val = 100;
    int max_val = 0;
    size_t above_threshold = 0;
};

void analyze_chunk(const std::vector<int>& readings, size_t start_idx, size_t end_idx,
                   int threshold, PartialResult& out) {
    if (start_idx >= end_idx) return;

    long long local_sum = 0;
    int local_min = readings[start_idx];
    int local_max = readings[start_idx];
    size_t local_above = 0;

    for (size_t i = start_idx; i < end_idx; ++i) {
        int val = readings[i];
        local_sum += val;
        if (val < local_min) local_min = val;
        if (val > local_max) local_max = val;
        if (val > threshold) ++local_above;
    }

    out.sum = local_sum;
    out.min_val = local_min;
    out.max_val = local_max;
    out.above_threshold = local_above;
}

int main(int argc, char* argv[]) {
    size_t n = (argc > 1) ? std::stoull(argv[1]) : 1000000;
    int threshold = (argc > 2) ? std::atoi(argv[2]) : 70;
    size_t num_threads = (argc > 3) ? std::stoull(argv[3]) : 4;
    if (num_threads == 0) num_threads = 1;

    std::vector<int> readings(n);
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 100);

    for (size_t i = 0; i < n; ++i) {
        readings[i] = dist(rng);
    }

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    std::vector<PartialResult> partials(num_threads);

    size_t base_chunk = n / num_threads;
    size_t remainder = n % num_threads;
    size_t current_start = 0;

    for (size_t t = 0; t < num_threads; ++t) {
        size_t chunk_size = base_chunk + (t < remainder ? 1 : 0);
        size_t current_end = current_start + chunk_size;
        threads.emplace_back(analyze_chunk, std::cref(readings), current_start,
                             current_end, threshold, std::ref(partials[t]));
        current_start = current_end;
    }

    for (auto& t : threads) {
        t.join();
    }

    long long total_sum = 0;
    int total_min = 100;
    int total_max = 0;
    size_t total_above = 0;

    for (size_t t = 0; t < num_threads; ++t) {
        total_sum += partials[t].sum;
        if (partials[t].min_val < total_min) total_min = partials[t].min_val;
        if (partials[t].max_val > total_max) total_max = partials[t].max_val;
        total_above += partials[t].above_threshold;
    }

    double average = static_cast<double>(total_sum) / static_cast<double>(n);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Sensor Data Analyzer - Parallel (std::thread)\n";
    std::cout << "Total readings: " << n << "\n";
    std::cout << "Threads: " << num_threads << "\n";
    std::cout << "Threshold: " << threshold << "\n\n";
    std::cout << "--- Parallel Results ---\n";
    std::cout << "Sum: " << total_sum << "\n";
    std::cout << "Average: " << std::fixed << std::setprecision(4) << average << "\n";
    std::cout << "Minimum: " << total_min << "\n";
    std::cout << "Maximum: " << total_max << "\n";
    std::cout << "Readings above threshold: " << total_above << "\n";
    std::cout << "Parallel execution time: " << std::setprecision(6) << elapsed_ms << " ms\n";

    return 0;
}
