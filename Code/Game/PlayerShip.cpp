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
	Vertex shipVerts[3];

	shipVerts[0].m_position = Vec3(m_position.x + 4, m_position.y, 0.f);		// Maybe refactor to prevent magic numbers
	shipVerts[1].m_position = Vec3(m_position.x - 2, m_position.y - 2, 0.f);
	shipVerts[2].m_position = Vec3(m_position.x - 2, m_position.y + 2, 0.f);

	shipVerts[0].m_color = Rgba8(255, 255, 255, 255);
	shipVerts[1].m_color = Rgba8(0, 127, 255, 255);
	shipVerts[2].m_color = Rgba8(0, 0, 0, 255);

	shipVerts[0].m_uvTexCoords = Vec2(0.f, 0.f);
	shipVerts[1].m_uvTexCoords = Vec2(0.f, 0.f);
	shipVerts[2].m_uvTexCoords = Vec2(0.f, 0.f);

	g_engine->m_renderer->DrawVertexArray(3, shipVerts);
}

void PlayerShip::InitializeLocalVerts()
{
	//m_localVerts[0].m_position = Vec3(1.f, 0.f, 0.f);
	//m_localVerts[1].m_position = Vec3(0.f, 1.f, 0.f);
}

