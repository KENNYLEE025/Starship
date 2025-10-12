#include "Game/Embermoth.hpp"

#include "Game/App.hpp"
#include "Game/PlayerShip.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Renderer.hpp"

//-------------------------------------------------------------------------
Embermoth::Embermoth(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_maxHealth = 5;

	//TODO Create Special Case for Embermoth as they spawn at wave 5
	m_health = m_maxHealth;
	m_damage = 1;
	
	InitializeLocalVerts();
	CalculateCosmeticPhysicsRadii(NUM_EMBERMOTH_VERTS, m_localVerts);
}

Embermoth::~Embermoth()
{

}

void Embermoth::Update(float deltaSeconds)
{
	//Keep locking orienting to player ship
	if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
	{
		Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
		m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);
		
		Vec2 forward = Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));
		m_velocity = forward * EMBERMOTH_SPEED;
	}

	m_position += m_velocity * deltaSeconds;
}

void Embermoth::Render() const
{
	Vertex tempWorldVerts[NUM_EMBERMOTH_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_EMBERMOTH_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	TransformVertexArrayXY3D(NUM_EMBERMOTH_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_EMBERMOTH_VERTS, tempWorldVerts);
}

void Embermoth::InitializeLocalVerts()
{
	// --- CORE (diamond, 2 triangles) ---
	m_localVerts[0].m_position = Vec3(0.f, 0.375f, 0.f);   // Top
	m_localVerts[1].m_position = Vec3(0.375f, 0.f, 0.f);   // Right
	m_localVerts[2].m_position = Vec3(0.f, -0.375f, 0.f);   // Bottom

	m_localVerts[3].m_position = Vec3(0.f, -0.375f, 0.f);   // Bottom
	m_localVerts[4].m_position = Vec3(-0.375f, 0.f, 0.f);   // Left
	m_localVerts[5].m_position = Vec3(0.f, 0.375f, 0.f);   // Top

	// --- INNER WINGS (2 per side) ---
	// Left inner wing
	m_localVerts[6].m_position = Vec3(0.375f, 0.375f, 0.f);
	m_localVerts[7].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[8].m_position = Vec3(1.25f, 1.25f, 0.f);

	// Right inner wing
	m_localVerts[9].m_position = Vec3(0.375f, -0.375f, 0.f);
	m_localVerts[10].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[11].m_position = Vec3(1.25f, -1.25f, 0.f);

	// --- OUTER WINGS (2 per side) ---
	// Left outer
	m_localVerts[12].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[13].m_position = Vec3(1.25f, 1.25f, 0.f);
	m_localVerts[14].m_position = Vec3(2.5f, 0.625f, 0.f);

	// Right outer
	m_localVerts[15].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[16].m_position = Vec3(1.25f, -1.25f, 0.f);
	m_localVerts[17].m_position = Vec3(2.5f, -0.625f, 0.f);

	// --- TAIL (2 triangles) ---
	m_localVerts[18].m_position = Vec3(-0.375f, 0.f, 0.f);
	m_localVerts[19].m_position = Vec3(-1.875f, 1.0f, 0.f);
	m_localVerts[20].m_position = Vec3(-1.875f, -1.0f, 0.f);

	m_localVerts[21].m_position = Vec3(-1.875f, -1.0f, 0.f);
	m_localVerts[22].m_position = Vec3(-0.375f, 0.f, 0.f);
	m_localVerts[23].m_position = Vec3(-1.875f, 1.0f, 0.f);

	// --- ANTENNAE (2 triangles) ---
	m_localVerts[24].m_position = Vec3(0.25f, 0.375f, 0.f);
	m_localVerts[25].m_position = Vec3(0.75f, 1.875f, 0.f);
	m_localVerts[26].m_position = Vec3(0.5f, 0.375f, 0.f);

	m_localVerts[27].m_position = Vec3(0.25f, -0.375f, 0.f);
	m_localVerts[28].m_position = Vec3(0.75f, -1.875f, 0.f);
	m_localVerts[29].m_position = Vec3(0.5f, -0.375f, 0.f);


	for (int vertIndex = 0; vertIndex < NUM_EMBERMOTH_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = this->m_color;
	}
}

//-------------------------------------------------------------------------
void Embermoth::Die()
{
	m_isDead = true;
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, EMBERMOTH_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
	g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}