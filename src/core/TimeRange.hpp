#ifndef TIMERANGE_HPP
#define TIMERANGE_HPP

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
};

#endif