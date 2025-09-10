#include "Game/App.hpp"
#include "Game/Game.hpp"

App* g_app = nullptr;

App::App()
{
	g_engine = new Engine();
	m_game = new Game();
	m_gameCamera = new Camera();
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
	float deltaSeconds = 1.f/60.f;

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
	m_game->Update(deltaSeconds);
}

void App::Render() const
{
	Rgba8 clearColor{ 0 , 0 , 0, 255 };
	g_engine->m_renderer->ClearScreen(clearColor);
	
	g_engine->m_renderer->BeginCamera(*m_gameCamera);
	m_game->Render();
	g_engine->m_renderer->EndCamera(*m_gameCamera);
}

void App::OnKeyDown(unsigned char keyCode)
{
	if (keyCode == 'Q')
	{
		m_isQuitting = true;
	}
	else if (keyCode == 'P')
	{
		m_isPaused = !m_isPaused;
	}
	else if (keyCode == 'O')
	{
		m_isPaused = false;
		m_isSlowMo = !m_isSlowMo;
	}
	else if (keyCode == 'T')
	{
		m_isSlowMo = true;
	}
	else if (keyCode == 'I')
	{
		// Debug: Spawn an asteroid at random position

	}

}

void App::OnKeyUp(unsigned char keyCode)
{
	if (keyCode == 'T')
	{
		m_isSlowMo = false;
	}
}