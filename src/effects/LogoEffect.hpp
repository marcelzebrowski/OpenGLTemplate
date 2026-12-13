#ifndef LOGOEFFECT_HPP
#define LOGOEFFECT_HPP
#include <memory>
#include "render/PictureAnimatorManager.hpp"
#include "core/Effect.hpp"

class LogoEffect : public Effect {
private:
    std::unique_ptr<PictureAnimatorManager> pictureAnimatorManager;
public:
    LogoEffect(std::unique_ptr<PictureAnimatorManager> pictureAnimatorManager, double startTime, double duration);

protected:
    void onUpdate(const TimeContext& timeContext) override;
    void onRender(double sceneTime) override;

};

#endif
