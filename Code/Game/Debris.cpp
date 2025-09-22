#include "Game/Entity.hpp"
#include "Game/Debris.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Game/Game.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Game/App.hpp"


Debris::Debris(Game* owner, Vec2 const& startPos, Vec2 const& clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds)
	: Entity(nullptr, startPos)
	, m_lifespanSeconds(lifetimeSeconds)
	, m_radius(radius)
	, m_color(color)
	, m_clusterVelocity(clusterVelocity)
{
	m_velocity = clusterVelocity;
	for (int vertIndex = 0; vertIndex < DEBRIS_NUM_VERTS; vertIndex++)
	{
		float angle = g_rng->RollRandomFloatInRange(0.f, 360.f);
		float dist = g_rng->RollRandomFloatInRange(0.f, m_radius);
		m_localVerts[vertIndex].m_position = Vec3(CosDegrees(angle) * dist, SinDegrees(angle) * dist, 0.f);
		m_localVerts[vertIndex].m_color = m_color;
	}
}

void Debris::Update(float deltaSeconds)
{
	Entity::Update(deltaSeconds);

	if (m_ageSeconds >= m_lifespanSeconds)
	{
		Die();
	}
}

void Debris::Render() const
{
	Vertex tempDebrisVerts[DEBRIS_NUM_VERTS];
	for (int vertIndex = 0; vertIndex < DEBRIS_NUM_VERTS; vertIndex++)
	{
		tempDebrisVerts[vertIndex] = m_localVerts[vertIndex];
		float alphaFloat = RangeMapClamped(m_ageSeconds, 0.f, m_lifespanSeconds, 127.f, 0.f);

		tempDebrisVerts[vertIndex].m_color.a = static_cast<unsigned char>(alphaFloat);
	}
	TransformVertexArrayXY3D(DEBRIS_NUM_VERTS, tempDebrisVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(DEBRIS_NUM_VERTS, tempDebrisVerts);
}