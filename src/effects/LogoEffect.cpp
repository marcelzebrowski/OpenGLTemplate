#include "effects/LogoEffect.hpp"


LogoEffect::LogoEffect(std::unique_ptr<PictureAnimatorManager> pictureAnimatorManager, 
    double startTime, double duration)
    : Effect(startTime, duration), pictureAnimatorManager(std::move(pictureAnimatorManager)){
}


void LogoEffect::onUpdate(double deltaTime, double elapsed){
    pictureAnimatorManager->update(deltaTime, &projection);
}

void LogoEffect::onRender(double sceneTime){
    pictureAnimatorManager->render();
}
