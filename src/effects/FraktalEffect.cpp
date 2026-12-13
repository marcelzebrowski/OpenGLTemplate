#include "objects/Fraktal.hpp"
#include "effects/FraktalEffect.hpp"

FraktalEffect::FraktalEffect(std::unique_ptr<Fraktal> fraktal, double startTime, double duration):Effect(startTime,duration), fraktal(std::move(fraktal)){
}

void FraktalEffect::onUpdate(double deltaTime, double localTime){
    frakValue += deltaTime;
    fraktal->update(frakValue);
}

void FraktalEffect::onRender(double sceneTime){
    fraktal->render(alpha);
}
