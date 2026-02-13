#include "Game/App.hpp"

#include "Game/Game.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"

//-------------------------------------------------------------------------
App*					g_app = nullptr;
RandomNumberGenerator*	g_rng = new RandomNumberGenerator;
bool					g_debugDraw = false;

//-------------------------------------------------------------------------
App::App()
{
	EngineConfig config;
	config.m_windowConfig.m_clientAspect = 2.f;
	config.m_windowConfig.m_windowTitle = "SD1: Starship";
	g_engine = new Engine(config);

	SubscribeEventCallbackFunction("Quit", App::OnEventQuit);

	m_game = new Game();
}

//-------------------------------------------------------------------------
App::~App()
{
	delete m_game;
	m_game = nullptr;

	delete g_engine;
	g_engine = nullptr;
}

//-------------------------------------------------------------------------
bool App::OnEventQuit(EventArgs& args)
{
	UNUSED(args);

	if (g_app != nullptr)
	{
		g_app->SetIsQuitting();
	}
	return true;
}

//-------------------------------------------------------------------------
void App::SetIsQuitting()
{
	m_isQuitting = true;
}

//-------------------------------------------------------------------------
void App::RunFrame()
{
	float timeNow = (float)GetCurrentTimeSeconds();
	float deltaSeconds = timeNow - m_timeLastFrame;
	deltaSeconds = GetClamped(deltaSeconds, timeNow - m_timeLastFrame, 0.1f);
	m_timeLastFrame = timeNow;

	if (m_isPaused)
	{
		deltaSeconds = 0.f;	
	}

	if (m_isSlowMo)
	{ 
		deltaSeconds *= 0.1f;		
	}

	if (m_pauseAfterNextUpdate)
	{
		m_isPaused = true;
		m_pauseAfterNextUpdate = false;
	}
	
	g_engine->BeginFrame();
	Update(deltaSeconds);
	Render();
	g_engine->EndFrame();
}

//-------------------------------------------------------------------------
bool App::IsQuitting() const
{
	return m_isQuitting;
}

//-------------------------------------------------------------------------
void App::Update(float deltaSeconds)
{
	UpdateInputFromKeyboard(deltaSeconds);
	UpdateInputFromController(deltaSeconds);
	m_game->Update(deltaSeconds);
}

//-------------------------------------------------------------------------
void App::Render() const
{
	Rgba8 clearColor{ 0 , 0 , 0, 255 };				// Black background
	g_engine->m_renderer->ClearScreen(clearColor);
	
	m_game->Render();
}

//-------------------------------------------------------------------------
void App::UpdateInputFromController(float deltaSeconds)
{
	m_game->UpdateInputFromController(deltaSeconds);
}

//-------------------------------------------------------------------------
void App::UpdateInputFromKeyboard(float deltaSeconds)
{
	m_isSlowMo = g_engine->m_input->isKeyDown('T');

	if (g_engine->m_input->wasKeyJustPressed('P'))			 // P key - Pause/un-pause
	{
		m_isPaused = !m_isPaused;
	}
	if (g_engine->m_input->wasKeyJustPressed('O'))			// O key - Pause after next update
	{ 
		m_isPaused = false;
		m_pauseAfterNextUpdate = true;
	}
	if (g_engine->m_input->wasKeyJustPressed(119))			// F8 key - Restart the game 
	{
		delete m_game;
		m_game = nullptr;
		m_game = new Game();
	}
	m_game->UpdateInputFromKeyboard(deltaSeconds);
}