// Main.cpp
#include "../DXFramework/System.h"
#include "App1.h"
#include "res/src/AppConfiguration.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR pScmdline, int iCmdshow)
{
	App1* app = new App1();
	System* system;

	// Create the system object.
	system = new System(app, SCREEN_WIDTH, SCREEN_HEIGHT, true, ENABLE_FULLSCREEN);

	// Initialize and run the system object.
	system->run();

	// Shutdown and release the system object.
	delete system;
	system = 0;

	return 0;
}
