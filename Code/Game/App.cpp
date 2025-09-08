#include "Game/App.hpp"

App::App()
{
	Engine* g_engine = new Engine();
	// TODO: Game* m_game = new Game(this);
}

App::~App()
{
	//TODO: delete game and set game to nullptr
	delete g_engine;
	g_engine = nullptr;
}

