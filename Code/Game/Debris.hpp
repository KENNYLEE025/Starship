#pragma once

#include "Game/Entity.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-------------------------------------------------------------------------
constexpr int NUM_DEBRIS_TRIS = 8;
constexpr int DEBRIS_NUM_VERTS = NUM_DEBRIS_TRIS * 3;

//-------------------------------------------------------------------------
class Debris : public Entity
{
public:
	Debris(Game* owner, Vec2 const& startPos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds);
	~Debris();
	
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
	virtual void Die() override { m_isDead = true; m_isGarbage = true; };

public:
	float		 m_lifespanSeconds = 2.f;
	Rgba8		 m_color;

private:
	void		 InitializeLocalVerts();

protected:
	Vertex		 m_localVerts[DEBRIS_NUM_VERTS];
	
	float		 m_radius = 1.f;
	float		 m_lifetimeSeconds = 2.0f;
};