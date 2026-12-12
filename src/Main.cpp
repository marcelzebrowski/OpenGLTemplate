#include "DemoApp.hpp"
#include <spdlog/spdlog.h>

int main(void) {
	try{
		DemoApp{}.run();
		return EXIT_SUCCESS;
	}catch(const std::runtime_error& e){
		spdlog::error("Application error {}", e.what());
		return EXIT_FAILURE;
	}
}