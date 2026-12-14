#include "core/Scene.hpp"
#include "TimeContext.hpp"

Scene::Scene():sceneTime(0.0),sceneDuration(0.0){
}

void Scene::update(double deltaTime){
    sceneTime += deltaTime;

    TimeContext timeContext{sceneTime, deltaTime};

    for(auto& effect : effects){
        effect->update(timeContext);
    }
}

void Scene::render(){
    if(!isFinished()){
        for(auto& effect : effects){
            effect->render(sceneTime);
        }
    }
}

bool Scene::isFinished() const {
    for(const auto& effect : effects){
        if(!effect->isFinished(sceneTime)){
            return false;
        }
    }

    return true; // all effects are done
}


void Scene::addEffect(std::unique_ptr<Effect> effect){
    sceneDuration = std::max(sceneDuration, effect->getTimeRange().getEndTime());
    effects.push_back(std::move(effect));
}

double Scene::getDuration() const {
    return sceneDuration;
}

double Scene::getElapsedTime() const { 
    return sceneTime;
}

double Scene::getRemainingTime() const {
     return std::max(0.0,getDuration() - getElapsedTime());
}