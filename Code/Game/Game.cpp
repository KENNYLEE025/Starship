#include "Game.hpp"

Game::Game(App* owner)
{
	//CHECK TO ENSURE THAT PARAMETERS ARE 
	//m_game = new Game();
}

Game::~Game()
{
	//delete m_game;
	//m_game = nullptr;
}

void Game::Startup()
{
	// DONE - UNCOMMENT AFTER REFACTORING
	/*
	Vec2 worldCenter(WORLD_CENTER_X * 0.5f, WORLD_CENTER_Y * 0.5f);
	m_playerShip = new Playership(this, worldCenter);

	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		SpawnRandomAsteroid();
	}
*/
}

// DONE - UNCOMMENT AFTER REFACTORING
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
	// DONE - UNCOMMENT AFTER REFACTORING
	/*RenderEntities();
	if (g_debugDraw)
	{
		DebugRenderEntities();
	}
	DebugDrawRing( Vec2 (50.f, 20,f), 10.f, 2.f, Rgba8(255,100,0));
	*/
}

void Game::RenderEntities() const
{
	// DONE - UNCOMMENT AFTER REFACTORING
	/*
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
