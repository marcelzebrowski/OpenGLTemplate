#include "objects/Empty.hpp"
#include "effects/EmptyEffect.hpp"
#include <spdlog/spdlog.h>

EmptyEffect::EmptyEffect(std::unique_ptr<Empty> empty, TimeRange timeRange, glm::vec3 color)
:Effect(timeRange), empty(std::move(empty)),color(color){

}

void EmptyEffect::onUpdate(const TimeContext& timeContext){
    empty->update(timeContext.deltaTime);
}

void EmptyEffect::onRender(double localTime){
    empty->render(color);
}

std::string EmptyEffect::getDebugInfo() const{
    return fmt::format("EmptyEffect RGB({:.2f}, {:.2f}, {:.2f})", color.r, color.g, color.b);
}