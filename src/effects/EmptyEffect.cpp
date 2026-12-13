#include "objects/Empty.hpp"
#include "effects/EmptyEffect.hpp"

EmptyEffect::EmptyEffect(std::unique_ptr<Empty> empty, double startTime, double duration)
:Effect(startTime, duration), empty(std::move(empty)){

}

void EmptyEffect::onUpdate(const TimeContext& timeContext){
    empty->update(timeContext.deltaTime);
}

void EmptyEffect::onRender(double sceneTime){
    empty->render();
}