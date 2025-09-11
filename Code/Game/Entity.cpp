#include "Game/Entity.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "GameCommon.hpp"


Entity::Entity(Game* owner, Vec2 const& startPos)
	: m_game(owner)
	, m_position(startPos)
{
}

Entity::~Entity()
{

}


bool Entity::IsOffscreen() const
{
	if (m_position.x > WORLD_SIZE_X + m_cosmeticRadius)
		return true;
	if (m_position.y > WORLD_SIZE_Y + m_cosmeticRadius)
		return true;
	if (m_position.x < -m_cosmeticRadius)
		return true;
	if (m_position.y < -m_cosmeticRadius)
		return true;
	return false;
}

Vec2 Entity::GetForwardNormal() const
{
	return Vec2(CosDegrees(m_orientationDegrees), SinDegrees(m_orientationDegrees));

}

void Entity::DebugRender() const
{
	DebugDrawRing(m_position, m_physicsRadius, 0.2f, Rgba8(0, 0, 255, 255));
	DebugDrawRing(m_position, m_cosmeticRadius, 0.2f, Rgba8(255, 0, 255, 255));
	
	
	DebugDrawLine(m_position, Vec2(m_position.x, m_position.y + m_cosmeticRadius), 0.2f, Rgba8(0, 255, 0, 255));
	DebugDrawLine(m_position, Vec2(m_position.x + m_cosmeticRadius, m_position.y), 0.2f, Rgba8(255, 0, 0, 255));
}

bool Entity::isAlive() const
{
	return m_isDead;
}
