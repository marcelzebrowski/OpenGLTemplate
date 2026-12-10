#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>
#include "utils/MarcelsTimer.hpp"
#include "utils/AudioManager.hpp"
#include "core/SceneFactory.hpp"
#include "core/ViewportHandler.hpp"
#include "core/SceneManager.hpp"

ViewportHandler viewportHandler;
AudioManager audioManager;

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
	}
}

void initRessource(){
	// hier mit dem RessourceManger Shader und Texturen laden
}

void initLogger(){
	spdlog::set_level(spdlog::level::debug);              // im Debug-Build alles sehen
    spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");     // Zeit, Level farbig, Message
}

int main(void) {

	initLogger();

	// initialize and configure
	glfwInit();

	int count;
	GLFWmonitor** monitors = glfwGetMonitors(&count);
	GLFWmonitor* monitor;
	if(count > 0){
		monitor = monitors[0];
	} else {
		monitor = glfwGetPrimaryMonitor();
	}
	 
	
	const GLFWvidmode* mode = glfwGetVideoMode(monitor);

	if(!mode){
		spdlog::error("Failed to get Video Mode");
		return -1;
	}

	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	#ifdef __APPLE__
   		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	#endif

	// create window
	GLFWwindow* window;

	#ifndef NDEBUG
		// Debug-Modus: Windowed
		window = glfwCreateWindow(1920, 1080, "Final First 2026", NULL, NULL);
	#else
		// Release-Modus: Fullscreen
		glfwWindowHint(GLFW_AUTO_ICONIFY, GLFW_FALSE);
		window = glfwCreateWindow(mode->width, mode->height, "Final First 2026", monitor, NULL);
	#endif


	if (window == NULL){
		spdlog::error("Failed to create GLFW window");
		glfwTerminate();
		return -1;
	}else {
		spdlog::info("width: {} height: {}", mode->width, mode->height);		
	}
	
	glfwMakeContextCurrent(window);

	// load all opengl function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
		spdlog::error("Failed to initialize GLAD");
		return -1;
	}

	// configure mouse
	#ifdef NDEBUG
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	#endif

	audioManager.playMusic("sound/m4rc0-they-live.mp3");

	glfwSwapInterval(1); 

	glEnable(GL_DEPTH_TEST);

	{
		MarcelsTimer timer;
		SceneManager sceneManger;

		initRessource();
		
		// initial window registration
		viewportHandler.registerWithWindow(window);

		int width, height;
		glfwGetFramebufferSize(window, &width,&height);
		viewportHandler.framebufferSizeCallBack(width,height);

		sceneManger.addScene(SceneFactory::createEmptyScene());

		while(!glfwWindowShouldClose(window)){
			const double delta = timer.delta();

			processInput(window);

			audioManager.update();

			glClearStencil(0);
			glClearColor(0.1f,0.1f,0.1f,1.0f);
			glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT| GL_STENCIL_BUFFER_BIT);
			
			sceneManger.update(delta);
			sceneManger.render();

			glfwSwapBuffers(window);
			glfwPollEvents();

			if(sceneManger.allFinished()){
				spdlog::info("SceneManager meldet alle Szenen als fertig. Programm wird beendet.");
				break;
			}
		}
	}
	
	glfwTerminate();

	audioManager.stopMusic();
	return 0;
}