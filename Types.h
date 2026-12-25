#pragma once
#include <limits>

struct Sample {
    // Existing Telemetry
    double  time_s = 0.0;
    int     lap = 0;
    double  speed_kmh = 0.0;

    // Track position
    double lap_dist_pct = NAN_VALUE;

    // Driver inputs
    double throttle = NAN_VALUE;
    double brake = NAN_VALUE;
    double steering_rad = NAN_VALUE;

    // Powertrain
    double rpm = NAN_VALUE;
    int gear = -999;

    // Vehicle dynamics
    double accel_long = NAN_VALUE;
    double accel_lat = NAN_VALUE;

    // Fuel
    double fuel_l = NAN_VALUE;

    static constexpr double NAN_VALUE =
        std::numeric_limits<double>::quiet_NaN();
};

struct LapInfo {
    int     number; // number of lap
    double  time_s; // time in seconds
    double  avgSpeed; // average speed (km/h)
    double  maxSpeed; // top speed (km/h)
    double  minSpeed; // lowest speed (km/h)
};