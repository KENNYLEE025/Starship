#pragma once
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

class Game;
class App;
class Camera;

extern App* g_app;
extern RandomNumberGenerator* g_rng;
extern bool g_debugDraw;


class App
{
public:
	App();
	~App();

	void RunFrame();
	void Update(float deltaSeconds);
	void Render() const;

	void SetIsQuitting();
	bool IsQuitting() const;

	void BeginInputFrame();

	void OnKeyDown(unsigned char keyCode);
	void OnKeyUp(unsigned char keyCode);

	bool wasKeyJustPressed(unsigned char keyCode);
	bool wasKeyJustReleased(unsigned char keyCode);
	bool isKeyDown(unsigned char keyCode);
	bool isKeyUp(unsigned char keyCode);

	void UpdateInputFromKeyboard();

private:
	bool keyCurrentlyDown[256] = {};
	bool keyDownLastFrame[256] = {};

public:
	Game* m_game = nullptr;
	Camera* m_gameCamera = nullptr;

	bool m_isQuitting = false;
	bool m_isPaused = false;
	bool m_isSlowMo = false;	
	bool m_pauseAfterNextUpdate = false;
		
};