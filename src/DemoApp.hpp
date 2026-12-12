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
        SceneManager sceneManager;
        ViewportHandler viewportHandler;
        AudioManager audioManager;
        MarcelsTimer timer;
        GLFWwindow* window;

    private: 
        void initLogger();
        void initRessource();
        void processInput(GLFWwindow *window);
        void createWindow();
        void runLoop();

    public:
        DemoApp();
        ~DemoApp();
        void run();

};
#endif
