#include "Game/Bullet.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"

//TODO: UNCOMMENT AFTER FUNCTIONALITY WORKS
Bullet::Bullet(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos)
{
	m_physicsRadius = GameCommon::BULLET_PHYSICS_RADIUS;
	m_cosmeticRadius = GameCommon::BULLET_COSMETIC_RADIUS;
	//m_position = startPos; // start pos is at the ships nose
	//m_velocity = Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees)) * GameCommon::BULLET_SPEED;
	InitializeLocalVerts();
}

Bullet::~Bullet()
{
}



void Bullet::Update(float deltaSeconds)
{
	
	m_position += m_velocity * deltaSeconds;
	if (IsOffscreen())
	{
		m_isDead = true;
		m_isGarbage = true;
	}
	// TODO: If bullet hits asteroid, 
	// set m_isDead = true; m_isGarbage = true;
	
}
void Bullet::Render() const
{
	
	Vertex tempWorldVerts[NUM_BULLET_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_BULLET_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	g_engine->m_renderer->DrawVertexArray(NUM_BULLET_VERTS, tempWorldVerts);

}

void Bullet::InitializeLocalVerts()
{
	// Vertex 0: Head of bullet
	// Vertex 1, 2: Wings of bullet
	m_localVerts[0].m_position = Vec3(0.5f, 0.0f, 0.0f);
	m_localVerts[1].m_position = Vec3(0.0f, 0.5f, 0.0f);
	m_localVerts[2].m_position = Vec3(0.0f, -0.5f, 0.0f);
	m_localVerts[0].m_color = Rgba8(255, 255, 255, 255);
	m_localVerts[1].m_color = Rgba8(255, 255, 0, 255);
	m_localVerts[2].m_color = Rgba8(255, 255, 0, 255);
	
	// Tail of bullet
	m_localVerts[3].m_position = Vec3(0.0f, -0.5f, 0.0f);
	m_localVerts[4].m_position = Vec3(0.0f, 0.5f, 0.0f);
	m_localVerts[5].m_position = Vec3(-2.0f, 0.0f, 0.0f);
	m_localVerts[3].m_color = Rgba8(255, 0, 0, 255);
	m_localVerts[4].m_color = Rgba8(255, 0, 0, 255);
	m_localVerts[5].m_color = Rgba8(255, 0, 0, 0);
	
}