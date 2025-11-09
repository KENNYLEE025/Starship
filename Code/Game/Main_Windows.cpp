#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>			// #include this (massive, platform-specific) header in VERY few places (and .CPPs only)
			
// Include basic OpenGL constants and function declarations
#include "Game/App.hpp"
#include "Engine/Core/Engine.hpp"

//-----------------------------------------------------------------------------------------------
// #SD1ToDo: Later we will move this useful macro to a more central place, e.g. Engine/Core/EngineCommon.hpp
//
#define UNUSED(x) (void)(x);

//-----------------------------------------------------------------------------------------------
int WINAPI WinMain( HINSTANCE applicationInstanceHandle, HINSTANCE, LPSTR commandLineString, int )
{
	UNUSED(applicationInstanceHandle);
	UNUSED( commandLineString );

	g_app = new App();

	while (!g_app->IsQuitting())
	{
		g_app->RunFrame();
	}

	delete g_app;
	g_app = nullptr;

	return 0;
}