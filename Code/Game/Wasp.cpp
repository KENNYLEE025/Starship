#include "Game/Wasp.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Game/PlayerShip.hpp"

//-------------------------------------------------------------------------
Wasp::Wasp(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	InitializeLocalVerts();

	m_cosmeticRadius = CalculateCosmeticRadius(NUM_WASP_VERTS, m_localVerts);
	m_physicsRadius = g_rng->RollRandomFloatInRange(m_cosmeticRadius * 0.5f, m_cosmeticRadius * 0.75f);
}

//-------------------------------------------------------------------------
Wasp::~Wasp()
{

}

//-------------------------------------------------------------------------
void Wasp::Die()
{
	m_isDead = true; 
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(3, 12);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, WASP_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
}

//-------------------------------------------------------------------------
void Wasp::TakeDamage(int m_damage)
{
	m_health -= m_damage;
	if (m_health <= 0)
	{
		Die();
	}
}

//-------------------------------------------------------------------------
void Wasp::Update(float deltaSeconds)
{

	if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
	{
		Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
		Vec2 direction = toPlayer.GetNormalized();
		m_orientationDegrees = Atan2Degrees(direction.y, direction.x);

		// Accelerate toward the player
		m_velocity += direction * WASP_ACCELERATION * deltaSeconds;

		// Cap velocity at 100 units
		if (m_velocity.GetLength() > WASP_MAX_SPEED)
		{
			m_velocity.SetLength(WASP_MAX_SPEED);
		}
	}
	else
	{
		Vec2 forwardNormal = GetForwardNormal();
		m_velocity += forwardNormal * WASP_ACCELERATION * deltaSeconds;

		if (m_velocity.GetLength() > WASP_MAX_SPEED)
		{
			m_velocity.SetLength(WASP_MAX_SPEED);
		}
	}

	m_position += m_velocity * deltaSeconds;
}

//-------------------------------------------------------------------------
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

//-------------------------------------------------------------------------
void Wasp::InitializeLocalVerts()
{
	// Head
	m_localVerts[0].m_position = Vec3(1.5f, -0.5f, 0.0f);
	m_localVerts[1].m_position = Vec3(2.0f, 0.0f, 0.0f);
	m_localVerts[2].m_position = Vec3(1.5f, 0.5f, 0.0f);

	m_localVerts[3].m_position = Vec3(1.5f, -0.5f, 0.0f);
	m_localVerts[4].m_position = Vec3(1.5f, 0.5f, 0.0f);
	m_localVerts[5].m_position = Vec3(1.0f, 0.0f, 0.0f);

	// Abdomen
	m_localVerts[6].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[7].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[8].m_position = Vec3(1.0f, 0.0f, 0.0f);

	m_localVerts[9].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[10].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[11].m_position = Vec3(-2.0f, 0.0f, 0.0f);

	// Left Wing
	m_localVerts[21].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[22].m_position = Vec3(0.75f, 1.75f, 0.0f);
	m_localVerts[23].m_position = Vec3(0.0f, 1.75f, 0.0f);

	m_localVerts[24].m_position = Vec3(0.25f, 1.25f, 0.0f);
	m_localVerts[25].m_position = Vec3(0.75f, 1.25f, 0.0f);
	m_localVerts[26].m_position = Vec3(0.5f, 1.5f, 0.0f);

	m_localVerts[27].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[28].m_position = Vec3(0.0f, 1.5f, 0.0f);
	m_localVerts[29].m_position = Vec3(-1.5f, 1.0f, 0.0f);

	// Right Wing
	m_localVerts[12].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[13].m_position = Vec3(0.0f, -1.75f, 0.0f);
	m_localVerts[14].m_position = Vec3(0.75f, -1.75f, 0.0f);

	m_localVerts[15].m_position = Vec3(0.25f, -1.25f, 0.0f);
	m_localVerts[16].m_position = Vec3(0.5f, -1.5f, 0.0f);
	m_localVerts[17].m_position = Vec3(0.75f, -1.25f, 0.0f);

	m_localVerts[18].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[19].m_position = Vec3(-1.5f, -1.0f, 0.0f);
	m_localVerts[20].m_position = Vec3(0.0f, -1.5f, 0.0f);

	for (int vertIndex = 0; vertIndex < NUM_WASP_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = Rgba8(255, 255, 0, 255);
	}
}