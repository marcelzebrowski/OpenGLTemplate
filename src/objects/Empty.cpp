#include "objects/Empty.hpp"

Empty::Empty(){
}

Empty::~Empty(){
}

void Empty::update(float delta){
}

void Empty::render(const glm::vec3& color){
    glClearColor(color.r, color.g, color.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}