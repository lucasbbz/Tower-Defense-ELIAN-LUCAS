#ifndef CLOCK_HPP
#define CLOCK_HPP

#include <iostream>
#include <chrono>

class Clock {
public:
    Clock(double intervalSeconds);

    // Vérifie si l’intervalle est écoulé
    bool ready();

private:
    std::chrono::duration<double> interval;
    std::chrono::steady_clock::time_point last;
};

#endif