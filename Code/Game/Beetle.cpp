#include "Game/Beetle.hpp"

#include "Game/App.hpp"
#include "Game/PlayerShip.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Renderer.hpp"

//-------------------------------------------------------------------------
Beetle::Beetle(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_maxHealth = 4;
	IncreaseMaxHealthPerRound();	
	m_health = m_maxHealth;
	m_damage = 1;

	InitializeLocalVerts();

	CalculateCosmeticPhysicsRadii(NUM_BEETLE_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
Beetle::~Beetle()
{

}

//-------------------------------------------------------------------------
void Beetle::Update(float deltaSeconds)
{
	//Keep locking orienting to player ship
	if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
	{
		Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
		m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);

		
		Vec2 forward = Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));
		m_velocity = forward * BEETLE_SPEED;
	}
	
	m_position += m_velocity * deltaSeconds;
}

//-------------------------------------------------------------------------
void Beetle::Render() const
{
	Vertex tempWorldVerts[NUM_BEETLE_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_BEETLE_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	TransformVertexArrayXY3D(NUM_BEETLE_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_BEETLE_VERTS, tempWorldVerts);
}


//-------------------------------------------------------------------------
void Beetle::InitializeLocalVerts()
{
	// Front body
	m_localVerts[0].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[1].m_position = Vec3(0.f, -1.f, 0.f);
	m_localVerts[2].m_position = Vec3(1.f, 0.f, 0.f);

	// Abdomen
	m_localVerts[3].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[4].m_position = Vec3(-2.f, 0.f, 0.f);
	m_localVerts[5].m_position = Vec3(0.f, -1.f, 0.f);

	// Left Front Leg
	m_localVerts[6].m_position = Vec3(0.5f, 0.5f, 0.f);
	m_localVerts[7].m_position = Vec3(1.5f, 1.f, 0.f);
	m_localVerts[8].m_position = Vec3(1.5f, 1.5f, 0.f);

	m_localVerts[9].m_position = Vec3(1.5f, 1.f, 0.f);
	m_localVerts[10].m_position = Vec3(1.75f, 0.5f, 0.f);
	m_localVerts[11].m_position = Vec3(1.5f, 1.5f, 0.f);

	// Right Front Leg
	m_localVerts[12].m_position = Vec3(0.5f, -0.5f, 0.f);
	m_localVerts[13].m_position = Vec3(1.5f, -1.f, 0.f);
	m_localVerts[14].m_position = Vec3(1.5f, -1.5f, 0.f);

	m_localVerts[15].m_position = Vec3(1.5f, -1.f, 0.f);
	m_localVerts[16].m_position = Vec3(1.75f, -0.5f, 0.f);
	m_localVerts[17].m_position = Vec3(1.5f, -1.5f, 0.f);

	// Left Middle Leg
	m_localVerts[18].m_position = Vec3(0.f, 1.f, 0.f);
	m_localVerts[19].m_position = Vec3(-0.5f, 1.75f, 0.f);
	m_localVerts[20].m_position = Vec3(-0.5f, 1.5f, 0.f);

	m_localVerts[21].m_position = Vec3(-0.5f, 1.75f, 0.f);
	m_localVerts[22].m_position = Vec3(-1.f, 1.5f, 0.f);
	m_localVerts[23].m_position = Vec3(-0.5f, 1.5f, 0.f);

	// Right Middle Leg
	m_localVerts[24].m_position = Vec3(0.f, -1.f, 0.f);
	m_localVerts[25].m_position = Vec3(-0.5f, -1.5f, 0.f);
	m_localVerts[26].m_position = Vec3(-0.5f, -1.75f, 0.f);

	m_localVerts[27].m_position = Vec3(-0.5f, -1.75f, 0.f);
	m_localVerts[28].m_position = Vec3(-0.5f, -1.5f, 0.f);
	m_localVerts[29].m_position = Vec3(-1.f, -1.5f, 0.f);

	// Left Back Leg
	m_localVerts[30].m_position = Vec3(-1.0f, 0.5f, 0.f);
	m_localVerts[31].m_position = Vec3(-1.5f, 1.0f, 0.f);
	m_localVerts[32].m_position = Vec3(-1.5f, 1.5f, 0.f);

	m_localVerts[33].m_position = Vec3(-1.75f, 0.5f, 0.f);
	m_localVerts[34].m_position = Vec3(-1.5f, 1.0f, 0.f);
	m_localVerts[35].m_position = Vec3(-1.5f, 1.5f, 0.f);

	// Right Back Leg
	m_localVerts[36].m_position = Vec3(-1.0f, -0.5f, 0.f);
	m_localVerts[37].m_position = Vec3(-1.5f, -1.0f, 0.f);
	m_localVerts[38].m_position = Vec3(-1.5f, -1.5f, 0.f);

	m_localVerts[39].m_position = Vec3(-1.75f, -0.5f, 0.f);
	m_localVerts[40].m_position = Vec3(-1.5f, -1.5f, 0.f);
	m_localVerts[41].m_position = Vec3(-1.5f, -1.0f, 0.f);

	/*for (int vertIndex = 0; vertIndex < NUM_BEETLE_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = Rgba8(0, 125, 0, 255);
	}*/

	for (int vertIndex = 0; vertIndex < NUM_BEETLE_VERTS; vertIndex++)
	{
		Vec3 const& pos = m_localVerts[vertIndex].m_position;

		// Gradient factor based on X position (front-to-back)
		float gradientFactor = RangeMapClamped(pos.x, 1.5f, -2.f, 0.f, 1.f);

		// Front = bright green, Back = dark olive
		Rgba8 frontColor = Rgba8(50, 255, 50, 255);
		Rgba8 backColor = Rgba8(0, 60, 0, 255);

		// Interpolate between front and back
		unsigned char r = (unsigned char)Interpolate((float)frontColor.r, (float)backColor.r, gradientFactor);
		unsigned char g = (unsigned char)Interpolate((float)frontColor.g, (float)backColor.g, gradientFactor);
		unsigned char b = (unsigned char)Interpolate((float)frontColor.b, (float)backColor.b, gradientFactor);
		unsigned char a = 255;

		if (pos.x > 0.5f || pos.x < -0.5f)
		{
			r = (unsigned char)(r * 0.6f);
			g = (unsigned char)(g * 0.6f);
			b = (unsigned char)(b * 0.6f);
		}

		m_localVerts[vertIndex].m_color = Rgba8(r, g, b, a);
	}
}

//-------------------------------------------------------------------------
void Beetle::Die()
{
	m_isDead = true;
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, BEETLE_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
	g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}