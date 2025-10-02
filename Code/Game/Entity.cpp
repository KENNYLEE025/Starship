#include "Game/Entity.hpp"

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Game/GameCommon.hpp"

//-------------------------------------------------------------------------
Entity::Entity(Game* owner, Vec2 const& startPos, Vec2 const& velocity)
	: m_game(owner)
	, m_position(startPos)
	, m_velocity(velocity)
{
}

//-------------------------------------------------------------------------
Entity::~Entity()
{

}

//-------------------------------------------------------------------------
void Entity::TakeDamage(int damage)
{
	m_health -= damage;
	if (m_health <= 0)
	{
		Die();
	}
}

//-------------------------------------------------------------------------
bool Entity::IsOffscreen() const
{
	if (m_position.x > WORLD_SIZE_X + m_cosmeticRadius)	// If it goes off right side of the screen
		return true;

	if (m_position.y > WORLD_SIZE_Y + m_cosmeticRadius)	// If it goes off top side of the screen
		return true;
	
	if (m_position.x < -m_cosmeticRadius)				// If it goes off left side of the screen
		return true;
	
	if (m_position.y < -m_cosmeticRadius)				// If it goes off bottom side of the screen
		return true;
	
	return false;
}

//-------------------------------------------------------------------------
Vec2 Entity::GetForwardNormal() const
{
	return Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));
}

//-------------------------------------------------------------------------
void Entity::DebugRender() const
{
	// Draw physics radius in cyan, cosmetic radius in magenta
	DebugDrawRing(m_position, m_physicsRadius, 0.2f, Rgba8(0, 255, 255, 255));
	DebugDrawRing(m_position, m_cosmeticRadius, 0.2f, Rgba8(255, 0, 255, 255));
	
	// Draw orientation lines (red = forward, green = right)
	Vec2 horizontal = Vec2::MakeFromPolarDegrees(m_orientationDegrees, m_cosmeticRadius);
	Vec2 red_end = m_position + horizontal;
	
	Vec2 vertical = Vec2::MakeFromPolarDegrees(m_orientationDegrees + 90.f, + m_cosmeticRadius);
	Vec2 green_end = m_position + vertical;

	DebugDrawLine(m_position, red_end, 0.2f, Rgba8(0, 255, 0, 255));
	DebugDrawLine(m_position, green_end, 0.2f, Rgba8(255, 0, 0, 255));
}

//-------------------------------------------------------------------------
bool Entity::IsAlive() const
{
	return m_isDead;
}

//-------------------------------------------------------------------------
void Entity::WrapPositionWithinScreen(Vec2& position, float cosmeticRadius)
{
	if (position.x + cosmeticRadius < 0.f)
	{
		position.x += WORLD_SIZE_X + (cosmeticRadius * 2.0f);
	}
	else if (position.x - cosmeticRadius > WORLD_SIZE_X)
	{
		position.x -= WORLD_SIZE_X + (cosmeticRadius * 2.0f);
	}
	if (position.y + cosmeticRadius < 0.f)
	{
		position.y += WORLD_SIZE_Y + (cosmeticRadius * 2.0f);
	}
	else if (position.y - cosmeticRadius > WORLD_SIZE_Y)
	{
		position.y -= WORLD_SIZE_Y + (cosmeticRadius * 2.0f);
	}
}

//-------------------------------------------------------------------------
void Entity::Update(float deltaSeconds)
{
	m_ageSeconds += deltaSeconds;
	m_position += m_velocity * deltaSeconds;
	m_orientationDegrees += m_angularVelocityDegrees * deltaSeconds;
}

//-------------------------------------------------------------------------
void Entity::CalculateCosmeticPhysicsRadii(int numVerts, Vertex* m_localVerts)
{
	float cosmeticRadius = 0.f;
	float currentVertexRadius;
	for (int debrisIndex = 0; debrisIndex < numVerts; debrisIndex++)
	{
		currentVertexRadius = GetDistance2D(Vec2(0.f, 0.f), Vec2(m_localVerts[debrisIndex].m_position.x, m_localVerts[debrisIndex].m_position.y));
		if (currentVertexRadius > cosmeticRadius)
		{
			cosmeticRadius = currentVertexRadius;
		}
	}
	m_cosmeticRadius = cosmeticRadius;
	m_physicsRadius = cosmeticRadius * 0.7f;
}