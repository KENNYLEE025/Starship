#include "Game/Entity.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "GameCommon.hpp"

//TODO: ASK ABOUT THIS
//#include "Engine/Math/Vec2.hpp"

Entity::Entity(Game* owner, Vec2 const& startPos)
	: m_game(owner)
	, m_position(startPos)
{
}

Entity::~Entity()
{

}

void Entity::DebugRenderer() const
{
	//float lineThickness = 0.2f
	//DrawRing(m_position, m_physicsRadius, Rgba8(0, 0, 255));
	//DrawRing(m_position, m_cosmeticRadius, Rgba8(255, 0, 255));
	//DrawLine(m_position, m_position + m_velocity, lineThickness, Rgba8(255, 255, 0)
}

bool Entity::IsOffscreen() const
{
	if (m_position.x > GameCommon::WORLD_SIZE_X + m_cosmeticRadius)
		return true;
	if (m_position.y > GameCommon::WORLD_SIZE_Y + m_cosmeticRadius)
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

bool Entity::isAlive() const
{
	return m_isDead;
}
