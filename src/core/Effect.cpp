#include "core/Effect.hpp"
#include "TimeContext.hpp"

Effect::Effect(double startTime, double duration):timeRange(startTime,duration){
}

void Effect::update(const TimeContext &timeContext){

    if(!timeRange.isActive(timeContext.time)){
        return;
    }


    // Die Szenenzeit wird in die lokale Effektzeit umgerechnet,
    // damit jeder Effekt unabhängig von seiner Startzeit bei 0 beginnt.
    // deltaTime bleibt dabei unverändert.
    TimeContext localContext{timeRange.localTime(timeContext.time), timeContext.deltaTime};

    onUpdate(localContext);
}

void Effect::render(double sceneTime){

    if(!timeRange.isActive(sceneTime)){
        return;
    }

    onRender(timeRange.localTime(sceneTime));
}

bool Effect::isFinished(double sceneTime) const{
    return timeRange.isFinished(sceneTime);
}

float Effect::getAlpha() const{
    return alpha;
}

void Effect::setAlpha(float a){
    alpha = a;
}

void Effect::setMatrices(const glm::mat4& projection, const glm::mat4& view, const glm::mat4& model){
    this->projection = projection;
    this->view = view;
    this->model = model;
}

void Effect::setProjectionMatrix(const glm::mat4& projection){
    this->projection = projection;
}