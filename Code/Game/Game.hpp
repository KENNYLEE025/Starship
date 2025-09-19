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

	Asteroid* RemoveAsteroidOffScreen();
	Bullet* RemoveBulletOffScreen();
	
	int findEmptyAsteroidSlot();
	int findEmptyBulletSlot();

	void Update(float deltaSeconds);
	void Render() const;
	void UpdateInputFromKeyboard();


public:
	Game* m_game = nullptr;
	
	Asteroid* m_asteroids[MAX_ASTEROIDS] = {};
	Bullet* m_bullets[MAX_BULLETS] = {};
	PlayerShip* m_playerShip = nullptr;
	Beetle* m_beetle = nullptr;
	Wasp* m_wasp = nullptr;

private:
	void CheckAsteroidShipCollision();
	void AsteroidShipCollision(Asteroid& asteroid, PlayerShip& ship);

	void CheckAsteroidBulletCollision();
	void AsteroidBulletCollision(Bullet& bullet, Asteroid& asteroid);
	
	void RenderEntities() const;
};