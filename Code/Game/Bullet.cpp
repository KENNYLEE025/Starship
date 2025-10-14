#include "Game/Bullet.hpp"

#include "Game/App.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"

//-------------------------------------------------------------------------
Bullet::Bullet(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_velocity = GetForwardNormal() * BULLET_SPEED;

	m_health = 1;
	m_damage = 1;

	InitializeLocalVerts();

	CalculateCosmeticPhysicsRadii(NUM_BULLET_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
Bullet::~Bullet()
{
}

//-------------------------------------------------------------------------
void Bullet::Die()
{
	m_isDead = true; 
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_BULLET_DEBRIS_COUNT, MAX_BULLET_DEBRIS_COUNT);

	if (m_willSpawnDebris)
	{
		m_game->SpawnNewDebrisCluter(debrisCount, m_position, -1 * m_velocity * 0.5f, BULLET_PHYSICS_RADIUS * 0.8f, m_bulletColor, DEBRIS_LIFETIME_SECONDS);
	}
}

//-------------------------------------------------------------------------
void Bullet::Update(float deltaSeconds)
{
	Entity::Update(deltaSeconds);

	if (IsOffscreen())
	{
		m_willSpawnDebris = false;
		Die();
	}
	if (m_ageSeconds > 2.0f)
	{
		m_willSpawnDebris = false;
		Die();
	}
}

//-------------------------------------------------------------------------
void Bullet::Render() const
{
	Vertex tempWorldVerts[NUM_BULLET_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_BULLET_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	
	TransformVertexArrayXY3D(NUM_BULLET_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_BULLET_VERTS, tempWorldVerts);
}

//-------------------------------------------------------------------------
void Bullet::InitializeLocalVerts()
{
	// Vertex 0: Head of bullet
	// Vertex 1, 2: Wings of bullet
	m_localVerts[0].m_position = Vec3(0.5f, 0.0f, 0.0f);
	m_localVerts[1].m_position = Vec3(0.0f, 0.5f, 0.0f);
	m_localVerts[2].m_position = Vec3(0.0f, -0.5f, 0.0f);
	m_localVerts[0].m_color = Rgba8(255, 255, 255, 255);
	m_localVerts[1].m_color = m_bulletColor;
	m_localVerts[2].m_color = m_bulletColor;
	
	// Tail of bullet
	m_localVerts[3].m_position = Vec3(0.0f, -0.5f, 0.0f);
	m_localVerts[4].m_position = Vec3(0.0f, 0.5f, 0.0f);
	m_localVerts[5].m_position = Vec3(-2.0f, 0.0f, 0.0f);
	m_localVerts[3].m_color = m_bulletTrailColor;
	m_localVerts[4].m_color = m_bulletTrailColor;
	m_localVerts[5].m_color = Rgba8(0, 0, 255, 0);
}