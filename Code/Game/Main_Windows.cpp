#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>			// #include this (massive, platform-specific) header in VERY few places (and .CPPs only)
#include <math.h>
#include <cassert>
#include <crtdbg.h>

				
// Include basic OpenGL constants and function declarations
#include <Engine/Core/Vertex.hpp>	// Include our own Vertex struct definition
#include "Game/App.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
// #SD1ToDo: Later we will move this useful macro to a more central place, e.g. Engine/Core/EngineCommon.hpp
//
#define UNUSED(x) (void)(x);


//-----------------------------------------------------------------------------------------------
// #SD1ToDo: This will eventually go away once we add a Window engine class later on.
// 
constexpr float CLIENT_ASPECT = 2.0f; // We are requesting a 2:1 aspect (square) window area


//-----------------------------------------------------------------------------------------------
// #SD1ToDo: We will move each of these items to its proper place, once that place is established later on
//	
HDC g_displayDeviceContext = nullptr;				// ...becomes void* Window::m_displayContext

//-----------------------------------------------------------------------------------------------
int WINAPI WinMain( HINSTANCE applicationInstanceHandle, HINSTANCE, LPSTR commandLineString, int )
{
	UNUSED(applicationInstanceHandle);
	UNUSED( commandLineString );

	// CreateOSWindow(applicationInstanceHandle, CLIENT_ASPECT);
	g_app = new App();

	//g_app->Run();
	while (!g_app->IsQuitting())
	{
		g_app->RunFrame();

		
	}

	delete g_app;
	g_app = nullptr;

	return 0;
}


