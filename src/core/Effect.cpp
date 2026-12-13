#include "core/Effect.hpp"

Effect::Effect(double startTime, double duration):timeRange(startTime,duration){
}

void Effect::update(double sceneTime, double deltaTime){

    if(!timeRange.isActive(sceneTime)){
        return;
    }

    onUpdate(deltaTime, timeRange.localTime(sceneTime));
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