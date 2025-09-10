#pragma once

#include "Game.hpp"
#include "Engine/Math/Vec2.hpp"
class Entity
{
public:
	Entity(Game* owner, Vec2 const& startPos);
	virtual ~Entity();

	virtual void Update(float DeltaSeconds) = 0;
	virtual void Render() const = 0;
	virtual void Die() { m_isDead = true; };
	virtual void DebugRenderer(Vec2 m_position) const;

	bool IsOffscreen() const;
	Vec2 GetForwardNormal() const;
	bool isAlive() const;

public:
	
	Game*	m_game;
	Vec2	m_position;
	Vec2	m_velocity;
	
	float	m_orientationDegrees		= 0.f;		//Counter-clockwise from +X/East
	float	m_angularVelocityDegrees	= 0.f;	//(Signed) spin rate, in degrees per second + counter-clockwise
	float	m_physicsRadius				= 5.f;
	float	m_cosmeticRadius			= 10.f;
	int		m_health					= 1;
	bool	m_isDead					= false;
	bool	m_isGarbage					= false;
};