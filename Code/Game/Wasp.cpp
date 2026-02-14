#include "Game/Wasp.hpp"

#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Game/PlayerShip.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"

//-------------------------------------------------------------------------
Wasp::Wasp(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_maxHealth = 3;
	IncreaseMaxHealthPerRound();
	m_health = m_maxHealth;
	m_damage = 1;
	InitializeLocalVerts();

	CalculateCosmeticPhysicsRadii(NUM_WASP_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
Wasp::~Wasp()
{

}

//-------------------------------------------------------------------------
void Wasp::Die()
{
	m_isDead = true; 
	m_isGarbage = true;
	m_game->m_isEnemyDeathScreenShaking = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, WASP_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
	g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}

//-------------------------------------------------------------------------
void Wasp::Update()
{
	float deltaSeconds = (float)m_game->GetDeltaSeconds();
	PlayerShip* player = m_game->m_playerShip;
	if (player && !player->m_isDead)
	{
		Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
		Vec2 direction = toPlayer.GetNormalized();
		m_orientationDegrees = Atan2Degrees(direction.y, direction.x);

		m_velocity += direction * WASP_ACCELERATION * deltaSeconds;
	}
	else
	{
		Vec2 forwardNormal = GetForwardNormal();
		m_velocity += forwardNormal * WASP_ACCELERATION * deltaSeconds;
	}

	m_velocity.ClampLength(WASP_MAX_SPEED);
	m_position += m_velocity * deltaSeconds;
}

//-------------------------------------------------------------------------
void Wasp::Render() const 
{
	Vertex tempWorldVerts[NUM_WASP_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_WASP_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}

	TransformVertexArrayXY3D(NUM_WASP_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_WASP_VERTS, tempWorldVerts);
}

//-------------------------------------------------------------------------
void Wasp::InitializeLocalVerts()
{
	// Head
	m_localVerts[0].m_position = Vec3(1.5f, -0.5f, 0.0f);
	m_localVerts[1].m_position = Vec3(2.0f, 0.0f, 0.0f);
	m_localVerts[2].m_position = Vec3(1.5f, 0.5f, 0.0f);

	m_localVerts[3].m_position = Vec3(1.5f, -0.5f, 0.0f);
	m_localVerts[4].m_position = Vec3(1.5f, 0.5f, 0.0f);
	m_localVerts[5].m_position = Vec3(1.0f, 0.0f, 0.0f);

	// Abdomen
	m_localVerts[6].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[7].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[8].m_position = Vec3(1.0f, 0.0f, 0.0f);

	m_localVerts[9].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[10].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[11].m_position = Vec3(-2.0f, 0.0f, 0.0f);

	// Right Wing
	m_localVerts[12].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[13].m_position = Vec3(0.0f, -1.75f, 0.0f);
	m_localVerts[14].m_position = Vec3(0.75f, -1.75f, 0.0f);

	m_localVerts[15].m_position = Vec3(0.25f, -1.25f, 0.0f);
	m_localVerts[16].m_position = Vec3(0.5f, -1.5f, 0.0f);
	m_localVerts[17].m_position = Vec3(0.75f, -1.25f, 0.0f);

	m_localVerts[18].m_position = Vec3(0.0f, -1.0f, 0.0f);
	m_localVerts[19].m_position = Vec3(-1.5f, -1.0f, 0.0f);
	m_localVerts[20].m_position = Vec3(0.0f, -1.5f, 0.0f);

	// Left Wing
	m_localVerts[21].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[22].m_position = Vec3(0.75f, 1.75f, 0.0f);
	m_localVerts[23].m_position = Vec3(0.0f, 1.75f, 0.0f);

	m_localVerts[24].m_position = Vec3(0.25f, 1.25f, 0.0f);
	m_localVerts[25].m_position = Vec3(0.75f, 1.25f, 0.0f);
	m_localVerts[26].m_position = Vec3(0.5f, 1.5f, 0.0f);

	m_localVerts[27].m_position = Vec3(0.0f, 1.0f, 0.0f);
	m_localVerts[28].m_position = Vec3(0.0f, 1.5f, 0.0f);
	m_localVerts[29].m_position = Vec3(-1.5f, 1.0f, 0.0f);

	for (int vertIndex = 0; vertIndex < NUM_WASP_VERTS; vertIndex++)
	{
		Vec3 const& pos = m_localVerts[vertIndex].m_position;

		// Vertex Aliases
		const float vertexX = pos.x;
		const float vertexY = pos.y;
		const float absY = fabsf(vertexY);

		// Wasp Region Bodies
		const float headMinX = 1.0f;		// start of head
		const float headMaxX = 2.0f;		// tip of head
		const float abdomenMinX = -2.0f;	// tip of abdomen
		const float abdomenMaxX = 1.0f;		// start of abdomen (where it meets head)
		const float wingMinY = 0.9f;		// start of wings vertically
		const float wingMaxY = 1.75f;		// tip of wings vertically

		Rgba8 color;

		// Head
		if (vertexX > headMinX)
		{
			float t = RangeMapClamped(vertexX, headMinX, headMaxX, 0.f, 1.f);
			Rgba8 brightYellow(255, 220, 0, 255);
			Rgba8 amberOrange(200, 100, 0, 255);

			color = Rgba8(
				(unsigned char)Interpolate(amberOrange.r, brightYellow.r, t),
				(unsigned char)Interpolate(amberOrange.g, brightYellow.g, t),
				(unsigned char)Interpolate(amberOrange.b, brightYellow.b, t),
				255
			);
		}
		// Abdomen
		else if (vertexX <= abdomenMaxX && vertexX >= abdomenMinX)
		{
			float t = RangeMapClamped(vertexX, abdomenMaxX, abdomenMinX, 0.f, 1.f);
			Rgba8 brightYellow(255, 220, 0, 255);
			Rgba8 darkBrown(30, 20, 10, 255);

			color = Rgba8(
				(unsigned char)Interpolate(brightYellow.r, darkBrown.r, t),
				(unsigned char)Interpolate(brightYellow.g, darkBrown.g, t),
				(unsigned char)Interpolate(brightYellow.b, darkBrown.b, t),
				255
			);
		}
		// Wings
		else if (absY > wingMinY && absY <= wingMaxY)
		{
			float t = RangeMapClamped(absY, wingMinY, wingMaxY, 0.f, 1.f);
			Rgba8 baseTint(210, 230, 255, 80);   // translucent light cyan
			Rgba8 edgeTint(180, 160, 255, 120);  // soft purple edge

			color = Rgba8(
				(unsigned char)Interpolate(baseTint.r, edgeTint.r, t),
				(unsigned char)Interpolate(baseTint.g, edgeTint.g, t),
				(unsigned char)Interpolate(baseTint.b, edgeTint.b, t),
				(unsigned char)Interpolate(baseTint.a, edgeTint.a, t)
			);
		}
		// Default color
		else
		{
			color = m_color;
		}

		m_localVerts[vertIndex].m_color = color;
	}
}