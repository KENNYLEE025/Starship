#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Game/GameCommon.hpp"

class App;
class PlayerShip;
class Asteroid;
class Bullet;
class Entity;
class Beetle;
class Wasp;
class PulsingIcon;
class Debris;

class Game
{
public:

	Game();
	~Game();

	void StartGame();

	Bullet*		SpawnBullet(Vec2 const& pos, float forwardDegrees);
	Asteroid*	SpawnRandomAsteroid();
	Beetle*		SpawnNewBeetle();
	Wasp*		SpawnNewWasp();

	int FindEmptyAsteroidSlot();
	int FindEmptyBulletSlot();

	void CheckLastLifeLost();

	void Update(float deltaSeconds);
	void UpdateWaves();

	void UpdateInputFromKeyboard();
	void UpdateInputFromController(float deltaSeconds);

	void DeleteEntities();
	void Render() const;
	Vec2 RandomSpawnOffScreen(float radius);

	bool isAlive(Entity* entity) const;

	Debris* SpawnNewDebris(int index, Vec2 const& pos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds);
	void	SpawnNewDebrisCluter(int count, Vec2 const& pos, Vec2 const& clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds);

public:
	Game* m_game = nullptr;
	
	Asteroid*	m_asteroids[MAX_ASTEROIDS] = {};
	Beetle*		m_beetles[MAX_BEETLES] = {};
	Bullet*		m_bullets[MAX_BULLETS] = {};
	Debris*		m_debris[MAX_DEBRIS] = {};
	Wasp*		m_wasps[MAX_WASPS] = {};

	PlayerShip* m_playerShip = nullptr;
	PulsingIcon* m_pulsingIcon = nullptr;

	bool m_isAttractMode = true;
	bool m_isFirstFrameAttractionScreen = true;

	bool m_tempPauseInput = false;
	bool m_disableRespawn = false;
	bool m_isLastFrameWave = false;

	int m_waveNumber = -1;
	int m_livesIcons = 1;

protected:
	void CollisionCheck();

	void CheckBulletsVsAsteroidsCollision();
	void CheckBulletsVsBeetlesCollision();
	void CheckBulletsVsWaspsCollision();

	void HandleBulletAsteroidCollision(Bullet& bullet, Asteroid& asteroid);
	void HandleBulletBeetleCollision(Bullet& bullet, Beetle& beetle);
	void HandleBulletWaspCollision(Bullet& bullet, Wasp& wasp);

	void CheckShipVsAsteroidsCollision();
	void CheckShipVsBeetlesCollision();
	void CheckShipVsWaspsCollision();

	void HandleShipAsteroidCollision(Asteroid& asteroid, PlayerShip& ship);
	void HandleShipBeetleCollision(Beetle& beetle, PlayerShip& ship);
	void HandleShipWaspCollision(Wasp& wasp, PlayerShip& ship);

	void UpdateEntities(float deltaSeconds);
	void UpdateAttractMode(float deltaSeconds);
	
	void RenderEntities() const;
	void RenderAttractMode() const;
	void RenderUI() const;
	
	bool isReadyToStartNextWave() const;
	void StartNextWave();
	int  GetNumLivingEntities() const;

private:
	void KillAllEnemies();
};