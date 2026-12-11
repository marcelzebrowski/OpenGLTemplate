#ifndef DEMOAPP_HPP
#define DEMOAPP_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "utils/MarcelsTimer.hpp"
#include "utils/AudioManager.hpp"
#include "core/ViewportHandler.hpp"
#include "core/SceneManager.hpp"

class DemoApp {

    private:
        ViewportHandler viewportHandler;
        AudioManager audioManager;
        MarcelsTimer timer;
		SceneManager sceneManger;

    private: 
        void initLogger();
        void initRessource();
        void processInput(GLFWwindow *window);
    public:
        DemoApp();
        void run();

};
#endif