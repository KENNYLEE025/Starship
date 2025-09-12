#include "Engine/Core/VertexUtils.hpp"
#include "Game/Asteroid.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Game/App.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "GameCommon.hpp"


Asteroid::Asteroid(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos)
{
	m_physicsRadius = ASTEROID_PHYSICS_RADIUS;
	m_cosmeticRadius = ASTEROID_COSMETIC_RADIUS;
	m_position = startPos;
	m_angularVelocityDegrees = g_rng->RollRandomFloatInRange(-200.f, 200.f);
    m_velocity.x;

	InitializeLocalVerts();
}

Asteroid::~Asteroid()
{
}

void Asteroid::Update(float deltaSeconds)
{
	m_position += m_velocity * deltaSeconds;
	m_orientationDegrees += m_angularVelocityDegrees * deltaSeconds;
    if (IsOffscreen())
    {
        Die();
	}
}


void Asteroid::Render() const
{
	Vertex tempAsteroidWorldVerts[NUM_ASTEROID_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_ASTEROID_VERTS; vertIndex++)
	{
		// Copy local vertex
		tempAsteroidWorldVerts[vertIndex] = m_localVerts[vertIndex];

		// Rotate around origin
		Vec3 localPos = m_localVerts[vertIndex].m_position;
		float radians = ConvertDegreesToRadians(m_orientationDegrees);
		float cosTheta = CosDegrees(m_orientationDegrees);
		float sinTheta = SinDegrees(m_orientationDegrees);
		float x = localPos.x * cosTheta - localPos.y * sinTheta;
		float y = localPos.x * sinTheta + localPos.y * cosTheta;

		// Translate to world position
		tempAsteroidWorldVerts[vertIndex].m_position.x = x + m_position.x;
		tempAsteroidWorldVerts[vertIndex].m_position.y = y + m_position.y;
	}

	//TransformVertexArrayXY3D(NUM_ASTEROID_VERTS, tempAsteroidWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_ASTEROID_VERTS, tempAsteroidWorldVerts);
}

void Asteroid::InitializeLocalVerts()
{
 	////Pre-compute random radii along each triangle-seam (at each outer vertex)
 	float asteroidRadii[NUM_ASTEROID_SIDES] = {};
 	for (int sideNum = 0; sideNum < NUM_ASTEROID_SIDES; sideNum++)
 	{
 		asteroidRadii[sideNum] = g_rng->RollRandomFloatInRange(m_physicsRadius, m_cosmeticRadius);
 	}
 	
 	//Pre-Compute 2D vertex offsets
 	constexpr float degreesPerAsteroidSide = 360.f / (float)NUM_ASTEROID_SIDES;
 	Vec2 asteroidLocalVertPositions[NUM_ASTEROID_SIDES] = {};
 
 	for (int sideNum = 0; sideNum < NUM_ASTEROID_SIDES; sideNum++)
 	{
 		float degrees = degreesPerAsteroidSide * (float)sideNum;
 		float radius = asteroidRadii[sideNum];
        asteroidLocalVertPositions[sideNum].x = radius * CosDegrees(degrees);
        asteroidLocalVertPositions[sideNum].y = radius * SinDegrees(degrees);
    }
 
 	//Build triangles
 	for (int triNum = 0; triNum < NUM_ASTEROID_TRIS; triNum++)
 	{
 		int startRadiusIndex = triNum;
 		int endRadiusIndex = (triNum + 1) % NUM_ASTEROID_SIDES;
 		int firstVertIndex = (triNum * 3) + 0;
 		int secondVertIndex = (triNum * 3) + 1;
 		int thirdVertIndex = (triNum * 3) + 2;
 		Vec2 secondVertOfs = asteroidLocalVertPositions[startRadiusIndex];
 		Vec2 thirdVertOfs = asteroidLocalVertPositions[endRadiusIndex];
    	m_localVerts[firstVertIndex].m_position = Vec3(0.f, 0.f, 0.f);
 		m_localVerts[secondVertIndex].m_position = Vec3(secondVertOfs.x, secondVertOfs.y, 0.f);
 		m_localVerts[thirdVertIndex].m_position = Vec3(thirdVertOfs.x, thirdVertOfs.y, 0.f);
 	}
 
 	// Set colors
 	for (int vertIndex = 0; vertIndex < NUM_ASTEROID_VERTS; vertIndex++)
 	{
 		m_localVerts[vertIndex].m_color = Rgba8(100, 100, 100, 255);
 	}
	
}
