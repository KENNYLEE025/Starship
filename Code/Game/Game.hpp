#pragma once

// NOTE: COMMENTED CODE IS GIVEN BY PROFESSOR
// DO NOT DELETE AS IT WILL BE USED AFTER CODE REFACTORING

class App;
class Playership;
class Asteroid;
class Bullet;
class Entity;

class Game
{
public:

	Game(App* owner);
	~Game();

	void Startup();
	void Update();
	void Render() const;
	void Shutdown();

public:
	Game* m_game = nullptr;
	//Asteroid* SpawnRandomAsteroid();
	//Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	


private:
	void UpdateEntities(float deltaSeconds);
	void CheckBulletsVsAsteroids();
	void CheckBulletVsAsteroid(Bullet& bullet, Asteroid& asteroid);
	void CheckAsteroidsVsShips();
	void CheckAsteroidVsShip(Asteroid& asteroid, Playership& ship);
	void RenderEntities() const;
	bool DoEntitiesOverlap(Entity const& a, Entity const& b);
	
};