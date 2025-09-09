#include "Game/Playership.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Engine.cpp"
#include "GameCommon.hpp"

PlayerShip::PlayerShip(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos)
{
	m_physicsRadius = GameCommon::PLAYER_SHIP_PHYSICS_RADIUS;
	m_cosmeticRadius = GameCommon::PLAYER_SHIP_COSMETIC_RADIUS;
	
	InitializeLocalVerts();
}

PlayerShip::~PlayerShip()
{
}

void PlayerShip::Update(float deltaSeconds)
{
	m_position += m_velocity * deltaSeconds;
}

void PlayerShip::Render() const
{
	if (m_isDead)
		return;

	Vertex tempShipWorldVerts[NUM_SHIP_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_SHIP_VERTS; vertIndex++)
	{
		tempShipWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}

	g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, tempShipWorldVerts);
}

void PlayerShip::InitializeLocalVerts()
{
	// Nose of Ship: D
	m_localVerts[0].m_position = Vec3(1.f, 0.f, 0.f);
	m_localVerts[1].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[2].m_position = Vec3(0.f, -1.f, 0.f);

	// Left Wing of Ship: A
	m_localVerts[3].m_position = Vec3(2.0f, 1.0f, 0.0f);
	m_localVerts[4].m_position = Vec3(0.0f, 2.0f, 0.0f);
	m_localVerts[5].m_position = Vec3(-2.0f, 1.0f, 0.0f);

	// Right Wing of Ship: E
	m_localVerts[6].m_position = Vec3(-2.0f, -1.0f, 0.0f);
	m_localVerts[7].m_position = Vec3(-2.0f, -1.0f, 0.0f);
	m_localVerts[8].m_position = Vec3(0.0f, -2.0f, 0.0f);

	// Body (quad-tri 1 of 2): C
	m_localVerts[9].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[10].m_position = Vec3(-2.0f, -1.f, 0.f);
	m_localVerts[11].m_position = Vec3(0.0f, -1.f, 0.0f);

	// Body (quad-tri 2 of 2): B
	m_localVerts[12].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[13].m_position = Vec3(-2.0f, 1.0f, 0.0f);
	m_localVerts[14].m_position = Vec3(-2.0f, -1.f, 0.f);

	for (int vertIndex = 0; vertIndex < NUM_SHIP_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = Rgba8(102, 153, 204, 255);
	}
}
