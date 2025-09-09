#include "Game.hpp"
#include "PlayerShip.hpp"
#include "GameCommon.hpp"
Game::Game()
{
	Vec2 worldCenter(WORLD_CENTER_X , WORLD_CENTER_Y);
	m_playerShip = new PlayerShip(this,worldCenter);

	/*
	
	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		SpawnRandomAsteroid();
	}

	*/
}

Game::~Game()
{
	delete m_playerShip;
	m_playerShip = nullptr;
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
	RenderEntities();
	
	// TODO - UNCOMMENT AFTER REFACTORING
	/*
	if (g_debugDraw)
	{
		DebugRenderEntities();
	}
	DebugDrawRing( Vec2 (50.f, 20,f), 10.f, 2.f, Rgba8(255,100,0));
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

	
	*/
	m_playerShip->Render();
}

void Game::Update(float deltaSeconds)
{
	
}

void Game::CheckAsteroidsVsShips()
{

}

void Game::CheckAsteroidVsShip(Asteroid& asteroid, PlayerShip& ship)
{
	
}

void Game::UpdateEntities(float deltaSeconds)
{
	//??? m_playerShip->Update(deltaSeconds);
}

void Game::CheckBulletsVsAsteroids()
{

}

void Game::CheckBulletVsAsteroid(Bullet& bullet, Asteroid& asteroid)
{

}

bool Game::DoEntitiesOverlap(Entity const& a, Entity const& b)
{
	//TODO: UPDATE FUNCTION
	return false;
}