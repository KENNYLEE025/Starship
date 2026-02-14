#include "Game/App.hpp"

#include "Game/Game.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <Engine/Core/ErrorWarningAssert.hpp>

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
	double dt = Clock::GetSystemClock().GetDeltaSeconds();
	double maxDt = Clock::GetSystemClock().m_maxDeltaSeconds;

	g_engine->BeginFrame();
	Update();
	Render();
	g_engine->EndFrame();
}

//-------------------------------------------------------------------------
bool App::IsQuitting() const
{
	return m_isQuitting;
}

//-------------------------------------------------------------------------
void App::Update()
{
	UpdateInputFromKeyboard();
	UpdateInputFromController();
	m_game->Update();
}

//-------------------------------------------------------------------------
void App::Render() const
{
	Rgba8 clearColor{ 0 , 0 , 0, 255 };				// Black background
	g_engine->m_renderer->ClearScreen(clearColor);
	
	m_game->Render();
}

//-------------------------------------------------------------------------
void App::UpdateInputFromController()
{
	m_game->UpdateInputFromController();
}

//-------------------------------------------------------------------------
void App::UpdateInputFromKeyboard()
{
	/*if (g_engine->m_input->isKeyDown('T'))
	{
		m_game->m_gameClock.SetTimeScale(0.1);
	}
	else
	{
		m_game->m_gameClock.SetTimeScale(1.0);
	}*/

	double sysDt = Clock::GetSystemClock().GetDeltaSeconds();
	double gameDt = m_game->m_gameClock.GetDeltaSeconds();
	DebuggerPrintf("sysDt=%g  gameDt=%g  sysFrames=%d\n",
		sysDt, gameDt, Clock::GetSystemClock().GetFrameCount());

	if (g_engine->m_input->wasKeyJustPressed('P'))			 // P key - Pause/un-pause
	{
		m_game->m_gameClock.TogglePause();
	}
	if (g_engine->m_input->wasKeyJustPressed('O'))			// O key - Pause after next update
	{ 
		m_game->m_gameClock.SingleStepFrame();
	}
	if (g_engine->m_input->wasKeyJustPressed(119))			// F8 key - Restart the game 
	{
		delete m_game;
		m_game = nullptr;
		m_game = new Game();
	}
	m_game->UpdateInputFromKeyboard();
}