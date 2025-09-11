#include "Game.hpp"
#include "PlayerShip.hpp"
#include "GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "App.hpp"
#include "Asteroid.hpp"

Game::Game()
{
	Vec2 worldCenter(WORLD_CENTER_X , WORLD_CENTER_Y);
	m_playerShip = new PlayerShip(this,worldCenter);
	

	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		m_asteroids[i] = SpawnRandomAsteroid();
	}
	
}

Game::~Game()
{
	delete m_playerShip;
	m_playerShip = nullptr;
}

//Bullet* Game::SpawnBullet(Vec2 const& pos, float forwardDegrees)
//{
//	for (int bulletIndex = 0; bulletIndex < (int)m_bullets.size(); bulletIndex++)
//	{
//		Bullet&* bullet = m_bullets[bulletIndex];
//		if (!bullet)
//		{
//			bullet = new Bullet(this, pos);
//			bullet->m_orientationDegrees = forwardDegrees;
//			bullet->m_velocity.x = BULLET_SPEED * CosDegrees(forwardDegrees);
//			bullet->m_velocity.y = BULLET_SPEED * SinDegrees(forwardDegrees);
//			return bullet;
//		}
//	}
//	ERROR_AND_RECOVERABLE("Cannot spawn a new bullet; all slots are full!");
//}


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
	*/
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid const* asteroid = m_asteroids[asteroidIndex];
		if (asteroid)
		{
			asteroid->Render();
		}
	}
	
	m_playerShip->Render();
}

Asteroid* Game::SpawnRandomAsteroid()
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{

		Asteroid* asteroid = m_asteroids[asteroidIndex];
		if (!asteroid)
		{
			float x = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_X);
			float y = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_Y);
			Vec2 pos(x, y);
			asteroid = new Asteroid(this, pos);
			float angle = g_rng->RollRandomFloatInRange(0.f, 360.f);
			asteroid->m_velocity.x = ASTEROID_SPEED * CosDegrees(angle);
			asteroid->m_velocity.y = ASTEROID_SPEED * SinDegrees(angle);
			return asteroid;
		}
	} 
}

Asteroid* Game::RemoveAsteroidOffScreen()
{
	
	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (m_asteroids[i]->m_health == 0)
		{
			delete m_asteroids[i];
			m_asteroids[i] = nullptr;
			return nullptr;
		}

		if (m_asteroids[i] && m_asteroids[i]->IsOffscreen())
		{
			delete m_asteroids[i];
			m_asteroids[i] = nullptr;
			return nullptr;
		}
	}
	return nullptr;
}



void Game::Update(float deltaSeconds)
{
	m_playerShip->Update(deltaSeconds);
	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (m_asteroids[i])
		{
			m_asteroids[i]->Update(deltaSeconds);
		}		
	}
		
	RemoveAsteroidOffScreen();
}

void Game::CheckAsteroidsVsShips()
{

}

void Game::CheckAsteroidVsShip(Asteroid& asteroid, PlayerShip& ship)
{
	
}


void Game::CheckBulletsVsAsteroids()
{

}

void Game::CheckBulletVsAsteroid(Bullet& bullet, Asteroid& asteroid)
{
	// If physics radii overlap (do discs overlap)

}

bool Game::DoEntitiesOverlap(Entity const& a, Entity const& b)
{
	//TODO: UPDATE FUNCTION
	return false;
}