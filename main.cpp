#include <iostream>
#include <vector>
#include <string>
#include <exception>
#include "Types.h"
#include "CsvIO.h"
#include "LapAnalyzer.h"
#include "Report.h"

int main(int argc, char* argv[]) {

    std::cout << "Starting Lap Analyzer v3..." << std::endl;

    // Load telemetry data
    std::string inputFile = (argc > 1) ? argv[1] : "data.csv";

    std::cout << "Loading: " << inputFile << std::endl;

    std::vector<Sample> samples;

    try {
        samples = readSamples(inputFile);
    } catch (const std::exception& e) {
        std::cerr << "Error loading telemetry: "
                << e.what() << "\n";
        return 1;
    }

    if (samples.empty()) {
        std::cout << "Could not read " << inputFile
            << " or it is empty\n";
        return 1;
    }

    // Compute lap statistics
    std::vector<LapInfo> laps = computeLaps(samples);
    int best = findBestLap(laps);

    std::cout << "Samples read: " << samples.size() << "\n";
    printLaps(laps, best);

    std::cout << "Average lap time: "
              << averageLapTime(laps) << " s\n";

    printSpeedStats(laps);

    // Find highest top speed
    int top = findTopSpeedLap(laps);

    if (top != -1) {
        std::cout << "Highest top speed: lap "
                  << laps[top].number
                  << " (" << laps[top].maxSpeed << " km/h)\n";
    }

    // Compare two laps
    int a, b;

    std::cout << "\nCompare which laps? (two numbers): ";
    std::cin >> a >> b;

    compareLaps(laps, a, b);

    // Export results
    if (exportLapsCsv(laps, "results.csv")) {
        std::cout << "\nResults saved to results.csv\n";
    } else {
        std::cout << "\nCould not write results.csv\n";
    }

    return 0;
}
