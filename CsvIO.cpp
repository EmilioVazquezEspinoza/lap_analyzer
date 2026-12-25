#include "CsvIO.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <unordered_map>
#include <stdexcept>


std::vector<Sample> readSamples(const std::string& path) {
    std::vector<Sample> samples;
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open CSV file: " + path);
    }

    std::string line;
    std::string cell;
    std::unordered_map<std::string, size_t> columns;

    // Read CSV header
    if (!std::getline(file, line)) {
        return samples;
    }

    std::stringstream header(line);
    size_t index = 0;

    while (std::getline(header, cell, ',')) {
        if (!cell.empty() && cell.back() == '\r') {
            cell.pop_back();
        }
        columns[cell] = index++;
    }

    // Validate required columns
    for (const auto* name : {"time_s", "lap", "speed_kmh"}) {
        if (columns.find(name) == columns.end()) {
            throw std::runtime_error(
                std::string("Missing column: ") + name
            );
        }
    }

    // Read telemetry samples
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::vector<std::string> cells;

        while (std::getline(ss, cell, ',')) {
            cells.push_back(cell);
        }

        auto getValue = [&](const std::string& name,
                            double fallback) -> double {
            auto it = columns.find(name);

            if (it == columns.end() ||
                it->second >= cells.size() ||
                cells[it->second].empty()) {
                return fallback;
            }

            return std::stod(cells[it->second]);
        };

        Sample s;

        // Required telemetry
        s.time_s = std::stod(cells.at(columns.at("time_s")));
        s.lap = std::stoi(cells.at(columns.at("lap")));
        s.speed_kmh = std::stod(cells.at(columns.at("speed_kmh")));

        // Optional telemetry
        s.lap_dist_pct = getValue("lap_dist_pct", s.lap_dist_pct);
        s.throttle = getValue("throttle", s.throttle);
        s.brake = getValue("brake", s.brake);
        s.steering_rad = getValue("steering_rad", s.steering_rad);
        s.rpm = getValue("rpm", s.rpm);
        s.gear = static_cast<int>(getValue("gear", s.gear));
        s.accel_long = getValue("accel_long", s.accel_long);
        s.accel_lat = getValue("accel_lat", s.accel_lat);
        s.fuel_l = getValue("fuel_l", s.fuel_l);

        samples.push_back(s);
    }

    return samples;
}


bool exportLapsCsv(const std::vector<LapInfo>& laps,
                   const std::string& path) {
    std::ofstream out(path);

    if (!out.is_open()) {
        return false;
    }

    out << "lap,time_s,avg_kmh,max_kmh,min_kmh\n";
    out << std::fixed << std::setprecision(3);

    for (const LapInfo& lap : laps) {
        out << lap.number   << ","
            << lap.time_s   << ","
            << lap.avgSpeed << ","
            << lap.maxSpeed << ","
            << lap.minSpeed << "\n";
    }

    return true;
}
