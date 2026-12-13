#include <vector>
#include <memory>
#include "core/Scene.hpp"
#include "core/SceneFactory.hpp"


#include "utils/RessourceManager.hpp"

#include "objects/Empty.hpp"
#include "effects/EmptyEffect.hpp"

// Empty Scene
std::unique_ptr<Scene> SceneFactory::createEmptyScenes(){
    auto scene = std::make_unique<Scene>();

    scene->addEffect(createEmptyEffect({1,0,0},{0.0,5.0}));
    scene->addEffect(createEmptyEffect({0,1,0},{5.0,5.0}));
    scene->addEffect(createEmptyEffect({0,0,1},{10.0,5.0}));
    scene->addEffect(createEmptyEffect({1,0,1},{15.0,10.0}));
    scene->addEffect(createEmptyEffect({1,1,0},{25.0,3.0}));
    scene->addEffect(createEmptyEffect({1,1,1},{28.0,10.0}));
    scene->addEffect(createEmptyEffect({0.5,0,0},{38.0,3.0}));
    scene->addEffect(createEmptyEffect({0.26,0.33,0.56},{41.0,19.0}));
    return scene;
}


std::unique_ptr<Effect> SceneFactory::createEmptyEffect(glm::vec3 color, TimeRange timeRange){

    auto empty = std::make_unique<Empty>();
    auto emptyEffect = std::make_unique<EmptyEffect>(std::move(empty),timeRange, color);
    return emptyEffect;
}