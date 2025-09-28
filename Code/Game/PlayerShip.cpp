#include "Game/Playership.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/VertexUtils.cpp"
#include "Game/App.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Game/Debris.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Input/XBoxController.hpp"
#include "Engine/Input/XBoxButtonID.hpp"

//-------------------------------------------------------------------------
PlayerShip::PlayerShip(Game* owner, Vec2 const& startPos)
	: Entity(owner, startPos, m_velocity)
{
	m_position = startPos;
	m_lives = 4;
	
	InitializeLocalPlayerVerts(m_localVerts);

	m_cosmeticRadius = CalculateCosmeticRadius(NUM_SHIP_VERTS, m_localVerts);
	m_physicsRadius = g_rng->RollRandomFloatInRange(m_cosmeticRadius * 0.5f, m_cosmeticRadius * 0.75f);

}

//-------------------------------------------------------------------------
PlayerShip::~PlayerShip()
{

}

//-------------------------------------------------------------------------
void PlayerShip::Update(float deltaSeconds)
{
	Entity::Update(deltaSeconds);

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
		return;

	Vertex tempShipWorldVerts[NUM_SHIP_VERTS];
	for (int vertIndex = 0; vertIndex < NUM_SHIP_VERTS; vertIndex++)
	{
		tempShipWorldVerts[vertIndex] = m_localVerts[vertIndex];
	}

	TransformVertexArrayXY3D(NUM_SHIP_VERTS, tempShipWorldVerts, 1.f, m_orientationDegrees, m_position);
	g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, tempShipWorldVerts);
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
void PlayerShip::UpdateFromKeyboard()
{
	m_isTurningRight = g_engine->m_input->isKeyDown('F');
	m_isTurningLeft = g_engine->m_input->isKeyDown('S');
	m_isThrusting = g_engine->m_input->isKeyDown('E');
	if (g_engine->m_input->wasKeyJustPressed(' ') && !m_isDead && !g_app->m_isPaused)
	{
 		FireBullet();
	}
}

//-------------------------------------------------------------------------
void PlayerShip::UpdateFromController(float deltaSeconds)
{
	XBoxController const& controller = g_engine->m_input->GetController(0);
	
	if (!m_game->m_isAttractMode)
	{
		if (m_isDead && controller.WasButtonJustPressed(XBoxButtonID::XBOX_BUTTON_START) && m_lives > 0)
		{
			Respawn();
		}

		float leftStickMagnitude = controller.GetLeftJoystick().GetMagnitude();
		if (leftStickMagnitude > 0.f)
		{
			m_orientationDegrees = controller.GetLeftJoystick().GetOrientationDegrees();
			Thrust(deltaSeconds, PLAYER_SHIP_ACCELERATION * leftStickMagnitude);
		}

		if (controller.WasButtonJustPressed(XBoxButtonID::XBOX_BUTTON_A))
		{
			Vec2 forwardNormal = GetForwardNormal();
			Vec2 nosePosition = m_position + (forwardNormal * 1.f);
			m_game->SpawnBullet(nosePosition, m_orientationDegrees);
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
	m_velocity += forwardNormal * acceleration * deltaSeconds;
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
}

//-------------------------------------------------------------------------
void PlayerShip::ThrustAndTurn(float deltaSeconds)
{
	float acceleration = PLAYER_SHIP_ACCELERATION;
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
		Thrust(deltaSeconds, acceleration);
	}
}

//-------------------------------------------------------------------------
void PlayerShip::FireBullet()
{
	Vec2 nosePos(1.f, 0.f);
	Vec2 noseWorldPos = nosePos;
	TransformPosition2D(noseWorldPos, 1.f, m_orientationDegrees, m_position);

	g_app->m_game->SpawnBullet(noseWorldPos, m_orientationDegrees);
}

//-------------------------------------------------------------------------
void PlayerShip::Die()
{
	m_isDead = true;
	m_lives--;
	int debrisCount = g_rng->RollRandomIntInRange(5, 30);
	m_game->SpawnNewDebrisCluter(debrisCount, m_position, m_velocity * 0.5f, PLAYER_SHIP_PHYSICS_RADIUS * 0.8f, m_color, 2.f);
	
}