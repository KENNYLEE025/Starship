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

	Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	Asteroid* SpawnRandomAsteroid();
	Beetle*  SpawnNewBeetle();
	Wasp* SpawnNewWasp();

	int findEmptyAsteroidSlot();
	int findEmptyBulletSlot();

	void isLastLifeLost();

	void Update(float deltaSeconds);
	void Render() const;
	void UpdateInputFromKeyboard();
	void DeleteEntities();
	void UpdateWaves();
	Vec2 RandomSpawnOffScreen(float radius);

	bool isAlive(Entity* entity) const;

	Debris* SpawnNewDebris(int index, Vec2 const& pos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds);
	void SpawnNewDebrisCluter(int count, Vec2 const& pos, Vec2 const& clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds);

public:
	Game* m_game = nullptr;
	
	Asteroid* m_asteroids[MAX_ASTEROIDS] = {};
	Bullet* m_bullets[MAX_BULLETS] = {};
	PlayerShip* m_playerShip = nullptr;
	Beetle* m_beetles[MAX_BEETLES] = {};
	Wasp* m_wasps[MAX_WASPS] = {};
	Debris* m_debris[MAX_DEBRIS] = {};
	PulsingIcon* m_pulsingIcon = nullptr;

	bool m_isAttractMode = true;
	int m_waveNumber = -1;
	int m_livesIcons = 1;

	bool m_isFirstFrameAttractionScreen = true;

	bool m_tempPauseInput = false;
	bool m_disableRespawn = false;
	bool m_isLastFrameWave = false;


protected:
	void CheckAsteroidShipCollision();
	void AsteroidShipCollision(Asteroid& [[maybe_unused]] asteroid, PlayerShip& ship);
	void CheckBeetleShipCollision();
	void BeetleShipCollision(Beetle& [[maybe_unused]] beetle, PlayerShip& ship);
	void CheckWaspShipCollision();
	void WaspShipCollision(Wasp& [[maybe_unused]] wasp, PlayerShip& ship);
	
	void CollisionCheck();
	void CheckAsteroidBulletCollision();
	void AsteroidBulletCollision(Bullet& bullet, Asteroid& asteroid);
	void CheckBulletBeetleCollision();
	void BulletBeetleCollision(Bullet& bullet, Beetle& beetle);
	void BulletWaspCollision(Bullet& bullet, Wasp& wasp);
	void CheckBulletWaspCollision();

	void UpdateEntities(float deltaSeconds);
	void RenderEntities() const;
	void RenderUI() const;

	void UpdateAttractMode(float deltaSeconds);
	void RenderAttractMode() const;
	
	bool isReadyToStartNextWave() const;
	void StartNextWave();
	int GetNumLivingEntities() const;

	float getAsteroidCosmeticRadius() const;
	float getWaspCosmeticRadius() const;
	float getBeetleCosmeticRadius() const;

	
	
private:
	void KillAllEnemies();
	void KillNonEnemies();
};