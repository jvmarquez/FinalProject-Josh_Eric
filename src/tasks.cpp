// tasks.cpp - Handles user input and displays calculator results.
#include "tasks.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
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
    if (choice < 0 || choice > 5 || std::floor(choice) != choice)
        throw std::invalid_argument("Choose a whole number from 0 to 5.");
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
