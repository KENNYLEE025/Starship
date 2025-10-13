#include "Game/Embermoth.hpp"

#include "Game/App.hpp"
#include "Game/PlayerShip.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Game/Game.hpp"
#include "Engine/Renderer/Camera.hpp"

//-------------------------------------------------------------------------
Embermoth::Embermoth(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_maxHealth = 5;

	//TODO Create Special Case for Embermoth as they spawn at wave 5
	m_health = m_maxHealth;
	m_damage = 1;
	m_mothState = MOTH_STATE::MOVING;
	
	InitializeLocalVerts();
	CalculateCosmeticPhysicsRadii(NUM_EMBERMOTH_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
Embermoth::~Embermoth()
{

}

//-------------------------------------------------------------------------
void Embermoth::Update(float deltaSeconds)
{
	AABB2 visibleScreen(m_game->m_playerViewCamera->GetOrthoBottomLeft(), m_game->m_playerViewCamera->GetOrthoTopRight());
	if (m_mothState == MOTH_STATE::MOVING)
	{
		m_isLaserFired = false;
		//Keep locking orienting to player ship
		if (m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
		{
			Vec2 toPlayer = m_game->m_playerShip->m_position - m_position;
			m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);

			Vec2 forward = Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));
			m_velocity = forward * EMBERMOTH_SPEED;
		}

		m_position += m_velocity * deltaSeconds;

		
		// TODO If the embermoth is on screen, decrement the cooldown timer by deltaseconds
		if (visibleScreen.IsPointInside(m_position) && m_game->m_playerShip)
		{
			m_laserCooldownSeconds -= deltaSeconds;
		}

		if (m_laserCooldownSeconds < 0.f)
		{
			m_mothState = AIMING;
			m_laserCooldownSeconds = 2.0f;
			if (m_game->m_playerShip)
			{
				m_lockedAimPosition = m_game->m_playerShip->m_position;
			}
		}
		// If cooldowntimer reaches 0, enter AIMING state
	}
	else if (m_mothState == MOTH_STATE::AIMING)
	{
		DrawLaserLine(m_position, m_lockedAimPosition, EMBERMOTH_LASER_AIMING_THICKNESS);

		// Lock in last player's position and render translucent laser
		m_aimDurationSeconds -= deltaSeconds;
		m_isLaserFired = false;
		
		float aimingSeconds = m_aimDurationSeconds;
		
		// Rbga modifier
		float redAlphaModifer = 127 - RangeMap(aimingSeconds, 0, EMBERMOTH_LASER_WARMUP_SECONDS, 127, 255);
		
		for (int embermothIndex = 0; embermothIndex < NUM_LASER_VERTS; embermothIndex++)
		{
			m_laserVerts[embermothIndex].m_color.r = static_cast<unsigned char>(redAlphaModifer);
			m_laserVerts[embermothIndex].m_color.a = static_cast<unsigned char>(redAlphaModifer);
		}
		
		if (m_aimDurationSeconds < 0.f)
		{
			m_mothState = FIRING;
			m_aimDurationSeconds = 1.0f;
		}
	}
	else if (m_mothState == MOTH_STATE::FIRING)
	{
		DrawLaserLine(m_position, m_lockedAimPosition, EMBERMOTH_LASER_FIRED_MIN_THICKNESS);

		// Fire laser via m_laserVerts on Render()
		m_laserFiringSeconds -= deltaSeconds;
		m_isLaserFired = false; //TODO set to true

		float blueModifier = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, 0, 255);
		float greenModifier = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, 127, 255);
		float thicknessModifier = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, EMBERMOTH_LASER_FIRED_MIN_THICKNESS, EMBERMOTH_LASER_FIRED_MAX_THICKNESS);

		for (int embermothIndex = 0; embermothIndex < NUM_LASER_VERTS; embermothIndex++)
		{
			m_laserVerts[embermothIndex].m_color.r = 255;
			m_laserVerts[embermothIndex].m_color.g = static_cast<unsigned char>(greenModifier);
			m_laserVerts[embermothIndex].m_color.b = static_cast<unsigned char>(blueModifier);
			m_laserVerts[embermothIndex].m_color.a = 255;
		}

		//Check for laser collision before end of time of fire
		if (m_laserFiringSeconds < 0.f)
		{
			m_isLaserFired = false;
			m_mothState = MOVING;
			m_laserFiringSeconds = EMBERMOTH_FIRING_DURATION_SECONDS;
		}
	}
}

//-------------------------------------------------------------------------
void Embermoth::DrawLaserLine(Vec2 const& embermothPos, Vec2 const& playerShipPos, float thickness)
{
	Vec2 direction = (playerShipPos - embermothPos).GetNormalized();
	float maxDistance = 2500.f;

	Vec2 end = embermothPos + (direction * maxDistance);
	Vec2 perpendicular = direction.GetRotated90Degrees() * (thickness * 0.5f);

	Vec2 StartLeft = embermothPos + perpendicular;
	Vec2 StartRight = embermothPos - perpendicular;
	Vec2 EndLeft = end + perpendicular;
	Vec2 EndRight = end - perpendicular;

	//Vertex& verts = m_laserVerts;
	// Triangle of first half of line (SL, SR, ER)
	m_laserVerts[0].m_position = Vec3(StartLeft.x, StartLeft.y, 0.f);
	m_laserVerts[1].m_position = Vec3(StartRight.x, StartRight.y, 0.f);
	m_laserVerts[2].m_position = Vec3(EndRight.x, EndRight.y, 0.f);
	
	// Triangle of second half of line (SL, ER, EL)
	m_laserVerts[3].m_position = Vec3(StartLeft.x, StartLeft.y, 0.f);
	m_laserVerts[4].m_position = Vec3(EndRight.x, EndRight.y, 0.f);
	m_laserVerts[5].m_position = Vec3(EndLeft.x, EndLeft.y, 0.f);

	for (int vertexIndex = 0; vertexIndex < NUM_LASER_VERTS; vertexIndex++)
	{
		m_laserVerts[vertexIndex].m_color = Rgba8(139, 0, 0, 128);
	}

	// Calculate AABB2 based on laser hitbox
	Vec2 laserBoxCorners[4] = { StartLeft, StartRight, EndLeft, EndRight };
	float minX = laserBoxCorners[0].x;
	float maxX = laserBoxCorners[0].x;
	float minY = laserBoxCorners[0].y;
	float maxY = laserBoxCorners[0].y;

	for (int i = 1; i < 4; i++)
	{
		if (minX > laserBoxCorners[i].x)	minX = laserBoxCorners[i].x;
		if (maxX < laserBoxCorners[i].x)	maxX = laserBoxCorners[i].x;
		if (minY > laserBoxCorners[i].y)	minY = laserBoxCorners[i].y;
		if (maxY < laserBoxCorners[i].y)	maxY = laserBoxCorners[i].y;
	}
	m_laserHitbox = AABB2(Vec2(minX, minY), Vec2(maxX, maxY));
}

//-------------------------------------------------------------------------
void Embermoth::Render() const
{
	Vertex tempWorldVerts[NUM_EMBERMOTH_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_EMBERMOTH_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	TransformVertexArrayXY3D(NUM_EMBERMOTH_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_EMBERMOTH_VERTS, tempWorldVerts);

	if (m_mothState == AIMING || m_mothState == FIRING)
	{
		g_engine->m_renderer->DrawVertexArray(NUM_LASER_VERTS, m_laserVerts);
	}
}

//-------------------------------------------------------------------------
void Embermoth::InitializeLocalVerts()
{
	// Core
	m_localVerts[0].m_position = Vec3(0.f, 0.375f, 0.f);   // Top
	m_localVerts[1].m_position = Vec3(0.375f, 0.f, 0.f);   // Right
	m_localVerts[2].m_position = Vec3(0.f, -0.375f, 0.f);   // Bottom

	m_localVerts[3].m_position = Vec3(0.f, -0.375f, 0.f);   // Bottom
	m_localVerts[4].m_position = Vec3(-0.375f, 0.f, 0.f);   // Left
	m_localVerts[5].m_position = Vec3(0.f, 0.375f, 0.f);   // Top

	// Left inner wing
	m_localVerts[6].m_position = Vec3(0.375f, 0.375f, 0.f);
	m_localVerts[7].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[8].m_position = Vec3(1.25f, 1.25f, 0.f);

	// Right inner wing
	m_localVerts[9].m_position = Vec3(0.375f, -0.375f, 0.f);
	m_localVerts[10].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[11].m_position = Vec3(1.25f, -1.25f, 0.f);

	// Left outer wing
	m_localVerts[12].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[13].m_position = Vec3(1.25f, 1.25f, 0.f);
	m_localVerts[14].m_position = Vec3(2.5f, 0.625f, 0.f);

	// Right outer wing
	m_localVerts[15].m_position = Vec3(0.75f, 0.0f, 0.f);
	m_localVerts[16].m_position = Vec3(1.25f, -1.25f, 0.f);
	m_localVerts[17].m_position = Vec3(2.5f, -0.625f, 0.f);

	// Tail
	m_localVerts[18].m_position = Vec3(-0.375f, 0.f, 0.f);
	m_localVerts[19].m_position = Vec3(-1.875f, 1.0f, 0.f);
	m_localVerts[20].m_position = Vec3(-1.875f, -1.0f, 0.f);

	m_localVerts[21].m_position = Vec3(-1.875f, -1.0f, 0.f);
	m_localVerts[22].m_position = Vec3(-0.375f, 0.f, 0.f);
	m_localVerts[23].m_position = Vec3(-1.875f, 1.0f, 0.f);

	// Antennae
	m_localVerts[24].m_position = Vec3(0.25f, 0.375f, 0.f);
	m_localVerts[25].m_position = Vec3(0.75f, 1.875f, 0.f);
	m_localVerts[26].m_position = Vec3(0.5f, 0.375f, 0.f);

	m_localVerts[27].m_position = Vec3(0.25f, -0.375f, 0.f);
	m_localVerts[28].m_position = Vec3(0.75f, -1.875f, 0.f);
	m_localVerts[29].m_position = Vec3(0.5f, -0.375f, 0.f);


	for (int vertIndex = 0; vertIndex < NUM_EMBERMOTH_VERTS; vertIndex++)
	{
		m_localVerts[vertIndex].m_color = this->m_color;
	}

	for (int laserVertIndex = 0; laserVertIndex < NUM_LASER_VERTS; laserVertIndex++)
	{
		m_laserVerts[laserVertIndex].m_position = Vec3(0.f, 0.f, 0.f);

	}
}

//-------------------------------------------------------------------------
void Embermoth::Die()
{
	m_isDead = true;
	m_isGarbage = true;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, EMBERMOTH_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
	g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}