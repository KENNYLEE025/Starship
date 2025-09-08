#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Game/Entity.hpp"
class PlayerShip : public Entity
{

public:
	Vec2	m_position;
	Vec2	m_velocity;
	bool	m_isDead = false;

public:
	PlayerShip(Game* owner, Vec2 const& startPos);
	~PlayerShip();

	virtual void Update(float deltaSeconds);
	virtual void Render() const;

	void InitializeLocalVerts();
};