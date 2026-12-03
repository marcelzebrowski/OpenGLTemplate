#ifndef MARCELSTIMER_H
#define MARCELSTIMER_H

#include <iostream>
#include <chrono>
#include <algorithm>
#include <cstdint>

class MarcelsTimer {
public:
    MarcelsTimer() = default;
    ~MarcelsTimer() = default;

    // Berechnet die verstrichene Zeit seit dem letzten Frame in Sekunden
    double delta() {
        const auto currentFrame = Clock::now();
        
        const double rawDelta = std::chrono::duration<double>(currentFrame - lastFrame).count();

        lastFrame = currentFrame;

        if(firstFrame){
            firstFrame = false;
            lastDelta = targetFrameTime;
            return lastDelta;
        }

        accumulatedTime += rawDelta;
        frameCount++;

        if(accumulatedTime>= 1.0){
            currentFPS = frameCount / accumulatedTime;
            accumulatedTime = 0.0;
            frameCount = 0.0;
        }

        // zu große Zeitsprünge vermeiden
        lastDelta = std::min(rawDelta, maxDelta);

        // Delta Zeit berechnen
        smoothedDelta = smoothing * smoothedDelta + (1.0 - smoothing) * lastDelta;

        return lastDelta;
    }

    

    // Gibt FPS und Delta aus, ohne die Schleifenlogik zu stören
    void printStats() const{
        std::cout << "FPS:"<< currentFPS << "| Delta:" << lastDelta << " sec\n";
    }

    [[nodiscard]] double fps() const {
        return currentFPS;
    }

    [[nodiscard]] double getSmoothedDelta() const {
        return smoothedDelta;
    }

private:
    using Clock = std::chrono::steady_clock;
    static constexpr double maxDelta = 0.05;
    static constexpr double targetFrameTime = 1.0 / 60.0;
    static constexpr double smoothing = 0.9f;

    Clock::time_point lastFrame = Clock::now();

    double lastDelta = targetFrameTime;
    double smoothedDelta = targetFrameTime;
    double accumulatedTime = 0.0;
    double currentFPS = 0.0;

    std::uint64_t frameCount = 0;
    bool firstFrame = true;
};

#endif