#include "core/Effect.hpp"
#include "TimeContext.hpp"
#include <spdlog/spdlog.h>

Effect::Effect(TimeRange timeRange):timeRange(timeRange){
}

void Effect::update(const TimeContext &timeContext){

    // Effekt startet
    if(timeRange.justStarted(timeContext)){
        spdlog::debug("{} started at {:.3f}s", getDebugInfo(), timeContext.time);
    }
    // Effekt endet
    if(timeRange.justFinished(timeContext)){
        spdlog::debug("{} finished at {:.3f}s", getDebugInfo(), timeContext.time);
    }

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

std::string Effect::getDebugInfo() const{
    return "Effect";
}

const TimeRange& Effect::getTimeRange() const{
    return timeRange;
}
