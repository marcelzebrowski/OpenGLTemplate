#ifndef TIMERANGE_HPP
#define TIMERANGE_HPP

#include <limits>
#include "TimeContext.hpp"

struct TimeRange {
    double start = 0.0;
    double duration = -1.0; // Dauer -1 = unlimited

    bool isInfinite() const {
        return duration < 0.0;
    }

    bool hasStarted(double time) const {
        return time >= start;
    }

    bool isFinished(double time) const {
        return !isInfinite() && time >= start + duration;
    }

    bool isActive(double time) const {
        return hasStarted(time) && !isFinished(time);
    }

    double localTime(double time) const { // elapsed time since start time
        return time - start;
    }

    bool justStarted(const TimeContext& context) const{
        const double currentTime = context.time;
        const double previousTime = currentTime - context.deltaTime;

        if(previousTime == 0.0 && start == 0.0){
            return true;
        }

        return !hasStarted(previousTime) && hasStarted(currentTime);
    }

    bool justFinished(const TimeContext& context) const{
        const double currentTime = context.time;
        const double previousTime = currentTime - context.deltaTime;
        return !isFinished(previousTime) && isFinished(currentTime);
    }

    double getEndTime() const{
        return isInfinite()?std::numeric_limits<double>::infinity() : start + duration;
    }
};

#endif