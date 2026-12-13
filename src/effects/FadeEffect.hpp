#ifndef FADEEFFECT_HPP
#define FADEEFFECT_HPP
#include <memory>
#include "core/Effect.hpp"


class FadeEffect : public Effect{
private:
    std::unique_ptr<Effect> innerEffect;
    bool fadeIn;
    double fadeTime;


public:
    FadeEffect(std::unique_ptr<Effect> innerEffect, double startTime, double fadeTime, bool fadeIn);

protected:
    void onUpdate(double deltaTime, double localTime) override;
    void onRender(double localTime) override;

public:
    bool isFinished(double sceneTime) const;
};

#endif