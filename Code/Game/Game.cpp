#include "Game.hpp"

Game::Game(App* owner)
{
	//TODO: CHECK TO ENSURE THAT PARAMETERS ARE CORRECT
	//m_game = new Game();
}

Game::~Game()
{
	//TODO: CHECK IF THIS IS CORRECT
	//delete m_game;
	//m_game = nullptr;
}

void Game::Startup()
{
	// TODO - UNCOMMENT AFTER REFACTORING
	/*
	Vec2 worldCenter(WORLD_CENTER_X * 0.5f, WORLD_CENTER_Y * 0.5f);
	m_playerShip = new Playership(this, worldCenter);

	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		SpawnRandomAsteroid();
	}
*/
}

// TODO - UNCOMMENT AFTER REFACTORING
//void Game::Update(float deltaSeconds)
//{
//
//	UpdateEntities(deltaSeconds);
//	CheckBulletsVsAsteroids();
//	CheckAsteroidsVsShips();
//	DeleteGarbageEntities();
//	
//}

void Game::Render() const
{
	// TODO - UNCOMMENT AFTER REFACTORING
	/*RenderEntities();
	if (g_debugDraw)
	{
		DebugRenderEntities();
	}
	DebugDrawRing( Vec2 (50.f, 20,f), 10.f, 2.f, Rgba8(255,100,0));
	*/
}

void Game::Shutdown()
{
	//TODO - UNCOMMENT AFTER REFACTORING
	/*
	delete m_playerShip;
	*/
}

void Game::RenderEntities() const
{
	// TODO - UNCOMMENT AFTER REFACTORING
	/*
	
	//Draw bullets
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet const* bullet = m_bullets[bulletIndex];
		if (bullet)
		{
			bullet->Render();
		}
	}

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid const* asteroid = m_asteroids[asteroidIndex];
		if (asteroid)
		{
			asteroid->Render();
		}
		
	}

	if (m_playerShip)
	{
		
	}
	*/
}
