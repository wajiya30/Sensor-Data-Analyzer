#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>

int main(int argc, char* argv[]) {
    size_t n = (argc > 1) ? std::stoull(argv[1]) : 1000000;
    int threshold = (argc > 2) ? std::atoi(argv[2]) : 70;

    std::vector<int> readings(n);
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 100);

    for (size_t i = 0; i < n; ++i) {
        readings[i] = dist(rng);
    }

    auto start = std::chrono::high_resolution_clock::now();

    long long sum = 0;
    int min_val = readings[0];
    int max_val = readings[0];
    size_t above_threshold = 0;

    for (size_t i = 0; i < n; ++i) {
        int val = readings[i];
        sum += val;
        if (val < min_val) min_val = val;
        if (val > max_val) max_val = val;
        if (val > threshold) ++above_threshold;
    }

    double average = static_cast<double>(sum) / static_cast<double>(n);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Sensor Data Analyzer - Sequential\n";
    std::cout << "Total readings: " << n << "\n";
    std::cout << "Threshold: " << threshold << "\n\n";
    std::cout << "--- Sequential Results ---\n";
    std::cout << "Sum: " << sum << "\n";
    std::cout << "Average: " << std::fixed << std::setprecision(4) << average << "\n";
    std::cout << "Minimum: " << min_val << "\n";
    std::cout << "Maximum: " << max_val << "\n";
    std::cout << "Readings above threshold: " << above_threshold << "\n";
    std::cout << "Sequential execution time: " << std::setprecision(6) << elapsed_ms << " ms\n";

    return 0;
}
