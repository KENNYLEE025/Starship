#pragma once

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

	void Startup();
	void Update(float deltaSeconds);
	void Render() const;
	void Shutdown();

public:
	Game* m_game = nullptr;
	//Asteroid* SpawnRandomAsteroid();
	//Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	PlayerShip* m_playerShip = nullptr;


private:
	void UpdateEntities(float deltaSeconds);
	void CheckBulletsVsAsteroids();
	void CheckBulletVsAsteroid(Bullet& bullet, Asteroid& asteroid);
	void CheckAsteroidsVsShips();
	void CheckAsteroidVsShip(Asteroid& asteroid, PlayerShip& ship);
	void RenderEntities() const;
	bool DoEntitiesOverlap(Entity const& a, Entity const& b);

	
};