#ifndef EFFECT_HPP
#define EFFECT_HPP
#include <glm/glm.hpp>
#include "TimeRange.hpp"

class Effect {
protected:
    TimeRange timeRange;
    float alpha = 1.0f;
    glm::mat4 projection, model, view;
protected:
    virtual void onUpdate(double deltaTime, double localTime) = 0; // abstract
    virtual void onRender(double sceneTime) = 0;
public:
    Effect(double startTime, double duration);
    virtual ~Effect() = default;

    virtual void update(double sceneTime, double deltaTime);
    virtual void render(double sceneTime);
    virtual bool isFinished(double sceneTime) const;

    void setAlpha(float a);
    float getAlpha() const;
    virtual void setMatrices(const glm::mat4& projection, const glm::mat4& view, const glm::mat4& model);
    virtual void setProjectionMatrix(const glm::mat4& projection);
};
#endif