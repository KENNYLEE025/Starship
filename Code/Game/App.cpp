#include "Game/App.hpp"
#include "Game.hpp"
App* g_app = nullptr;

App::App()
{
	Engine* g_engine = new Engine();
	Game* m_game = new Game();
	Camera* m_gameCamera = new Camera();
}

App::~App()
{
	delete m_gameCamera;
	m_gameCamera = nullptr;
	
	delete m_game;
	m_game = nullptr;

	delete g_engine;
	g_engine = nullptr;
	
}

void App::SetIsQuitting()
{
	m_isQuitting = true;
}

void App::RunFrame()
{
	float deltaSeconds = 0.016f;
	if (m_isPaused)
		deltaSeconds = 0.f; // Don't update anything if we're paused
	if (m_isSlowMo)
		deltaSeconds *= 0.1f; // Slow motion!
	Update(deltaSeconds);
	Render();
	
}

bool App::IsQuitting() const
{
	return m_isQuitting;
}

void App::Update(float deltaSeconds)
{
	
}

void App::Render() const
{
	
}