#include "Game/App.hpp"
#include "Game/Game.hpp"

//App* g_app = nullptr;
//Game* m_game = nullptr;

App::App()
{
	//g_engine = new Engine();
	//m_game = new Game();

}


App::~App()
{
	//delete m_game;
	//delete g_app;
	//m_game = nullptr;
	//g_app = nullptr;
}

bool App::isKeyDown(unsigned char keyCode)
{
	return m_keyCurrentlyDown[keyCode];
}

bool App::WasKeyJustPressed(unsigned char keyCode)
{
	return (m_keyCurrentlyDown[keyCode] && !m_keyDownLastFrame[keyCode]);
}

void App::Update(float deltaSeconds)
{

}

void App::Render()
{

}

void App::Run()
{

}