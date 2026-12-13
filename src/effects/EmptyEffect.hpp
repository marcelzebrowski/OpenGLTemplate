#ifndef EMPTYEFFECT_HPP
#define EMPTYFFECT_HPP
#include <memory>
#include "core/Effect.hpp"
#include "objects/Empty.hpp"
#include "core/TimeContext.hpp"

class EmptyEffect : public Effect{
private:
    std::unique_ptr<Empty> empty;
    glm::vec3 color;
public:
    EmptyEffect(std::unique_ptr<Empty> empty, TimeRange timeRange, glm::vec3 color);

protected:
    void onUpdate(const TimeContext& timeContext) override;
    void onRender(double localTime) override;
    std::string getDebugInfo() const override;

};

#endif