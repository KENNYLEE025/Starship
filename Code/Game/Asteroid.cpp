#include "Game/Asteroid.hpp"

#include "Game/GameCommon.hpp"

//-------------------------------------------------------------------------
Asteroid::Asteroid(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_physicsRadius = ASTEROID_PHYSICS_RADIUS;
	m_cosmeticRadius = ASTEROID_COSMETIC_RADIUS;
	m_position = startPos;
	m_angularVelocityDegrees = g_rng->RollRandomFloatInRange(MIN_ASTEROID_ANGULAR_VELOCITY_DEGREES, MAX_ASTEROID_ANGULAR_VELOCITY_DEGREES);
    
    m_maxHealth = 5;
    m_health = m_maxHealth;
    m_damage = 1;

	InitializeLocalVerts();

    CalculateCosmeticPhysicsRadii(NUM_ASTEROID_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
Asteroid::~Asteroid()
{
}

//-------------------------------------------------------------------------
void Asteroid::Update(float deltaSeconds)
{
    Entity::Update(deltaSeconds);
    Entity::WrapPositionWithinScreen(m_position, ASTEROID_COSMETIC_RADIUS);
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
 	for (int sideNum = 0; sideNum < NUM_ASTEROID_TRIS; sideNum++)
 	{
 		int startRadiusIndex = sideNum;
 		int endRadiusIndex = (sideNum + 1) % NUM_ASTEROID_SIDES;

 		int firstVertIndex = (sideNum * 3) + 0;
 		int secondVertIndex = (sideNum * 3) + 1;
 		int thirdVertIndex = (sideNum * 3) + 2;

 		Vec2 secondVertOfs = asteroidLocalVertPositions[startRadiusIndex];
 		Vec2 thirdVertOfs = asteroidLocalVertPositions[endRadiusIndex];

    	m_localVerts[firstVertIndex].m_position = Vec3(0.f, 0.f, 0.f);
 		m_localVerts[secondVertIndex].m_position = Vec3(secondVertOfs.x, secondVertOfs.y, 0.f);
 		m_localVerts[thirdVertIndex].m_position = Vec3(thirdVertOfs.x, thirdVertOfs.y, 0.f);
 	}
 
	// Gradient colors for the asteroid
	Rgba8 centerColor(80, 80, 80, 255);   // dark gray core
	Rgba8 edgeColor(160, 160, 160, 255);  // lighter gray edges

    for (int asteroidVertexIndex = 0; asteroidVertexIndex < NUM_ASTEROID_VERTS; asteroidVertexIndex++) 
    {    
        m_localVerts[asteroidVertexIndex].m_color = m_color;
    }
}

//-------------------------------------------------------------------------
void Asteroid::Die()
{
    m_isDead = true; 
    m_isGarbage = true;
    m_game->m_isEnemyDeathScreenShaking = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, ASTEROID_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
    g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}