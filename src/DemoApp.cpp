#include "DemoApp.hpp"
#include "core/SceneFactory.hpp"
#include <spdlog/spdlog.h>
#include <stdexcept>


DemoApp::DemoApp(){
	initLogger();
	if(glfwInit() != GLFW_TRUE){
		throw std::runtime_error("Failed to initialize GLFW");
	}
	createWindow();
	initRessource();
}

DemoApp::~DemoApp(){
	sceneManager.clear();
	glfwTerminate();
}

void DemoApp::initRessource(){
    sceneManager.addScene(SceneFactory::createEmptyScenes());
	sceneManager.addScene(SceneFactory::createEmptyScenes());
}

void DemoApp::createWindow(){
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
		throw std::runtime_error("Failed to ger Video Mode");
	}

	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	#ifdef __APPLE__
   		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	#endif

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
		throw std::runtime_error("Failed to create GLFW window");
	}else {
		spdlog::info("width: {} height: {}", mode->width, mode->height);		
	}
	
	glfwMakeContextCurrent(window);

	// load all opengl function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
		spdlog::error("Failed to initialize GLAD");
		throw std::runtime_error("Failed to initialize GLAD");
	}

	// configure mouse
	#ifdef NDEBUG
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	#endif

	glfwSwapInterval(1);

	// initial window registration
	viewportHandler.registerWithWindow(window);

	int width, height;
	glfwGetFramebufferSize(window, &width,&height);
	viewportHandler.framebufferSizeCallBack(width,height);
}


void DemoApp::run(){

	audioManager.playMusic("sound/share_and_enjoy.mod");

    glEnable(GL_DEPTH_TEST);
	{
		runLoop();
	}
	glDisable(GL_DEPTH_TEST);

	audioManager.stopMusic();

}


void DemoApp::initLogger() {
	spdlog::set_level(spdlog::level::debug);              // im Debug-Build alles sehen
    spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");     // Zeit, Level farbig, Message
}

void DemoApp::processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
	}
}

void DemoApp::runLoop(){
	while(!glfwWindowShouldClose(window)){
		const double delta = timer.delta();

		processInput(window);

		audioManager.update();

		glClearStencil(0);
		glClearColor(0.1f,0.1f,0.1f,1.0f);
		glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT| GL_STENCIL_BUFFER_BIT);

		sceneManager.update(delta);
		sceneManager.render();

		glfwSwapBuffers(window);
		glfwPollEvents();

		if(sceneManager.allFinished()){
			spdlog::info("SceneManager meldet alle Szenen als fertig. Programm wird beendet.");
			break;
		}
	}
}
