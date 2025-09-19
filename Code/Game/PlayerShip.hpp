#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Game/Entity.hpp"
#include "Game/GameCommon.hpp"

constexpr int NUM_SHIP_TRIS = 5;
constexpr int NUM_SHIP_VERTS = NUM_SHIP_TRIS * 3;

class PlayerShip : public Entity
{

public:
	PlayerShip(Game* owner, Vec2 const& startPos);
	~PlayerShip();

	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
	virtual void Die() override { m_isDead = true; };
	
	void UpdateFromKeyboard();

	void TurnLeft(float deltaSeconds);
	void TurnRight(float deltaSeconds);
	void Thrust(float deltaSeconds);
	void BounceOffWalls();
	void Respawn();

	void ThrustAndTurn(float deltaSeconds);
	void FireBullet();

	static void InitializeLocalPlayerVerts(Vertex* vertexArray);

protected:
	Vertex m_localVerts[NUM_SHIP_VERTS];

	bool	m_isTurningLeft		= false;
	bool	m_isTurningRight	= false;
	bool	m_isThrusting		= false;

	int		m_lives				= 4;

private:
	void InitializeLocalVerts();
	

};