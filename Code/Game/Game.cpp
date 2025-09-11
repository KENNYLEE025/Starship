#include "Game.hpp"
#include "PlayerShip.hpp"
#include "GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "App.hpp"
#include "Asteroid.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Bullet.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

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

Bullet* Game::SpawnBullet(Vec2 const& pos, float forwardDegrees)
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet* bullet = m_bullets[bulletIndex];
		if (!bullet)
		{
			
			bullet = new Bullet(this, pos);
			bullet->m_orientationDegrees = forwardDegrees;
			Vec2 forwardNormal = bullet->GetForwardNormal();
			bullet->m_velocity = forwardNormal * BULLET_SPEED;
			m_bullets[bulletIndex] = bullet;
			return bullet;
		}
	}
	ERROR_RECOVERABLE("Cannot spawn a new bullet; all slots are full!");
	return nullptr;
}

void Game::Render() const
{
	RenderEntities();


	if (g_debugDraw)
	{
		m_playerShip->DebugRender();
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			Asteroid const* asteroid = m_asteroids[asteroidIndex];
			if (asteroid)
			{
				asteroid->DebugRender();
			}
		}
		/*
		
		for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
		{
			Bullet const* bullet = m_bullets[bulletIndex];
			if (bullet)
			{
				bullet->DebugRenderer(bullet->m_position);
			}
		}
		*/
	}
	
	//DebugDrawRing(Vec2(50.f, 20, f), 10.f, 2.f, Rgba8(255, 100, 0));*/
	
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
	ERROR_RECOVERABLE("Cannot spawn a new asteroid; all slots are full!");
	return nullptr;
}

Asteroid* Game::RemoveAsteroidOffScreen()
{
	
	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (!m_asteroids[i])
			continue;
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
	CheckAsteroidShipCollision();
	m_playerShip->Update(deltaSeconds);
	
	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (m_asteroids[i])
		{
			m_asteroids[i]->Update(deltaSeconds);
		}		
	}
	
	//	DeleteGarbageEntities();
	RemoveAsteroidOffScreen();
}

void Game::CheckAsteroidShipCollision()
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid* asteroid = m_asteroids[asteroidIndex];
		if (asteroid && m_playerShip && !m_playerShip->m_isDead)
		{
			AsteroidShipCollision(*asteroid, *m_playerShip);
		}
	}
}

void Game::AsteroidShipCollision(Asteroid& asteroid, PlayerShip& ship)
{
	if (asteroid.m_physicsRadius + ship.m_physicsRadius >= (asteroid.m_position - ship.m_position).GetLength())
	{
		ship.Die();
		asteroid.m_health -= 1;
		if (asteroid.m_health <= 0)
		{
			asteroid.Die();
		}
	}
}

void Game::CheckAsteroidBulletCollision()
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet* bullet = m_bullets[bulletIndex];
		if (bullet && !bullet->m_isDead)
		{
			for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
			{
				Asteroid* asteroid = m_asteroids[asteroidIndex];
				if (asteroid && !asteroid->m_isDead)
				{
					BulletShipCollision(*bullet, *asteroid);
				}
			}
		}
	}
}

void Game::BulletShipCollision(Bullet& bullet, Asteroid& asteroid)
{
	if (bullet.m_physicsRadius + asteroid.m_physicsRadius >= (bullet.m_position - asteroid.m_position).GetLength())
	{
		bullet.Die();
		asteroid.m_health -= 1;
		if (asteroid.m_health <= 0)
		{
			asteroid.Die();
		}
	}
}

void Game::UpdateInput()
{
	//m_playerShip->UpdateFromKeyboard();
}