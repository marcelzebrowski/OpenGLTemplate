#include <iostream>
#include <algorithm>
#include "effects/FadeEffect.hpp"

FadeEffect::FadeEffect(std::unique_ptr<Effect> innerEffect, double startTime, double fadeTime, bool fadeIn)
    :   Effect(startTime, -1.0), // no automatic end 
        innerEffect(std::move(innerEffect)), 
        fadeIn(fadeIn),
        fadeTime(fadeTime){
}

void FadeEffect::onUpdate(double deltaTime, double localTime){

    innerEffect->update(localTime, deltaTime);
}

void FadeEffect::onRender(double sceneTime){

    const double t = fadeTime > 0.0 
        ? std::clamp(sceneTime / fadeTime, 0.0, 1.0) 
        : 1.0;
    const float myAlpha = fadeIn ? t : (1.0 - t);

    innerEffect->setAlpha(myAlpha);
    innerEffect->render(sceneTime);

}

bool FadeEffect::isFinished(double sceneTime) const{
    return innerEffect->isFinished(sceneTime);
}