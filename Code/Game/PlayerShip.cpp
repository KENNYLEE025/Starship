#include "Game/Playership.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.cpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Input/XBoxController.hpp"
#include "Engine/Input/XBoxButtonID.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Game/App.hpp"
#include "Game/Debris.hpp"
#include "Engine/Audio/AudioSystem.hpp"

//-------------------------------------------------------------------------
PlayerShip::PlayerShip(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_lives = 4;
	m_damage = 1;
	m_isInvincible = true;
	m_invincibleTimer = 0.0f;

	InitializeLocalPlayerVerts(m_localVerts);
	InitializeLocalFlameVerts(m_flameLocalVerts);

	CalculateCosmeticPhysicsRadii(NUM_SHIP_VERTS, m_localVerts);
}

//-------------------------------------------------------------------------
PlayerShip::~PlayerShip()
{

}

//-------------------------------------------------------------------------
void PlayerShip::CheckInvincibilityTimer(float deltaSeconds)
{
	m_invincibleTimer += deltaSeconds;
	if (m_invincibleTimer >= m_invincibleDuration)
	{
		m_isInvincible = false;
	}
}

//-------------------------------------------------------------------------
void PlayerShip::Update(float deltaSeconds)
{
	Entity::Update(deltaSeconds);
	CheckInvincibilityTimer(deltaSeconds);
	m_fireTimer += deltaSeconds;

	if (m_lives == 0)
	{
		m_deltaSecondsSinceLastLifeDeath += deltaSeconds;
	}

	if (!m_game->m_tempPauseInput)
	{
		UpdateFromKeyboard();
		UpdateFromController(deltaSeconds);
	}

	ThrustAndTurn(deltaSeconds);
	BounceOffWalls();
}

//-------------------------------------------------------------------------
void PlayerShip::Render() const
{
	if (m_isDead)
	{
		return;
	}

	Rgba8 renderColor = m_color;
	if (m_isInvincible && m_invincibleTimer < m_invincibleDuration) {
		renderColor.a = 127;
	}
	else {
		renderColor.a = 255;
	}

	// Player ship render
	Vertex tempPlayerShipWorldVerts[NUM_SHIP_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_SHIP_VERTS; vertIndex++)
	{
		tempPlayerShipWorldVerts[vertIndex] = m_localVerts[vertIndex];
		tempPlayerShipWorldVerts[vertIndex].m_color = renderColor;
	}

	TransformVertexArrayXY3D(NUM_SHIP_VERTS, tempPlayerShipWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, tempPlayerShipWorldVerts);

	// Engine flame render
	if (m_isThrusting)
	{
		Vertex tempFlameVerts[NUM_FLAME_VERTS];

		tempFlameVerts[0] = m_flameLocalVerts[0];
		tempFlameVerts[1] = m_flameLocalVerts[1];
		tempFlameVerts[2] = m_flameLocalVerts[2];
		
		//TODO: RNG Fire trail
		float flameMagnitudeByInput = g_engine->m_input->GetController(0).GetLeftJoystick().GetMagnitude();
		if (flameMagnitudeByInput != 0.f)
		{
			float flameLength = g_rng->RollRandomFloatInRange(0.0f, (flameMagnitudeByInput * -5.f) + m_flameLengthVariance);
			if (flameLength > 0.f)
			{
				flameLength = 0;
			}
			tempFlameVerts[1].m_position.x = flameLength - 2.0f;
		}
		else
		{
			if (g_engine->m_input->isKeyDown('W'))
			{
				float flameLength = g_rng->RollRandomFloatInRange(0.0f, (-1.f * m_flameLength) + m_flameLengthVariance);
				tempFlameVerts[1].m_position.x = flameLength - 2.0f;
			}
		}
		TransformVertexArrayXY3D(NUM_FLAME_VERTS, tempFlameVerts, 1.f, m_orientationDegrees, m_position);
		g_engine->m_renderer->DrawVertexArray(NUM_FLAME_VERTS, tempFlameVerts);
	}
}

//-------------------------------------------------------------------------
void PlayerShip::InitializeLocalPlayerVerts(Vertex* vertexArray)
{
	// Nose of Ship: D
	vertexArray[0].m_position = Vec3(1.f, 0.f, 0.f);
	vertexArray[1].m_position = Vec3(0.f, 1.f, 0.f);
	vertexArray[2].m_position = Vec3(0.f, -1.f, 0.f);

	// Left Wing of Ship: A
	vertexArray[3].m_position = Vec3(2.0f, 1.0f, 0.0f);
	vertexArray[4].m_position = Vec3(0.0f, 2.0f, 0.0f);
	vertexArray[5].m_position = Vec3(-2.0f, 1.0f, 0.0f);

	// Right Wing of Ship: E
	vertexArray[6].m_position = Vec3(2.0f, -1.0f, 0.0f);
	vertexArray[7].m_position = Vec3(-2.0f, -1.0f, 0.0f);
	vertexArray[8].m_position = Vec3(0.0f, -2.0f, 0.0f);

	// Body (quad-tri 1 of 2): C
	vertexArray[9].m_position = Vec3(0.0f, 1.0f, 0.0f);
	vertexArray[10].m_position = Vec3(-2.0f, -1.f, 0.f);
	vertexArray[11].m_position = Vec3(0.0f, -1.f, 0.0f);

	// Body (quad-tri 2 of 2): B
	vertexArray[12].m_position = Vec3(0.0f, 1.0f, 0.0f);
	vertexArray[13].m_position = Vec3(-2.0f, 1.0f, 0.0f);
	vertexArray[14].m_position = Vec3(-2.0f, -1.f, 0.f);

	for (int vertIndex = 0; vertIndex < NUM_SHIP_VERTS; vertIndex++)
	{
		vertexArray[vertIndex].m_color = Rgba8(102, 153, 204, 255);
	}
}

//-------------------------------------------------------------------------
void PlayerShip::InitializeLocalFlameVerts(Vertex* vertexArray)
{
	vertexArray[0].m_position = Vec3(-2.0f, 1.0f, 0.0f);
	vertexArray[1].m_position = Vec3(-5.0f, 0.0f, 0.0f);
	vertexArray[2].m_position = Vec3(-2.0f, -1.0f, 0.0f);
	
	vertexArray[0].m_color = Rgba8(127, 255, 255, 255);
	vertexArray[1].m_color = Rgba8(0, 0, 255, 0);
	vertexArray[2].m_color = Rgba8(127, 255, 255, 255);
}

//-------------------------------------------------------------------------
void PlayerShip::UpdateFromKeyboard()
{
	m_isTurningRight = g_engine->m_input->isKeyDown('D');
	m_isTurningLeft = g_engine->m_input->isKeyDown('A');
	m_isThrusting = g_engine->m_input->isKeyDown('W');

	if (g_engine->m_input->wasKeyJustPressed('N') && m_isDead && !m_game->m_starshipState == ATTRACTION_STATE && !m_game->m_disableRespawn && !g_app->m_isPaused && m_lives > 0)
	{
		Respawn();
		m_game->m_livesIcons--;
	}

	if (g_engine->m_input->isKeyDown(' ') && !m_isDead && !g_app->m_isPaused && m_fireTimer > m_fireCoolDown)
	{
		FireBullet();
		m_fireTimer = 0.0f;
	}
}

//-------------------------------------------------------------------------
void PlayerShip::UpdateFromController(float deltaSeconds)
{
	XBoxController const& controller = g_engine->m_input->GetController(0);
	
	if (!m_game->m_starshipState == ATTRACTION_STATE)
	{
		if (m_isDead && controller.WasButtonJustPressed(XBoxButtonID::XBOX_BUTTON_START)
			&& m_isDead && !m_game->m_starshipState == ATTRACTION_STATE && !m_game->m_disableRespawn && !g_app->m_isPaused && m_lives > 0)
		{
			Respawn();
			m_game->m_livesIcons--;
		}

		float leftStickMagnitude = controller.GetLeftJoystick().GetMagnitude();
		if (leftStickMagnitude > 0.f)
		{
			m_orientationDegrees = controller.GetLeftJoystick().GetOrientationDegrees();
			m_isThrusting = true;
			
			//TODO FIX
			float thrustFraction = RangeMap(leftStickMagnitude, 0.f, 1.f, 0.f, PLAYER_SHIP_ACCELERATION);
			Thrust(deltaSeconds, thrustFraction);
		}
		else if (!g_engine->m_input->isKeyDown('W'))
		{
			m_isThrusting = false;
		}

		if (controller.IsButtonDown(XBoxButtonID::XBOX_BUTTON_A) && !m_isDead && !g_app->m_isPaused && m_fireTimer > m_fireCoolDown)
		{
			FireBullet();
			m_fireTimer = 0.0f;
		}
	}
	else
	{
		return;
	}
}

//-------------------------------------------------------------------------
void PlayerShip::Thrust(float deltaSeconds, float acceleration)
{
	Vec2 forwardNormal = GetForwardNormal();
	float clampedAcceleration = GetClamped(acceleration, 0.f, PLAYER_SHIP_ACCELERATION);
	m_velocity += forwardNormal * clampedAcceleration * deltaSeconds;
}

//-------------------------------------------------------------------------
void PlayerShip::TurnLeft(float deltaSeconds)
{
	m_orientationDegrees += PLAYER_SHIP_TURN_SPEED * deltaSeconds;
}

//-------------------------------------------------------------------------
void PlayerShip::TurnRight(float deltaSeconds)
{
	m_orientationDegrees -= PLAYER_SHIP_TURN_SPEED * deltaSeconds;
}

//-------------------------------------------------------------------------
void PlayerShip::BounceOffWalls()
{
	if (m_position.x > WORLD_SIZE_X - m_physicsRadius)
	{
		m_position.x = WORLD_SIZE_X - m_physicsRadius;
		m_velocity.x = -m_velocity.x;
	}
	if (m_position.x < m_physicsRadius)
	{
		m_position.x = m_physicsRadius;
		m_velocity.x = -m_velocity.x;
	}
	if (m_position.y > WORLD_SIZE_Y - m_physicsRadius)
	{
		m_position.y = WORLD_SIZE_Y - m_physicsRadius;
		m_velocity.y = -m_velocity.y;
	}
	if (m_position.y < m_physicsRadius)
	{
		m_position.y = m_physicsRadius;
		m_velocity.y = -m_velocity.y;
	}
}

//-------------------------------------------------------------------------
void PlayerShip::Respawn()
{
	m_isDead = false;
	m_position = Vec2(WORLD_CENTER_X, WORLD_CENTER_Y);
	m_velocity = Vec2(0.f, 0.f);
	m_orientationDegrees = 0.f;
	m_invincibleTimer = 0.0f;
	m_isInvincible = true;
	g_engine->m_audio->StartSound(m_game->m_playerRespawnSound, false, 1.f, 0.0f, 1.0f, false);
	if (m_lives == 1)
	{
		m_game->m_canPlayDefeatSound = true;
	}
}

//-------------------------------------------------------------------------
void PlayerShip::ThrustAndTurn(float deltaSeconds)
{
	if (m_isTurningLeft)
	{
		TurnLeft(deltaSeconds);
	}
	if (m_isTurningRight)
	{
		TurnRight(deltaSeconds);
	}
	if (m_isThrusting)
	{
		Thrust(deltaSeconds, PLAYER_SHIP_ACCELERATION);
	}
}

//-------------------------------------------------------------------------
void PlayerShip::FireBullet()
{
	Vec2 nosePos(1.f, 0.f);
	Vec2 noseWorldPos = nosePos;
	TransformPosition2D(noseWorldPos, 1.f, m_orientationDegrees, m_position);

	g_app->m_game->SpawnBullet(noseWorldPos, m_orientationDegrees);
	m_game->m_playerShipFireChannel = g_engine->m_audio->StartSound(m_game->m_playerFireSound, false, .1f, 0.0f, 1.0f, false);
}

//-------------------------------------------------------------------------
void PlayerShip::Die()
{
	m_isDead = true;
	m_lives--;
	int debrisCount = g_rng->RollRandomIntInRange(MIN_PLAYERSHIP_DEBRIS_COUNT, MAX_PLAYERSHIP_DEBRIS_COUNT);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, PLAYER_SHIP_PHYSICS_RADIUS * 0.8f, m_color, 2.f);
	g_engine->m_audio->StartSound(m_game->m_playerDeathSound);
	m_game->m_isPlayerDeathScreenShaking = true;
	m_game->m_shakeTimer = 0.f;
}