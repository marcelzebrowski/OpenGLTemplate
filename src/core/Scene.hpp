#ifndef SCENE_HPP
#define SCENE_HPP
#include <memory>
#include <vector>
#include "core/Effect.hpp"

class Scene {
protected:
    std::vector<std::unique_ptr<Effect>> effects;
    double sceneTime;
public:
    Scene();
    void addEffect(std::unique_ptr<Effect> effect);
    void update(double deltaTime);
    void render();
    bool isFinished() const;

};
#endif
