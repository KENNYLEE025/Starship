#pragma once

#include "Game/Game.hpp"
#include "Engine/Math/Vec2.hpp"

//-------------------------------------------------------------------------
class Entity
{
public:
	Entity(Game* owner, Vec2 const& startPos, Vec2 const& velocity);
	virtual ~Entity();

	virtual void Update(float deltaSeconds);
	virtual void Render() const = 0;
	virtual void Die() = 0;
	virtual void TakeDamage(int m_damage);

	virtual void IncreaseMaxHealthPerRound();
	virtual void DebugRender() const;
	virtual void RenderHealthBars() const;

	void		CalculateCosmeticPhysicsRadii(int numVerts, Vertex* m_localVerts);
	
	bool		IsOffscreen() const;
	bool		IsAlive() const;
	
	void		WrapPositionWithinScreen(Vec2& position, float cosmeticRadius);

	Vec2		GetForwardNormal() const;

public:
	Game*		m_game						= nullptr;
	Vec2		m_position;
	Vec2		m_velocity;
	
	float		m_orientationDegrees		= 0.f;		//Counter-clockwise from +X/East
	float		m_angularVelocityDegrees	= 0.f;
	
	float		m_physicsRadius				= 5.f;
	float		m_cosmeticRadius			= 10.f;
	
	int			m_health					= 1;
	int			m_maxHealth					= 1;
	int			m_previousMaxHealth			= 1;
	int			m_damage					= 1;
	bool		m_isDead					= false;
	bool		m_isGarbage					= false;

	float		m_ageSeconds				= 0.f;
	Vertex		m_healthLocalVerts;
};