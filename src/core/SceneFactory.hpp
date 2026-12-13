#ifndef SCENEFACTORY_HPP
#define SCENEFACTORY_HPP
#include <memory>
#include "core/Scene.hpp"
#include "core/Effect.hpp"
#include <glad/glad.h>

class SceneFactory{
public:

    static std::unique_ptr<Scene> createEmptyScenes();
private:
    static std::unique_ptr<Effect> createEmptyEffect(glm::vec3 color, TimeRange timeRange);

};
#endif