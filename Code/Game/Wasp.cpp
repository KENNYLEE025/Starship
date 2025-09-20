#include "Game/Wasp.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Game/GameCommon.hpp"
#include "Game/PlayerShip.hpp"

Wasp::Wasp(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos)
{
	m_physicsRadius = 1.75f;	// WASP_PHYSICS_RADIUS
	m_cosmeticRadius = 2.25f;	// WASP_COSMETIC_RADIUS;
	m_position = startPos;
	InitializeLocalVerts();
}

Wasp::~Wasp()
{

}

void Wasp::TakeDamage(int m_damage)
{
	m_health -= m_damage;
	if (m_health <= 0)
	{
		Die();
	}
}

void Wasp::Update(float deltaSeconds)
{

	if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
	{
		Vec2 orientationlock = m_game->m_playerShip->m_position - m_position;
		m_orientationDegrees = Atan2Degrees(orientationlock.y, orientationlock.x);
		m_velocity = orientationlock * WASP_ACCELERATION * deltaSeconds;
	}
	else
	{
		Vec2 forwardNormal = GetForwardNormal();
		m_velocity = forwardNormal * WASP_ACCELERATION * deltaSeconds;
	}
	
	m_position += m_velocity * deltaSeconds;
}

void Wasp::Render() const 
{
	Vertex tempWorldVerts[NUM_WASP_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_WASP_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}

	TransformVertexArrayXY3D(NUM_WASP_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_WASP_VERTS, tempWorldVerts);
}

void Wasp::InitializeLocalVerts()
{
	m_localVerts[0].m_position = Vec3(0.f, -2.f, 0.f);
	m_localVerts[1].m_position = Vec3(2.f, 0.f, 0.f);
	m_localVerts[2].m_position = Vec3(0.f, 2.f, 0.f);

	m_localVerts[3].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[4].m_position = Vec3(-2.f, 0.f, 0.f);
	m_localVerts[5].m_position = Vec3(0.f, -1.f, 0.f);
	
	for (int vertIndex = 0; vertIndex < NUM_WASP_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = Rgba8(255, 255, 0, 255);
	}
}