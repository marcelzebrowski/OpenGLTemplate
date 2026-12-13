#ifndef EMPTY_H
#define EMPTY_H

#include "utils/GLErrorCheck.hpp"
#include <glm/glm.hpp>

class Empty {
private:

    
public:
    Empty();
    ~Empty();
    void update(float delta);
    void render(const glm::vec3& color);
};

#endif