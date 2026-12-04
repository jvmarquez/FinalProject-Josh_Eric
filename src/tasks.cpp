// tasks.cpp - Handles user input and displays calculator results.
#include "tasks.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <iomanip>
#include <stdexcept>
namespace {
// Input Validation - Read and validate one finite number from the user. - Joshua
double readNumber(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("Input ended.");
    std::istringstream input(line);
    double value;
    std::string extra;
    if (!(input >> value) || (input >> extra) || !std::isfinite(value))
        throw std::invalid_argument("Enter one finite number.");
    return value;
}
// T4 and T5 - Read the resistor count and values. Owner: Eric Sebastian.
std::vector<double> readResistors() {
    double count = readNumber("Number of resistors (1-100): ");
    if (count < 1 || count > 100 || std::floor(count) != count)
        throw std::invalid_argument("Enter a whole count from 1 to 100.");
    std::vector<double> resistors;
    for (int i = 0; i < static_cast<int>(count); ++i)
        resistors.push_back(readNumber("Resistor " + std::to_string(i + 1) + " (ohms): "));
    return resistors;
}
// Read and validate a menu choice from the user. - Joshua
}
int readMenuChoice() {
    double choice = readNumber("Choice: ");
    if (choice < 0 || choice > 6 || std::floor(choice) != choice)
        throw std::invalid_argument("Choose a whole number from 0 to 6.");
    return static_cast<int>(choice);
}
// T1 - Read voltage and current and display the resistance. Owner: Eric Sebastian.
void resistanceTask(CircuitCalculator& c) {
    double v = readNumber("Voltage (V): ");
    double i = readNumber("Current (A): ");
    std::cout << "Resistance = " << c.resistance(v, i) << " ohms\n";
}
// T2 - Read voltage and resistance and display the current. Owner: Eric Sebastian.
void currentTask(CircuitCalculator& c) {
    double v = readNumber("Voltage (V): ");
    double r = readNumber("Resistance (ohms): ");
    std::cout << "Current = " << c.current(v, r) << " A\n";
}
// Read voltage and current, and display the calculated power. - Joshua
void powerTask(CircuitCalculator& c) {
    double v = readNumber("Voltage (V): ");
    double i = readNumber("Current (A): ");
    std::cout << "Power = " << c.power(v, i) << " W\n";
}
// T4 - Read resistor values and display the total series resistance. Owner: Eric Sebastian.
void seriesTask(CircuitCalculator& c) {
    auto resistors = readResistors();
    std::cout << "Series resistance = " << c.series(resistors) << " ohms\n";
}
// Read resistor values and display the total parallel resistance. - Joshua
void parallelTask(CircuitCalculator& c) {
    auto resistors = readResistors();
    std::cout << "Parallel resistance = " << c.parallel(resistors) << " ohms\n";
}

// Simulate one cycle of an ideal, zero-offset waveform.
void oscilloscopeTask() {
    const double waveform = readNumber("Waveform (1 = sine, 2 = square, 3 = triangle): ");
    if (waveform < 1 || waveform > 3 || std::floor(waveform) != waveform)
        throw std::invalid_argument("Choose waveform 1, 2, or 3.");

    const double frequency = readNumber("Frequency (Hz): ");
    if (frequency <= 0)
        throw std::invalid_argument("Frequency must be positive.");
    const double amplitude = readNumber("Peak amplitude (V): ");
    if (amplitude < 0)
        throw std::invalid_argument("Peak amplitude must be nonnegative.");

    const double period = 1.0 / frequency;
    const double peakToPeak = 2.0 * amplitude;
    if (!std::isfinite(period) || !std::isfinite(peakToPeak))
        throw std::invalid_argument("Result is out of range.");

    const double rmsFactors[] = {1.0 / std::sqrt(2.0), 1.0, 1.0 / std::sqrt(3.0)};
    const int shape = static_cast<int>(waveform);
    std::ostringstream readings;
    readings << std::setprecision(6)
             << "Frequency = " << frequency << " Hz\n"
             << "Period = " << period << " s\n"
             << "Peak-to-peak voltage = " << peakToPeak << " V\n"
             << "RMS voltage = " << amplitude * rmsFactors[shape - 1] << " V\n"
             << "Minimum voltage = " << (amplitude == 0 ? 0.0 : -amplitude) << " V\n"
             << "Maximum voltage = " << amplitude << " V\n"
             << "Average voltage = 0 V\n";
    if (shape == 2) readings << "Duty cycle = 50%\n";
    std::cout << readings.str();

    constexpr int intervals = 48;
    constexpr int center = 4;
    std::vector<std::string> trace(2 * center + 1, std::string(intervals + 1, ' '));
    trace[center].assign(intervals + 1, '-');
    const double pi = std::acos(-1.0);
    for (int column = 0; column <= intervals; ++column) {
        const double phase = static_cast<double>(column) / intervals;
        double sample = 0;
        if (amplitude > 0) {
            switch (shape) {
                case 1: sample = std::sin(2.0 * pi * phase); break;
                case 2: sample = (phase < 0.5 || column == intervals) ? 1 : -1; break;
                case 3: sample = 1.0 - 4.0 * std::abs(phase - 0.5); break;
            }
        }
        const int row = center - static_cast<int>(std::lround(center * sample));
        trace[row][column] = '*';
    }
    std::cout << "\nOne cycle (vertical scale: +/- peak amplitude)\n";
    for (const auto& row : trace) std::cout << '|' << row << "|\n";
    std::cout << " 0 s" << std::string(intervals - 8, ' ') << "period\n";
}
