#include "Game/Beetle.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Game/PlayerShip.hpp"
#include "App.hpp"


Beetle::Beetle(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_physicsRadius = BEETLE_PHYSICS_RADIUS;	// BEETLE_PHYSICS_RADIUS
	m_cosmeticRadius = BEETLE_COSMETIC_RADIUS;	// BEETLE_COSMETIC_RADIUS;
	m_position = startPos;

	InitializeLocalVerts();
}

Beetle::~Beetle()
{

}

void Beetle::Update(float deltaSeconds)
{
	//Keep locking orienting to player ship
	if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
	{
		Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
		m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);

		
		Vec2 forward = Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));
		m_velocity = forward * BEETLE_SPEED;
	}
	
	m_position += m_velocity * deltaSeconds;
}

void Beetle::Render() const
{
	Vertex tempWorldVerts[NUM_BEETLE_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_BEETLE_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	TransformVertexArrayXY3D(NUM_BEETLE_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_BEETLE_VERTS, tempWorldVerts);
}

void Beetle::TakeDamage(int m_damage)
{
	m_health -= m_damage;
	if (m_health == 0)
	{
		Die();
	}
}

void Beetle::InitializeLocalVerts()
{
	m_localVerts[0].m_position = Vec3(2.f, 2.f, 0.f);
	m_localVerts[1].m_position = Vec3(-2.f, 2.f, 0.f);
	m_localVerts[2].m_position = Vec3(0.f, 0.f, 0.f);

	m_localVerts[3].m_position = Vec3(-2.f, 2.f, 0.f);
	m_localVerts[4].m_position = Vec3(-2.f, -2.f, 0.f);
	m_localVerts[5].m_position = Vec3(0.f, 0.f, 0.f);

	m_localVerts[6].m_position = Vec3(0.f, 0.f, 0.f);
	m_localVerts[7].m_position = Vec3(-2.f, -2.f, 0.f);
	m_localVerts[8].m_position = Vec3(2.f, -2.f, 0.f);

	for (int vertIndex = 0; vertIndex < NUM_BEETLE_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = Rgba8(0, 125, 0, 255);
	}
}

void Beetle::Die()
{
	m_isDead = true;
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(3, 12);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, BEETLE_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
}