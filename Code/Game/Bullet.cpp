#include "Game/Bullet.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/MathUtils.hpp"

//TODO: UNCOMMENT AFTER FUNCTIONALITY WORKS
Bullet::Bullet(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos)
{
	m_physicsRadius = BULLET_PHYSICS_RADIUS;
	m_cosmeticRadius = BULLET_COSMETIC_RADIUS;
	m_velocity = GetForwardNormal() * BULLET_SPEED;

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
		Die();
	}
}

void Bullet::Render() const
{
	Vertex tempWorldVerts[NUM_BULLET_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_BULLET_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	
		Vec3 localPos = m_localVerts[vertIndex].m_position;
		float radians = ConvertDegreesToRadians(m_orientationDegrees);
		float cosTheta = CosDegrees(m_orientationDegrees);
		float sinTheta = SinDegrees(m_orientationDegrees);
		float x = localPos.x * cosTheta - localPos.y * sinTheta;
		float y = localPos.x * sinTheta + localPos.y * cosTheta;

		tempWorldVerts[vertIndex].m_position.x = x + m_position.x;
		tempWorldVerts[vertIndex].m_position.y = y + m_position.y;
	}
	
	//TransformVertexArrayXY3D(NUM_BULLET_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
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