#include "Game/App.hpp"

#include "Game/Game.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/EventSystem.hpp"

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
	config.m_renderConfig.m_renderType = RenderingType::DIRECTX11;
	g_engine = new Engine(config);

	m_game = new Game();

	SubscribeToEvents();
	AddTextToDevConsole();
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
	// double dt = Clock::GetSystemClock().GetDeltaSeconds();
	// double maxDt = Clock::GetSystemClock().m_maxDeltaSeconds;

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
void App::SubscribeToEvents()
{
	SubscribeEventCallbackFunction("quit", OnEventQuit);
	SubscribeEventCallbackFunction("gamespeed", DevConsole::Command_GameSpeed);
}

//-------------------------------------------------------------------------
void App::Update()
{
	if (g_engine->m_console->GetMode() == OPEN_FULL)
	{
		return;
	}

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

	if (g_engine->m_console)
	{
		AABB2 screenBounds(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
		g_engine->m_console->Render(screenBounds);
		g_engine->m_renderer->BindTexture(nullptr);
	}
}

//-------------------------------------------------------------------------
void App::UpdateInputFromController()
{
	m_game->UpdateInputFromController();
}

//-------------------------------------------------------------------------
void App::AddTextToDevConsole()
{
	Rgba8 infoMinor = g_engine->m_console->COLOR_INFO_MINOR;
	Rgba8 infoMajor = g_engine->m_console->COLOR_INFO_MAJOR;
	if (!g_engine->m_console)
	{
		return;
	}

	g_engine->m_console->AddLine("Type help for a list of commands", infoMinor);
	g_engine->m_console->AddLine("", Rgba8::WHITE);
	g_engine->m_console->AddLine("Player Controls", infoMajor);
	g_engine->m_console->AddLine("W - Thrust", infoMinor);
	g_engine->m_console->AddLine("A/D - Steer Left/Right", infoMinor);
	g_engine->m_console->AddLine("SPACE - Start New Game / Fire Bullet", infoMinor);
	g_engine->m_console->AddLine("", Rgba8::WHITE);
	g_engine->m_console->AddLine("Developer Tools", infoMajor);
	g_engine->m_console->AddLine("F1 - Toggle Debug Mode", infoMinor);
	g_engine->m_console->AddLine("F8 - Restart Game", infoMinor);
	g_engine->m_console->AddLine("T - Slows game down to 0.1x speed", infoMinor);
	g_engine->m_console->AddLine("P - Pause Game", infoMinor);
	g_engine->m_console->AddLine("O - Single-Step Frame", infoMinor);
	g_engine->m_console->AddLine("K - Kill All Enemies", infoMinor);
	g_engine->m_console->AddLine("", Rgba8::WHITE);
	
	EventArgs args;
	g_engine->m_events->FireEvent("help", args);
	g_engine->m_console->AddLine("gamespeed value=<value>", infoMinor);
}

//-------------------------------------------------------------------------
void App::UpdateInputFromKeyboard()
{
	if (g_engine->m_input->isKeyDown('T'))
	{
		m_game->m_gameClock.SetTimeScale(0.1);
	}
	else
	{
		m_game->m_gameClock.SetTimeScale(1.0);
	}

	if (g_engine->m_input->wasKeyJustPressed('P'))			 // P key - Pause/un-pause
	{
		m_game->m_gameClock.TogglePause();
	}
	if (g_engine->m_input->wasKeyJustPressed('O'))			// O key - Pause after next update
	{ 
		m_game->m_gameClock.SingleStepFrame();
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F8))			// F8 key - Restart the game 
	{
		delete m_game;
		m_game = nullptr;
		m_game = new Game();
	}
	m_game->UpdateInputFromKeyboard();
}