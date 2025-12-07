#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Game/Entity.hpp"
#include "Game/GameCommon.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_SHIP_TRIS = 5;
constexpr int NUM_SHIP_VERTS = NUM_SHIP_TRIS * 3;

//-------------------------------------------------------------------------
constexpr int NUM_FLAME_TRIS = 1;
constexpr int NUM_FLAME_VERTS = NUM_FLAME_TRIS * 3;

//-------------------------------------------------------------------------
class PlayerShip : public Entity
{
public:
	int				m_lives = 4;
	float			m_deltaSecondsSinceLastLifeDeath = 0.f;
	Rgba8			m_color = Rgba8(102, 153, 204, 255);

	bool			m_isInvincible = false;
	float			m_invincibleDuration = PLAYER_SHIP_INVINCIBILITY_SECONDS;
	float			m_invincibleTimer = 0.0f;

public:
	PlayerShip(Game* owner, Vec2 const& startPos);
	~PlayerShip();


	virtual void	Update(float deltaSeconds) override;
	virtual void	Render() const override;
	virtual void	Die() override;
	
	void			CheckInvincibilityTimer(float deltaSeconds);

	void			UpdateFromKeyboard();
	void			UpdateFromController(float deltaSeconds);

	void			TurnLeft(float deltaSeconds);
	void			TurnRight(float deltaSeconds);
	void			Thrust(float deltaSeconds, float acceleration);
	void			BounceOffWalls();
	void			Respawn();

	void			ThrustAndTurn(float deltaSeconds);
	void			FireBullet();

	void			InitializeLocalFlameVerts(Vertex* vertexArray);

public:
	static void		InitializeLocalPlayerVerts(Vertex* vertexArray);
protected:
	Vertex			m_localVerts[NUM_SHIP_VERTS];
	Vertex			m_flameLocalVerts[NUM_FLAME_VERTS];

	bool			m_isTurningLeft		= false;
	bool			m_isTurningRight	= false;
	bool			m_isThrusting		= false;

	float			m_fireTimer			= 0.0f;
	float			m_fireCoolDown		= 0.1f;

	float			m_flameLength = 5.0f;
	float			m_flameLengthVariance = 1.f;
};