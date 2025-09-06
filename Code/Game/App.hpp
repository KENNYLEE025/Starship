#pragma once
#include <Engine/Core/Engine.hpp>

extern Engine* g_engine;
//bool g_pauseAfterNextUpdate = false;
//bool g_isPaused = false;
//bool g_isQuitting = false;
//bool g_isSlowMo = false;

class App
{
private:
	bool m_keyCurrentlyDown[256];
	bool m_keyDownLastFrame[256];



public:
	App();
	~App();

	bool isKeyDown(unsigned char keyCode);
	bool WasKeyJustPressed(unsigned char keyCode);

	void Update(float deltaSeconds);
	void Render();
	void Run();

};