#include "Game/App.hpp"
#include "Game/Game.hpp"

App* g_app = nullptr;
RandomNumberGenerator* g_rng = new RandomNumberGenerator;
bool g_debugDraw = false;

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
	float deltaSeconds = 1.f/60.f;	// 60 FPS game

	if (m_isPaused)
	{
		deltaSeconds = 0.f;			// Don't update anything if we're paused
	}

	if (m_isSlowMo)
	{ 
		deltaSeconds *= 0.1f;		// Slow motion
	}

	if (m_pauseAfterNextUpdate)
	{
		m_isPaused = true;
		m_pauseAfterNextUpdate = false;
	}

	Update(deltaSeconds);
	Render();
}

bool App::IsQuitting() const
{
	return m_isQuitting;
}

void App::BeginInputFrame()
{
	for (int i = 0; i < 256; i++)
	{
		keyDownLastFrame[i] = keyCurrentlyDown[i];
	}
}

void App::Update(float deltaSeconds)
{
	
	UpdateInputFromKeyboard();
	m_game->Update(deltaSeconds);
}

void App::Render() const
{
	Rgba8 clearColor{ 0 , 0 , 0, 255 };				// Black background
	g_engine->m_renderer->ClearScreen(clearColor);
	
	g_engine->m_renderer->BeginCamera(*m_gameCamera);

	m_game->Render();
	g_engine->m_renderer->EndCamera(*m_gameCamera);
}

void App::OnKeyDown(unsigned char keyCode)
{
	keyCurrentlyDown[keyCode] = true;
}

void App::OnKeyUp(unsigned char keyCode)
{
	keyCurrentlyDown[keyCode] = false;
}

bool App::wasKeyJustPressed(unsigned char keyCode)
{
	return keyCurrentlyDown[keyCode] && !keyDownLastFrame[keyCode];
}

bool App::wasKeyJustReleased(unsigned char keyCode)
{
	return !keyCurrentlyDown[keyCode] && keyDownLastFrame[keyCode];
}

bool App::isKeyDown(unsigned char keyCode)
{
	return keyCurrentlyDown[keyCode];
}

bool App::isKeyUp(unsigned char keyCode)
{
	return !keyCurrentlyDown[keyCode];
}

void App::UpdateInputFromKeyboard()
{
	if (wasKeyJustReleased('Q'))		// Q key - Quit the game
	{
		m_isQuitting = true;
	}
	if (wasKeyJustPressed('P'))			// P key - Pause/unpause
	{
		m_isPaused = !m_isPaused;
	}
	if (wasKeyJustPressed('O'))			// O key - Pause after next update
	{ 
		m_isPaused = false;
		m_pauseAfterNextUpdate = true;
	}
	if (g_app->wasKeyJustPressed(119))	// F8 key - Restart the game 
	{
		delete m_game;
		m_game = nullptr;
		m_game = new Game();
	}
	m_isSlowMo = isKeyDown('T');		// T key - Hold for slow motion

	m_game->UpdateInputFromKeyboard();
}