#include "Game/Game.hpp"
#include "Game/PlayerShip.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Game/App.hpp"
#include "Game/Asteroid.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Game/Bullet.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Game/Beetle.hpp"
#include "Game/Wasp.hpp"

Game::Game()
{
	// TODO The following code will be moved to StartGame once Attract Mode is implemented
	Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
	m_playerShip = new PlayerShip(this, worldCenter);

	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		m_asteroids[i] = SpawnRandomAsteroid();
	}

	m_beetle = new Beetle(this, Vec2(10.f, 10.f));
	m_wasp = new Wasp(this, Vec2(20.f, 20.f));
}

Game::~Game()
{
	delete m_wasp;
	m_wasp = nullptr;

	delete m_beetle;
	m_beetle = nullptr;

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid* asteroid = m_asteroids[asteroidIndex];
		if (asteroid)
		{
			delete asteroid;
			asteroid = nullptr;
			m_asteroids[asteroidIndex] = nullptr;
		}
	}

	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet* bullet = m_bullets[bulletIndex];
		if (bullet)
		{
			delete bullet;
			bullet = nullptr;
			m_bullets[bulletIndex] = nullptr;
		}
	}

	delete m_playerShip;
	m_playerShip = nullptr;
}


// TODO: Implement Attract Mode and move this code to StartGame()
void Game::StartGame()
{
	Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
	m_playerShip = new PlayerShip(this, worldCenter);

	for (int i = 0; i < NUM_STARTING_ASTEROIDS; i++)
	{
		m_asteroids[i] = SpawnRandomAsteroid();
	}

	m_beetle = new Beetle(this, Vec2(10.f, 10.f));
	m_wasp = new Wasp(this, Vec2(20.f, 20.f));
}

Bullet* Game::SpawnBullet(Vec2 const& pos, float forwardDegrees)
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet* bullet = m_bullets[bulletIndex];
		if (!bullet)
		{
			//Spawn bullet at nose of ship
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

	// Debug rendering (if enabled)
	if (g_debugDraw)
	{
		// Render player ship to asteroid line(s)
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			Asteroid const* asteroid = m_asteroids[asteroidIndex];
			Bullet const* bullet = m_bullets[asteroidIndex];
			if (asteroid)
			{
				DebugDrawLine(m_playerShip->m_position, asteroid->m_position, 0.1f, Rgba8(50, 50, 50, 255));
			}
			if (bullet)
			{
				DebugDrawLine(m_playerShip->m_position, bullet->m_position, 0.1f, Rgba8(50, 50, 50, 255));
			}
		}
		
		m_playerShip->DebugRender();
			
		// Render asteroids
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			Asteroid const* asteroid = m_asteroids[asteroidIndex];
			if (asteroid)
			{
				asteroid->DebugRender();
			}
		}
		
		// Render bullets
		for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
		{
			Bullet const* bullet = m_bullets[bulletIndex];
			if (bullet)
			{
				bullet->DebugRender();
			}
		}
		
		// Draw velocity lines for each entity on screen
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			Asteroid const* asteroid = m_asteroids[asteroidIndex];
			if (asteroid)
			{
				DebugDrawLine(asteroid->m_position, asteroid->m_position + asteroid->m_velocity, 0.1f, Rgba8(255, 255, 0, 255));
			}
		}

		for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
		{
			Bullet const* bullet = m_bullets[bulletIndex];
			if (bullet)
			{
				DebugDrawLine(bullet->m_position, bullet->m_position + bullet->m_velocity, 0.1f, Rgba8(255, 255, 0, 255));
			}
		}
		
		DebugDrawLine(m_playerShip->m_position, m_playerShip->m_position + m_playerShip->m_velocity, 0.1f, Rgba8(255, 255, 0, 255));
	}	
}

void Game::RenderEntities() const
{
	// Draw bullets
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet const* bullet = m_bullets[bulletIndex];
		if (bullet)
		{
			bullet->Render();
		}
	}
	
	// Draw asteroids
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid const* asteroid = m_asteroids[asteroidIndex];
		if (asteroid)
		{
			asteroid->Render();
		}
	}
	
	// Draw player ship
	m_playerShip->Render();
	m_beetle->Render();
	m_wasp->Render();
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
			asteroid->m_orientationDegrees = g_rng->RollRandomFloatInRange(-200.f, 200.f);
			return asteroid;
		}
	} 
	ERROR_RECOVERABLE("Cannot spawn a new asteroid; all slots are full!");
	return nullptr;
}

int Game::findEmptyAsteroidSlot()
{
	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (!m_asteroids[i])
			return i;
	}
	return -1;
}

int Game::findEmptyBulletSlot()
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (!m_bullets[i])
			return i;
	}
	return -1;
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

Bullet* Game::RemoveBulletOffScreen()
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (!m_bullets[i])
			continue;
		if (m_bullets[i]->m_isDead)
		{
			delete m_bullets[i];
			m_bullets[i] = nullptr;
			return nullptr;
		}
		if (m_bullets[i] && m_bullets[i]->IsOffscreen())
		{
			delete m_bullets[i];
			m_bullets[i] = nullptr;
			return nullptr;
		}
	}
	return nullptr;
}


void Game::Update(float deltaSeconds)
{
	CheckAsteroidShipCollision();
	CheckAsteroidBulletCollision();
	m_playerShip->Update(deltaSeconds);

	// Will have multiple of these in an array later
	m_beetle->Update(deltaSeconds);
	m_wasp->Update(deltaSeconds);

	for (int i = 0; i < MAX_ASTEROIDS; i++)
	{
		if (m_asteroids[i] != nullptr)
		{
			m_asteroids[i]->Update(deltaSeconds);
			if (m_asteroids[i] && m_asteroids[i]->m_isDead)
			{
				m_asteroids[i] = RemoveAsteroidOffScreen();
			}
		}
	}

	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (m_bullets[i] != nullptr)
		{
			m_bullets[i]->Update(deltaSeconds);
			if (m_bullets[i] && m_bullets[i]->m_isDead)
			{
				m_bullets[i] = RemoveBulletOffScreen();
			}
		}
	}
	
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
		asteroid.Die();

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
					AsteroidBulletCollision(*bullet, *asteroid);
				}
			}
		}
	}
}

void Game::AsteroidBulletCollision(Bullet& bullet, Asteroid& asteroid)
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

void Game::UpdateInputFromKeyboard()
{
	if (g_engine->m_input->wasKeyJustPressed('I'))
	{
		int newSlot = findEmptyAsteroidSlot();
		if (newSlot != -1)
		{
			m_asteroids[newSlot] = SpawnRandomAsteroid();
		}
		else
		{
			ERROR_RECOVERABLE("Cannot spawn a new asteroid; all slots are full!");
		}
	}
	if (g_engine->m_input->wasKeyJustPressed('N'))
	{
		if (m_playerShip -> m_isDead)
		{
			Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
			m_playerShip->m_isDead = false;
			m_playerShip->m_position = worldCenter;
			m_playerShip->m_velocity = Vec2(0.f, 0.f);
			m_playerShip->m_orientationDegrees = 0.f;
			
			//m_playerShip->m_lives--;
		}
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F1))
	{
		g_debugDraw = !g_debugDraw;
	}
	
}