#pragma once
class GameCommon
{
public:
	static constexpr int NUM_STARTING_ASTEROIDS = 6;
	static constexpr int NUM_ASTEROIDS = 12;
	static constexpr int MAX_BULLETS = 20;
	static constexpr float WORLD_SIZE_X = 200.f;
	static constexpr float WORLD_SIZE_Y = 150.f;
	static constexpr float WORLD_CENTER_X = WORLD_SIZE_X / 2.f;
	static constexpr float WORLD_CENTER_Y = WORLD_SIZE_Y / 2.f;
	static constexpr float ASTEROID_SPEED = 10.f;
	static constexpr float ASTEROID_PHYSICS_RADIUS = 1.6f;
	static constexpr float ASTEROID_COSMETIC_RADIUS = 2.0f;
	static constexpr float BULLET_LIFETIME_SECONDS = 2.0f;
	static constexpr float BULLET_SPEED = 50.f;
	static constexpr float BULLET_PHYSICS_RADIUS = 0.5f;
	static constexpr float BULLET_COSMETIC_RADIUS = 2.0f;
	static constexpr float PLAYER_SHIP_ACCELERATION = 30.f;
	static constexpr float PLAYER_SHIP_TURN_SPEED = 300.f;
	static constexpr float PLAYER_SHIP_PHYSICS_RADIUS = 1.75f;
	static constexpr float PLAYER_SHIP_COSMETIC_RADIUS = 2.25f;

public:
	void DebugDrawRing();
	//void DebugDrawLine(Vec2 const& center, float radius, float thickness, Rgba8 const& color);
};