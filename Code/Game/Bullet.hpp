#pragma once

#include "Game/Entity.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_BULLET_TRIS = 2;
constexpr int NUM_BULLET_VERTS = NUM_BULLET_TRIS * 3;

//-------------------------------------------------------------------------
class Bullet : public Entity
{
public:

	Bullet(Game* owner, Vec2 const& startPos);
	~Bullet();

	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
	virtual void Die() override;

public:
	bool		m_willSpawnDebris = true;

private:
	void		InitializeLocalVerts();

private:
	Vertex		m_localVerts[NUM_BULLET_VERTS];
	Rgba8		m_bulletColor = Rgba8::CYAN;
	Rgba8		m_bulletTrailColor = Rgba8::BLUE;
};