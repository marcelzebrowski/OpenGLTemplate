#include <vector>
#include <memory>
#include "core/Scene.hpp"
#include "core/SceneFactory.hpp"


#include "utils/RessourceManager.hpp"

#include "objects/Empty.hpp"
#include "effects/EmptyEffect.hpp"
#include "render/Colors.hpp"

// Empty Scene
std::unique_ptr<Scene> SceneFactory::createEmptyScenes(){
    auto scene = std::make_unique<Scene>();

    scene->addEffect(createEmptyEffect(Colors::Black,{0.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Blue,{5.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Cyan,{10.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Gray,{15.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Green,{20.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Magenta,{25.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Orange,{30.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Red,{35.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::White,{40.0,5.0}));
    scene->addEffect(createEmptyEffect(Colors::Yellow,{45.0,-1.0}));
    return scene;
}


std::unique_ptr<Effect> SceneFactory::createEmptyEffect(glm::vec3 color, TimeRange timeRange){
    auto empty = std::make_unique<Empty>();
    auto emptyEffect = std::make_unique<EmptyEffect>(std::move(empty),timeRange, color);
    return emptyEffect;
}