#include "Game/Embermoth.hpp"

#include "Game/App.hpp"
#include "Game/PlayerShip.hpp"
#include "Game/Game.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"

//-------------------------------------------------------------------------
Embermoth::Embermoth(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_maxHealth = 5;

	//` Create Special Case for Embermoth as they spawn at wave 5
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

		if (visibleScreen.IsPointInside(m_position) && m_game->m_playerShip)
		{
			m_laserCooldownSeconds -= deltaSeconds;
		}

		if (m_laserCooldownSeconds < 0.f && m_game->m_playerShip && !m_game->m_playerShip->m_isDead)
		{
			g_engine->m_audio->StartSound(m_game->m_embermothsAimSound, false, 0.25f, 0.0f, 1.0f, false);
			m_mothState = AIMING;
			
			m_laserCooldownSeconds = 2.0f;
			if (m_game->m_playerShip)
			{
				m_lockedAimPosition = m_game->m_playerShip->m_position;
			}
		}
	}
	else if (m_mothState == MOTH_STATE::AIMING)
	{
		// Lock in last player's position and render translucent laser
		m_aimDurationSeconds -= deltaSeconds;
		m_isLaserFired = false;

		float aimingSeconds = m_aimDurationSeconds;

		float redAlphaModifer = 127 - RangeMap(aimingSeconds, 0, EMBERMOTH_LASER_WARMUP_SECONDS, 127, 255);

		UpdateLaserLineVerts(m_position, m_lockedAimPosition, 0.2f);

		for (int embermothIndex = 0; embermothIndex < NUM_LASER_VERTS; embermothIndex++)
		{
			m_laserVerts[embermothIndex].m_color.r = static_cast<unsigned char>(redAlphaModifer);
			m_laserVerts[embermothIndex].m_color.a = static_cast<unsigned char>(redAlphaModifer);
		}

		if (m_aimDurationSeconds < 0.f)
		{
			g_engine->m_audio->StartSound(m_game->m_embermothsFireSound, false, 0.25f, 0.0f, 1.0f, false);
			m_game->m_isEmbermothLaserFiringScreenShaking = true;
			m_mothState = FIRING;
			m_aimDurationSeconds = 1.0f;
		}
	}
	else if (m_mothState == MOTH_STATE::FIRING)
	{

		m_laserFiringSeconds -= deltaSeconds;
		m_isLaserFired = true;

		float blueModifier = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, 0, 255);
		float greenModifier = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, 127, 255);
		m_laserThickness = RangeMap(m_laserFiringSeconds, 0, EMBERMOTH_FIRING_DURATION_SECONDS, EMBERMOTH_LASER_FIRED_MIN_THICKNESS, EMBERMOTH_LASER_FIRED_MAX_THICKNESS);

		UpdateLaserLineVerts(m_position, m_lockedAimPosition, m_laserThickness);

		for (int embermothIndex = 0; embermothIndex < NUM_LASER_VERTS; embermothIndex++)
		{
			m_laserVerts[embermothIndex].m_color.r = 255;
			m_laserVerts[embermothIndex].m_color.g = static_cast<unsigned char>(greenModifier);
			m_laserVerts[embermothIndex].m_color.b = static_cast<unsigned char>(blueModifier);
			m_laserVerts[embermothIndex].m_color.a = 255;
		}

		if (m_laserFiringSeconds < 0.f)
		{
			m_isLaserFired = false;
			m_mothState = MOVING;
			m_laserFiringSeconds = EMBERMOTH_FIRING_DURATION_SECONDS;

			for (int i = 0; i < NUM_LASER_VERTS; i++)
			{
				m_laserVerts[i].m_color.a = 0;
			}
		}
	}
}

//-------------------------------------------------------------------------
void Embermoth::UpdateLaserLineVerts(Vec2 const& embermothPos, Vec2 const& playerShipPos, float thickness)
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

	m_laserStartPos = embermothPos;
	m_laserEndPos = end;
}

//-------------------------------------------------------------------------
void Embermoth::Render() const
{
	if (m_mothState == AIMING || m_mothState == FIRING)
	{
		g_engine->m_renderer->DrawVertexArray(NUM_LASER_VERTS, m_laserVerts);
	}

	Vertex tempWorldVerts[NUM_EMBERMOTH_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_EMBERMOTH_VERTS; vertIndex++)
	{
		tempWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}
	TransformVertexArrayXY3D(NUM_EMBERMOTH_VERTS, tempWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_EMBERMOTH_VERTS, tempWorldVerts);
}

//-------------------------------------------------------------------------
void Embermoth::InitializeLocalVerts()
{
	// Core
	m_localVerts[0].m_position = Vec3(0.f, 0.375f, 0.f);
	m_localVerts[1].m_position = Vec3(0.375f, 0.f, 0.f);
	m_localVerts[2].m_position = Vec3(0.f, -0.375f, 0.f);

	m_localVerts[3].m_position = Vec3(0.f, -0.375f, 0.f);
	m_localVerts[4].m_position = Vec3(-0.375f, 0.f, 0.f);
	m_localVerts[5].m_position = Vec3(0.f, 0.375f, 0.f);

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
		Vec3 const& pos = m_localVerts[vertIndex].m_position;
		Rgba8 color;

		// --- Coordinate Helpers ---
		float absX = fabsf(pos.x);
		float absY = fabsf(pos.y);

		// --- Region Boundaries ---
		float coreLimitX = 0.4f;    // body width limit
		float innerWingMinX = 0.4f;    // start of inner wings
		float innerWingMaxX = 1.25f;   // end of inner wings
		float outerWingMinX = 1.25f;   // start of outer wings
		float outerWingMaxX = 2.5f;    // end of outer wings
		float tailMinX = -1.9f;   // tail tip
		float tailMaxX = -0.4f;   // where tail meets body
		float antennaMinY = 0.4f;    // where antenna starts
		float antennaMaxY = 1.9f;    // antenna tip height

		// --- CORE (central molten body) ---
		if (absX <= coreLimitX)
		{
			float interpolationFactor = RangeMapClamped(absY, 0.f, coreLimitX, 0.f, 1.f);
			Rgba8 innerColor(255, 150, 50, 255);  // bright molten orange
			Rgba8 outerColor(150, 0, 0, 255);     // deep crimson

			color = Rgba8(
				(unsigned char)Interpolate(innerColor.r, outerColor.r, interpolationFactor),
				(unsigned char)Interpolate(innerColor.g, outerColor.g, interpolationFactor),
				(unsigned char)Interpolate(innerColor.b, outerColor.b, interpolationFactor),
				255);
		}


		// --- INNER WINGS ---
		else if (absX > innerWingMinX && absX <= innerWingMaxX)
		{
			float interpolationFactor = RangeMapClamped(absX, innerWingMinX, innerWingMaxX, 0.f, 1.f);
			Rgba8 glowOrange(255, 100, 0, 255);
			Rgba8 emberRed(120, 0, 0, 255);

			color = Rgba8(
				(unsigned char)Interpolate(glowOrange.r, emberRed.r, interpolationFactor),
				(unsigned char)Interpolate(glowOrange.g, emberRed.g, interpolationFactor),
				(unsigned char)Interpolate(glowOrange.b, emberRed.b, interpolationFactor),
				255);
		}

		// --- OUTER WINGS ---
		else if (absX > outerWingMinX && absX <= outerWingMaxX)
		{
			float interpolationFactor = RangeMapClamped(absX, outerWingMinX, outerWingMaxX, 0.f, 1.f);
			Rgba8 emberRed(120, 0, 0, 255);
			Rgba8 smokyBlack(10, 10, 10, 255);

			color = Rgba8(
				(unsigned char)Interpolate(emberRed.r, smokyBlack.r, interpolationFactor),
				(unsigned char)Interpolate(emberRed.g, smokyBlack.g, interpolationFactor),
				(unsigned char)Interpolate(emberRed.b, smokyBlack.b, interpolationFactor),
				255);
		}

		// --- TAIL ---
		else if (pos.x < tailMaxX && pos.x >= tailMinX)
		{
			float interpolationFactor = RangeMapClamped(pos.x, tailMaxX, tailMinX, 0.f, 1.f);
			Rgba8 darkRed(100, 0, 0, 255);
			Rgba8 smokyBlack(10, 10, 10, 255);

			color = Rgba8(
				(unsigned char)Interpolate(darkRed.r, smokyBlack.r, interpolationFactor),
				(unsigned char)Interpolate(darkRed.g, smokyBlack.g, interpolationFactor),
				(unsigned char)Interpolate(darkRed.b, smokyBlack.b, interpolationFactor),
				255);
		}

		// --- ANTENNAE ---
		else if (absY > antennaMinY && absY <= antennaMaxY)
		{
			float interpolationFactor = RangeMapClamped(absY, antennaMinY, antennaMaxY, 0.f, 1.f);
			Rgba8 rootColor(255, 60, 0, 255);   // glowing red-orange base
			Rgba8 tipColor(255, 140, 40, 255);  // bright orange tip

			color = Rgba8(
				(unsigned char)Interpolate(rootColor.r, tipColor.r, interpolationFactor),
				(unsigned char)Interpolate(rootColor.g, tipColor.g, interpolationFactor),
				(unsigned char)Interpolate(rootColor.b, tipColor.b, interpolationFactor),
				255);
		}

		// --- FALLBACK ---
		else
		{
			color = Rgba8(80, 0, 0, 255);
		}

		m_localVerts[vertIndex].m_color = color;
	}
}

//-------------------------------------------------------------------------
void Embermoth::Die()
{
	m_isDead = true;
	m_isGarbage = true;
	m_game->m_isEnemyDeathScreenShaking = true;

	int debrisCount = g_rng->RollRandomIntInRange(MIN_ENTITY_DEBRIS_COUNT, MAX_ENTITY_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, EMBERMOTH_PHYSICS_RADIUS * 0.8f, m_color, DEBRIS_LIFETIME_SECONDS);
	g_engine->m_audio->StartSound(m_game->m_enemyDeathSound);
}