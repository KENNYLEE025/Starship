// USE 03: 13:33
#include "Game/Asteroid.hpp"

//Asteroid::~Asteroid()
//{
//}



/* TODO: UNCOMMENT AFTER REFACTORING
void Asteroid::Render() const 
{
	if (m_isDead)
		return;
	Vertex tempWorldVerts[NUM_ASTEROID_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_ASTEROID_VERTS; vertIndex++)
	{
		tempWorldVerts = m_localVerts[vertIndex];
	}

	TransformVertexArrayXY3D(NUM_ASTEROID_VERTS, &tempWorldVerts[0], 1.f, m_orientationDegrees, m_position);
	g_theRenderer->DrawVertexArray(NUM_ASTEROID_VERTS, tempWorldVerts);
}
*/

/* TODO: UNCOMMENT AFTER REFACTORING

void Asteroid::InitializeLocalVerts()
{
	//Pre-compute random radii along each triangle-seam (at each outer vertex)
	float asteroidRadii[NUM_ASTEROID_SIDES] = {};
	for (int sideNum = 0; sideNum < NUM_ASTEROID_SIDES; sideNum++)
	{
		asteroidRadii[sideNum] = g_rng.GetRandomFloatInRange(m_physicsRadius, m_cosmeticRadius);
	}
	
	//Pre-Compute 2D vertex offsets
	constexpr float degreesPerAsteroidSide = 360.f / (float)NUM_ASTEROID_SIDES;
	Vec2 asteroidSideOuterVerts[NUM_ASTEROID_SIDES] = {};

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
		m_localVerts[vertIndex].m_color = Rgba8(100, 100, 100);
	}
	
}
*/