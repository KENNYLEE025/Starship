#include "Game/Asteroid.hpp"
#include "Game/GameCommon.hpp"

//-------------------------------------------------------------------------
Asteroid::Asteroid(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_physicsRadius = ASTEROID_PHYSICS_RADIUS;
	m_cosmeticRadius = ASTEROID_COSMETIC_RADIUS;
	m_position = startPos;
	m_angularVelocityDegrees = g_rng->RollRandomFloatInRange(-200.f, 200.f);

	InitializeLocalVerts();

	m_cosmeticRadius = CalculateCosmeticRadius(NUM_ASTEROID_VERTS, m_localVerts);
	m_physicsRadius = g_rng->RollRandomFloatInRange(m_cosmeticRadius * 0.5f, m_cosmeticRadius * 0.75f);
}

//-------------------------------------------------------------------------
Asteroid::~Asteroid()
{
}

//-------------------------------------------------------------------------
void Asteroid::Update(float deltaSeconds)
{
	m_position += m_velocity * deltaSeconds;
	m_orientationDegrees += m_angularVelocityDegrees * deltaSeconds;

    WrapPositionWithinScreen(m_position);
}

//-------------------------------------------------------------------------
//TODO REFACTOR TO ENTITY CLASS
void Asteroid::WrapPositionWithinScreen(Vec2& position)
{
	if (position.x + ASTEROID_COSMETIC_RADIUS < 0.f)
	{
		position.x += WORLD_SIZE_X + (ASTEROID_COSMETIC_RADIUS * 2);
	}
	else if (position.x - ASTEROID_COSMETIC_RADIUS > WORLD_SIZE_X)
	{
		position.x -= WORLD_SIZE_X + (ASTEROID_COSMETIC_RADIUS * 2);
	}
	if (position.y + ASTEROID_COSMETIC_RADIUS < 0.f)
	{
 		position.y += WORLD_SIZE_Y + (ASTEROID_COSMETIC_RADIUS * 2);
	}
	else if (position.y - ASTEROID_COSMETIC_RADIUS > WORLD_SIZE_Y)
	{
		position.y -= WORLD_SIZE_Y + (ASTEROID_COSMETIC_RADIUS * 2);
	}
}

//-------------------------------------------------------------------------
//TODO: REFACTOR FOR ENTITY CLASS
void Asteroid::TakeDamage(int m_damage)
{
	m_health -= m_damage;
    if (m_health <= 0)
    {
        Die();
    }
}

//-------------------------------------------------------------------------
void Asteroid::Render() const
{
	Vertex tempAsteroidWorldVerts[NUM_ASTEROID_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_ASTEROID_VERTS; vertIndex++)
	{
		// Copy local vertex
		tempAsteroidWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}

	TransformVertexArrayXY3D(NUM_ASTEROID_VERTS, tempAsteroidWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_ASTEROID_VERTS, tempAsteroidWorldVerts);
}

//-------------------------------------------------------------------------
void Asteroid::InitializeLocalVerts()
{
 	//Pre-compute random radii along each triangle-seam (at each outer vertex)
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

//-------------------------------------------------------------------------
void Asteroid::Die()
{
    m_isDead = true; 
    m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(3, 12);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, ASTEROID_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
}