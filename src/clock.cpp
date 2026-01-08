#include "clock.hpp"

Clock::Clock(double intervalSeconds)
    : interval(std::chrono::duration<double>(intervalSeconds)),
      last(std::chrono::steady_clock::now()) {}

// Vérifie si l’intervalle est écoulé
bool Clock::ready() {
    auto now = std::chrono::steady_clock::now();
    if (now - last >= interval) {
        last = now; // reset
           return true;
    }
    return false;
}
