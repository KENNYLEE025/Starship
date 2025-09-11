#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Game/Entity.hpp"
#include "GameCommon.hpp"

constexpr int NUM_SHIP_TRIS = 5;
constexpr int NUM_SHIP_VERTS = NUM_SHIP_TRIS * 3;

class PlayerShip : public Entity
{

public:
	Vec2	m_position;
	Vec2	m_velocity;
	bool	m_isDead = false;

public:
	PlayerShip(Game* owner, Vec2 const& startPos);
	~PlayerShip();

	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
	virtual void Die() override { m_isDead = true; };

private:
	Vertex m_localVerts[NUM_SHIP_VERTS];

	bool m_isTurningLeft = false;
	bool m_isTurningRight = true;
	bool m_isThrusting = false;
	bool m_isDebugging = true;

private:
	void InitializeLocalVerts();
	void UpdateFromKeyboard(float deltaSeconds);
	void TurnLeft(float deltaSeconds);
	void TurnRight(float deltaSeconds);
	void Thrust(float deltaSeconds);
	void BounceOffWalls();
	void Respawn();
};