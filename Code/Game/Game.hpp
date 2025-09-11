#pragma once
#include "Engine/Math/Vec2.hpp"
#include "GameCommon.hpp"
// NOTE: COMMENTED CODE IS GIVEN BY PROFESSOR
// DO NOT DELETE AS IT WILL BE USED AFTER CODE REFACTORING

class App;
class PlayerShip;
class Asteroid;
class Bullet;
class Entity;

class Game
{
public:

	Game();
	~Game();

	Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	Asteroid* SpawnRandomAsteroid();
	Asteroid* RemoveAsteroidOffScreen();

	void Update(float deltaSeconds);
	void Render() const;

public:
	Game* m_game = nullptr;
	
	Asteroid* m_asteroids[MAX_ASTEROIDS] = {};
	Bullet* m_bullets[MAX_BULLETS] = {};
	PlayerShip* m_playerShip = nullptr;


private:
	void CheckBulletsVsAsteroids();
	void CheckBulletVsAsteroid(Bullet& bullet, Asteroid& asteroid);
	void CheckAsteroidsVsShips();
	void CheckAsteroidVsShip(Asteroid& asteroid, PlayerShip& ship);
	void RenderEntities() const;
	bool DoEntitiesOverlap(Entity const& a, Entity const& b);

	
	
};