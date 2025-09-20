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

class Game
{
public:

	Game();
	~Game();

	void StartGame();

	Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	Asteroid* SpawnRandomAsteroid();
	Beetle*  SpawnNewBeetle();
	Asteroid* RemoveAsteroidOffScreen();
	Bullet* RemoveBulletOffScreen();
	
	int findEmptyAsteroidSlot();
	int findEmptyBulletSlot();

	void Update(float deltaSeconds);
	void Render() const;
	void UpdateInputFromKeyboard();
	void DeleteEntities();
	void UpdateWaves();

	bool isAlive(Entity* entity) const;

public:
	Game* m_game = nullptr;
	
	Asteroid* m_asteroids[MAX_ASTEROIDS] = {};
	Bullet* m_bullets[MAX_BULLETS] = {};
	PlayerShip* m_playerShip = nullptr;
	Beetle* m_beetle = nullptr;
	Wasp* m_wasp = nullptr;

	// TODO: Change to arrays later
	Beetle* m_beetles[MAX_BEETLES] = {};

	//Wasp* m_wasps[MAX_ENEMIES] = {};*/

	bool m_isAttractMode = true;
	int m_waveNumber = -1;

	bool m_tempPauseInput = false;

protected:
	void CheckAsteroidShipCollision();
	void AsteroidShipCollision(Asteroid& asteroid, PlayerShip& ship);
	void CheckAsteroidBulletCollision();
	void AsteroidBulletCollision(Bullet& bullet, Asteroid& asteroid);
	void CheckBulletBeetleCollision();
	void BulletBeetleCollision(Bullet& bullet, Beetle& beetle);
	

	void UpdateEntities(float deltaSeconds);
	void RenderEntities() const;
	void UpdateAttractMode(float deltaSeconds);
	void RenderAttractMode() const;
	
	bool isReadyToStartNextWave() const;
	void StartNextWave();
	int GetNumLivingEntities() const;

private:
	void KillAllEnemies();
};