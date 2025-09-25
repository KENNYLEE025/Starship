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

//-------------------------------------------------------------------------
Debris::Debris(Game* owner, Vec2 const& startPos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds)
	: Entity(owner, startPos, velocity)
	, m_lifespanSeconds(lifetimeSeconds)
	, m_radius(radius)
	, m_color(color)
{

	for (int vertIndex = 0; vertIndex < DEBRIS_NUM_VERTS; vertIndex++)
	{
		float angle = g_rng->RollRandomFloatInRange(0.f, 360.f);
		float dist = g_rng->RollRandomFloatInRange(0.f, m_radius);
		m_localVerts[vertIndex].m_position = Vec3(CosDegrees(angle) * dist, SinDegrees(angle) * dist, 0.f);
		m_localVerts[vertIndex].m_color = m_color;
	}

	m_isGarbage = false;
	m_isDead = false;

	m_cosmeticRadius = CalculateCosmeticRadius();
	m_physicsRadius = g_rng->RollRandomFloatInRange(m_cosmeticRadius * 0.5f, m_cosmeticRadius * 0.75f);
	m_angularVelocityDegrees = g_rng->RollRandomFloatInRange(-200.f, 200.f);

	InitializeLocalVerts();
}

//-------------------------------------------------------------------------
Debris::~Debris()
{

}

//-------------------------------------------------------------------------
void Debris::Update(float deltaSeconds)
{
	Entity::Update(deltaSeconds);
 	if (m_ageSeconds > 2.0f)
	{
		Die();
	}
}

//-------------------------------------------------------------------------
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

//-------------------------------------------------------------------------
float Debris::CalculateCosmeticRadius()
{
	float cosmeticRadius = 0.f;
	float currentVertexRadius;
	for (int debrisIndex = 0; debrisIndex < DEBRIS_NUM_VERTS; debrisIndex++)
	{
		currentVertexRadius = GetDistance2D(Vec2(0.f, 0.f), Vec2(m_localVerts[debrisIndex].m_position.x, m_localVerts[debrisIndex].m_position.y));
		if ( currentVertexRadius > cosmeticRadius)
		{
			cosmeticRadius = currentVertexRadius;
		}
	}
	return cosmeticRadius;
}

//-------------------------------------------------------------------------
void Debris::InitializeLocalVerts()
{
	// Get random radii for each point of debris
	float debrisRadii[NUM_DEBRIS_TRIS] = {};
	for (int sideNum = 0; sideNum < NUM_DEBRIS_TRIS; sideNum++)
	{
		debrisRadii[sideNum] = g_rng->RollRandomFloatInRange(0.1f, m_radius);
	}

	constexpr float degreesPerDebrisSide = 360.f / (float)NUM_DEBRIS_TRIS;
	Vec2 debrisLocalVertsPositions[NUM_DEBRIS_TRIS] = {};

	for (int sideNum = 0; sideNum < NUM_DEBRIS_TRIS; sideNum++)
	{
		float angleDegrees = (float)sideNum * degreesPerDebrisSide;
		float radius = debrisRadii[sideNum];
		debrisLocalVertsPositions[sideNum].x = CosDegrees(angleDegrees) * radius;
		debrisLocalVertsPositions[sideNum].y = SinDegrees(angleDegrees) * radius;
	}

	for (int triNum = 0; triNum < NUM_DEBRIS_TRIS; triNum++)
	{
		int startRadiusIndex = triNum;
		int endRadiusIndex = (triNum + 1) % NUM_DEBRIS_TRIS;
		int firstVertIndex = (triNum * 3) + 0;
		int secondVertIndex = (triNum * 3) + 1;
		int thirdVertIndex = (triNum * 3) + 2;

		Vec2 secondVertsOfs = debrisLocalVertsPositions[startRadiusIndex];
		Vec2 thirdVertsOfs = debrisLocalVertsPositions[endRadiusIndex];

		m_localVerts[firstVertIndex].m_position = Vec3(0.f, 0.f, 0.f);
		m_localVerts[secondVertIndex].m_position = Vec3(secondVertsOfs.x, secondVertsOfs.y, 0.f);
		m_localVerts[thirdVertIndex].m_position = Vec3(thirdVertsOfs.x, thirdVertsOfs.y, 0.f);

 		for (int vertIndex = 0; vertIndex < 3; vertIndex++)
		{
			int currentVertIndex = (triNum * 3) + vertIndex;
			m_localVerts[currentVertIndex].m_color = m_color;
		}
	}
}