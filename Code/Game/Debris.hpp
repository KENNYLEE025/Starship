#pragma once
#include "Game/GameCommon.hpp"
#include "Game/Entity.hpp"
#include "Engine/Core/VertexUtils.hpp"


//TODO
constexpr int NUM_DEBRIS_TRIS = 8;
constexpr int DEBRIS_NUM_VERTS = NUM_DEBRIS_TRIS * 3;

class Debris : public Entity
{
public:
	Debris() = default;
	Debris(Game* owner, Vec2 const& startPos, Vec2 const& m_clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds);
	virtual void Update(float deltaSeconds) override;
	virtual void Render() const override;
public:
	float m_lifespanSeconds = 1.f;


protected:
	//TODO CONFIRM
	Vertex m_localVerts[DEBRIS_NUM_VERTS];
	Vec2 m_clusterVelocity;
	float m_radius;
	Rgba8 m_color;
	float m_lifetimeSeconds;

};