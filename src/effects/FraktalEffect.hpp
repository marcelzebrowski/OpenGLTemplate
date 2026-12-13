#ifndef FRAKTALEFFECT_HPP
#define FRAKTALEFFECT_HPP
#include <memory>
#include "core/Effect.hpp"
#include "objects/Fraktal.hpp"
class FraktalEffect : public Effect{
private:
    double frakValue = 0.0;
    std::unique_ptr<Fraktal> fraktal;
public:
    FraktalEffect(std::unique_ptr<Fraktal> fraktal, double startTime, double duration);
protected:
    void onUpdate(double deltaTime, double localTime) override;
    void onRender(double sceneTime) override;

};
#endif