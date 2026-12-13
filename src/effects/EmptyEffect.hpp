#ifndef EMPTYEFFECT_HPP
#define EMPTYFFECT_HPP
#include <memory>
#include "core/Effect.hpp"
#include "objects/Empty.hpp"


class EmptyEffect : public Effect{
private:
    std::unique_ptr<Empty> empty;
public:
    EmptyEffect(std::unique_ptr<Empty> empty, double startTime, double duration);

protected:
    void onUpdate(double deltaTime, double localTime) override;
    void onRender(double sceneTime) override;

};

#endif