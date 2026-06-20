#include "Game/Game.hpp"

#include "Game/App.hpp"
#include "Game/Asteroid.hpp"
#include "Game/Beetle.hpp"
#include "Game/Bullet.hpp"
#include "Game/Embermoth.hpp"
#include "Game/Debris.hpp"
#include "Game/PlayerShip.hpp"
#include "Game/PulsingIcon.hpp"
#include "Game/ShipIcon.hpp"
#include "Game/StarshipStates.hpp"
#include "Game/Wasp.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-------------------------------------------------------------------------
Game::Game()
	: m_gameClock(Clock::GetSystemClock())
{
	InitializeSounds();
	InitializeCameras();
	GenerateStarFields();
	m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop);
}

//-------------------------------------------------------------------------
Game::~Game()
{
	ShutdownAudio();
	ShutdownCameras();
	DeleteEntities();
}

//-------------------------------------------------------------------------
void Game::InitializeCameras()
{
	m_playerViewCamera = new Camera();
	m_playerViewCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(PLAYER_VIEW_SIZE_X, PLAYER_VIEW_SIZE_Y));

	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//-------------------------------------------------------------------------
void Game::InitializeSounds()
{
	m_menuMusicLoop				= g_engine->m_audio->CreateOrGetSound("Data/Audio/menuLoop.mp3");
	m_gameMusicLoop				= g_engine->m_audio->CreateOrGetSound("Data/Audio/gameLoop.mp3");
	m_playerFireSound			= g_engine->m_audio->CreateOrGetSound("Data/Audio/playershipFire.mp3");
	m_playerDeathSound			= g_engine->m_audio->CreateOrGetSound("Data/Audio/playershipDeath.wav");
	m_enemyDeathSound			= g_engine->m_audio->CreateOrGetSound("Data/Audio/entityDeath.wav");
	m_playerRespawnSound		= g_engine->m_audio->CreateOrGetSound("Data/Audio/playershipRespawn.mp3");
	m_newWaveSound				= g_engine->m_audio->CreateOrGetSound("Data/Audio/nextWave.wav");
	m_victorySound				= g_engine->m_audio->CreateOrGetSound("Data/Audio/victorySound.wav");
	m_defeatSound				= g_engine->m_audio->CreateOrGetSound("Data/Audio/defeatSound.wav");
	m_bulletEnemyDamageSound	= g_engine->m_audio->CreateOrGetSound("Data/Audio/entityHit.wav");
	m_embermothsAimSound		= g_engine->m_audio->CreateOrGetSound("Data/Audio/embermothAimSound.mp3");
	m_embermothsFireSound		= g_engine->m_audio->CreateOrGetSound("Data/Audio/embermothFireSound.mp3");
}

//-------------------------------------------------------------------------
void Game::ShutdownAudio()
{
	if (m_musicChannel != MISSING_SOUND_ID)
	{
		g_engine->m_audio->StopSound(m_musicChannel);
	}
}

//-------------------------------------------------------------------------
void Game::ShutdownCameras()
{
	delete m_screenCamera;
	m_screenCamera = nullptr;

	delete m_playerViewCamera;
	m_playerViewCamera = nullptr;
}

//-------------------------------------------------------------------------
void Game::GenerateStarFields()
{
	for (int attractStarNumber = 0; attractStarNumber < MAX_ATTRACTION_STARS; attractStarNumber++)
	{
		float starPosX				= g_rng->RollRandomFloatInRange(0.f, SCREEN_SIZE_X);
		float starPosY				= g_rng->RollRandomFloatInRange(0.f, SCREEN_SIZE_Y);

		Vertex& vertexOne			= m_attractStarVerts[3 * attractStarNumber + 0];
		Vertex& vertexTwo			= m_attractStarVerts[3 * attractStarNumber + 1];
		Vertex& vertexThree			= m_attractStarVerts[3 * attractStarNumber + 2];

		vertexOne.m_position		= Vec3(starPosX + 0.f, starPosY + 0.f, 0.f);
		vertexTwo.m_position		= Vec3(starPosX + 3.f, starPosY + 0.f, 0.f);
		vertexThree.m_position		= Vec3(starPosX + 1.5f, starPosY + 1.5f, 0.f);
	}

	for (int inGameStarNumber = 0; inGameStarNumber < MAX_INGAME_BACKGROUND_STARS; inGameStarNumber++)
	{
		float starsOffsetXL1		= 200.f;
		float starsOffsetYL1		= 100.f;
		float starsOffsetXL2		= 100.f;
		float starsOffsetYL2		= 100.f;

		// L1 & L2 = Layer one and two for star vertexes (far and near)
		float starPosXL1			= g_rng->RollRandomFloatInRange(0.f - starsOffsetXL1, WORLD_SIZE_X + starsOffsetXL1);
		float starPosYL1			= g_rng->RollRandomFloatInRange(0.f - starsOffsetYL1, WORLD_SIZE_Y + starsOffsetYL1);

		float starPosXL2			= g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_X + starsOffsetXL2);
		float starPosYL2			= g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_Y + starsOffsetYL2);

		Vertex& vertexOneL1			= m_inGameStarVertsLayerOne[3 * inGameStarNumber + 0];
		Vertex& vertexTwoL1			= m_inGameStarVertsLayerOne[3 * inGameStarNumber + 1];
		Vertex& vertexThreeL1		= m_inGameStarVertsLayerOne[3 * inGameStarNumber + 2];

		Vertex& vertexOneL2			= m_inGameStarVertsLayerTwo[3 * inGameStarNumber + 0];
		Vertex& vertexTwoL2			= m_inGameStarVertsLayerTwo[3 * inGameStarNumber + 1];
		Vertex& vertexThreeL2		= m_inGameStarVertsLayerTwo[3 * inGameStarNumber + 2];

		vertexOneL1.m_position		= Vec3(starPosXL1 + 0.f, starPosYL1 + 0.f, 0.f);
		vertexTwoL1.m_position		= Vec3(starPosXL1 + 0.2f, starPosYL1 + 0.f, 0.f);
		vertexThreeL1.m_position	= Vec3(starPosXL1 + 0.1f, starPosYL1 + 0.1f, 0.f);

		vertexOneL2.m_position		= Vec3(starPosXL2 + 0.f, starPosYL2 + 0.f, 0.f);
		vertexTwoL2.m_position		= Vec3(starPosXL2 + 0.2f, starPosYL2 + 0.f, 0.f);
		vertexThreeL2.m_position	= Vec3(starPosXL2 + 0.1f, starPosYL2 + 0.1f, 0.f);

		vertexOneL2.m_color			= Rgba8::GRAY;
		vertexTwoL2.m_color			= Rgba8::GRAY;
		vertexThreeL2.m_color		= Rgba8::GRAY;
	}
}

//-------------------------------------------------------------------------
void Game::StartGame()
{
	m_waveNumber = 0;	
	DeleteEntities();
	
	g_engine->m_audio->StopSound(m_musicChannel);
	m_musicChannel = g_engine->m_audio->StartSound(m_gameMusicLoop, true, 0.5f, 0.f, 1.0f, false);

	Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
	m_playerShip = new PlayerShip(this, worldCenter);
	m_livesIcons = m_playerShip->m_lives - 1;
	m_tempPauseInput = true;
	m_disableRespawn = false;
}

//-------------------------------------------------------------------------
Bullet* Game::SpawnBullet(Vec2 const& pos, float forwardDegrees)
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet* bullet = m_bullets[bulletIndex];
		if (!bullet)
		{
			//Spawn bullet at nose of ship
			bullet = new Bullet(this, pos);
			bullet->m_orientationDegrees = forwardDegrees;
			Vec2 forwardNormal = bullet->GetForwardNormal();
			bullet->m_velocity = forwardNormal * BULLET_SPEED;
			m_bullets[bulletIndex] = bullet;
			return bullet;
		}
	}

	ERROR_RECOVERABLE("Cannot spawn a new bullet; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
Beetle* Game::SpawnNewBeetle()
{
	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		Beetle* beetle = m_beetles[beetleIndex];
		if (!beetle)
		{
			Vec2 pos = EntityRandomSpawnOffScreen(BEETLE_COSMETIC_RADIUS);
			beetle = new Beetle(this, pos);
			Vec2 toPlayer = m_playerShip->m_position - beetle->m_position;
			float m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);

			beetle->m_velocity.x = BEETLE_SPEED * CosDegrees(m_orientationDegrees);
			beetle->m_velocity.y = BEETLE_SPEED * SinDegrees(m_orientationDegrees);

			return beetle;
		}
	}

	ERROR_RECOVERABLE("Cannot spawn a new beetle; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
Embermoth* Game::SpawnNewEmbermoth()
{
	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		Embermoth* embermoth = m_embermoths[embermothIndex];
		if (!embermoth)
		{
			Vec2 pos = EntityRandomSpawnOffScreen(EMBERMOTH_COSMETIC_RADIUS);
			embermoth = new Embermoth(this, pos);
			Vec2 toPlayer = m_playerShip->m_position - embermoth->m_position;
			float m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);

			embermoth->m_velocity.x = EMBERMOTH_SPEED * CosDegrees(m_orientationDegrees);
			embermoth->m_velocity.y = EMBERMOTH_SPEED * SinDegrees(m_orientationDegrees);

			return embermoth;
		}
	}

	ERROR_RECOVERABLE("Cannot spawn a new embermoth; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
Wasp* Game::SpawnNewWasp()
{
	for (int waspIndex = 0; waspIndex < MAX_BEETLES; waspIndex++)
	{
		Wasp* wasp = m_wasps[waspIndex];
		if (!wasp)
		{
			Vec2 pos = EntityRandomSpawnOffScreen(BEETLE_COSMETIC_RADIUS);
			wasp = new Wasp(this, pos);
			Vec2 toPlayer = m_playerShip->m_position - wasp->m_position;
			float m_orientationDegrees = Atan2Degrees(toPlayer.y, toPlayer.x);
			wasp->m_velocity.x = CosDegrees(m_orientationDegrees);
			wasp->m_velocity.y = SinDegrees(m_orientationDegrees);

			return wasp;
		}
	}

	ERROR_RECOVERABLE("Cannot spawn a new wasp; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
Debris* Game::SpawnNewDebris(int debrisIndex, Vec2 const& pos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds)
{
	Debris*& debris = m_debris[debrisIndex];
	if (debris == nullptr)
	{
		debris = new Debris(this, pos, velocity, radius, color, lifetimeSeconds);
		return debris;
	}

	ERROR_RECOVERABLE("Cannot spawn a new debris; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
void Game::SpawnNewDebrisCluter(int count, Vec2 const& pos, Vec2 const& clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds)
{	
	int debrisCount = 0;
	for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
	{
		Debris* debris = m_debris[debrisIndex];
		if (debris == nullptr)
		{
			float heading = g_rng->RollRandomFloatInRange(0.f, 360.f);
			float speed = g_rng->RollRandomFloatInRange(10.f, 30.f);
			Vec2 localVelocity = Vec2::MakeFromPolarDegrees(heading, speed);
			Vec2 worldVelocity = clusterVelocity + localVelocity;

			m_debris[debrisIndex] = SpawnNewDebris(debrisIndex, pos, worldVelocity, radius, color, lifetimeSeconds);
			debrisCount++;
		}
		if (debrisCount == count)
		{
			break;
		}
		if (debrisIndex == MAX_DEBRIS - 1 && debris != nullptr)
		{
			ERROR_RECOVERABLE("Cannot spawn a new debris; all slots are full!");
			return;
		}
	}
}

//-------------------------------------------------------------------------
Asteroid* Game::SpawnRandomAsteroid()
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid* asteroid = m_asteroids[asteroidIndex];
		if (!asteroid)
		{
			Vec2 pos = EntityRandomSpawnOffScreen(ASTEROID_COSMETIC_RADIUS);
			asteroid = new Asteroid(this, pos);
			float angle = g_rng->RollRandomFloatInRange(0.f, 360.f);
			asteroid->m_velocity.x = ASTEROID_SPEED * CosDegrees(angle);
			asteroid->m_velocity.y = ASTEROID_SPEED * SinDegrees(angle);
			asteroid->m_orientationDegrees = g_rng->RollRandomFloatInRange(-200.f, 200.f);
			return asteroid;
		}
	} 

	ERROR_RECOVERABLE("Cannot spawn a new asteroid; all slots are full!");
	return nullptr;
}

//-------------------------------------------------------------------------
Vec2 Game::EntityRandomSpawnOffScreen(float radius)
{
	int direction = g_rng->RollRandomIntInRange(0, 3);
	float x, y;

	switch (direction)
	{
	case 0: // Left
		x = 0.f - radius;
		y = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_Y);
		return Vec2(x, y);

	case 1: // Right
		x = WORLD_SIZE_X + radius;
		y = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_Y);
		return Vec2(x, y);

	case 2: // Top
		x = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_X);
		y = WORLD_SIZE_Y + radius;
		return Vec2(x, y);

	case 3: // Bottom
		x = g_rng->RollRandomFloatInRange(0.f, WORLD_SIZE_X);
		y = 0.f - radius;
		return Vec2(x, y);
	}
	return Vec2(0.f, 0.f);
}

//-------------------------------------------------------------------------
void Game::CheckForCollisions()
{
	if (!m_playerShip->m_isInvincible)
	{
		CheckShipVsBeetlesCollision();
		CheckShipVsWaspsCollision();
		CheckShipVsAsteroidsCollision();
		CheckShipVsEmbermothsCollision();
		CheckShipVsLasersCollision();
	}

	CheckBulletsVsEmbermothsCollision();
	CheckBulletsVsAsteroidsCollision();
	CheckBulletsVsBeetlesCollision();
	CheckBulletsVsWaspsCollision();

	CheckBeetlesVsBeetlesCollision();
	CheckWaspsVsWaspsCollision();
	CheckEmbermothsVsEmberMothsCollision();
	CheckAsteroidsVsAsteroidsCollision();
}

//-------------------------------------------------------------------------
void Game::CheckForEntityCollision(Entity* entityA, Entity* entityB)
{
	if (!IsAlive(entityA) || !IsAlive(entityB))
	{
		return;
	}
	if (!DoDiscsOverlap(entityA->m_position, entityA->m_physicsRadius, entityB->m_position, entityB->m_physicsRadius))
	{
		return;
	}
	entityA->TakeDamage(entityB->m_damage);
	entityB->TakeDamage(entityA->m_damage);
	g_engine->m_audio->StartSound(m_bulletEnemyDamageSound, false, 0.25f, 0.0f, 1.0f, false);

}

//-------------------------------------------------------------------------
void Game::CheckBulletsVsBeetlesCollision()
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
		{
			CheckForEntityCollision(m_bullets[bulletIndex], m_beetles[beetleIndex]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckBulletsVsEmbermothsCollision()
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
		{
			CheckForEntityCollision(m_bullets[bulletIndex], m_embermoths[embermothIndex]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckBulletsVsWaspsCollision()
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
		{
			CheckForEntityCollision(m_bullets[bulletIndex], m_wasps[waspIndex]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckWaspsVsWaspsCollision()
{
	for (int waspIndexOne = 0; waspIndexOne < MAX_WASPS; waspIndexOne++)
	{
		for (int waspIndexTwo = waspIndexOne; waspIndexTwo < MAX_WASPS; waspIndexTwo++)
		{
			HandleEntityPushBack(m_wasps[waspIndexOne], m_wasps[waspIndexTwo]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckEmbermothsVsEmberMothsCollision()
{
	for (int embermothIndexOne = 0; embermothIndexOne < MAX_EMBERMOTHS; embermothIndexOne++)
	{
		for (int embermothIndexTwo = embermothIndexOne; embermothIndexTwo < MAX_EMBERMOTHS; embermothIndexTwo++)
		{
			HandleEntityPushBack(m_embermoths[embermothIndexOne], m_embermoths[embermothIndexTwo]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckBeetlesVsBeetlesCollision()
{
	for (int beetleIndexOne = 0; beetleIndexOne < MAX_BEETLES; beetleIndexOne++)
	{
		for (int beetleIndexTwo = beetleIndexOne; beetleIndexTwo < MAX_BEETLES; beetleIndexTwo++)
		{
			HandleEntityPushBack(m_beetles[beetleIndexOne], m_beetles[beetleIndexTwo]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckAsteroidsVsAsteroidsCollision()
{
	for (int asteroidIndexOne = 0; asteroidIndexOne < MAX_ASTEROIDS; asteroidIndexOne++)
	{
		for (int asteroidIndexTwo = 0; asteroidIndexTwo < MAX_ASTEROIDS; asteroidIndexTwo++)
		{
			HandleEntityReflection(m_asteroids[asteroidIndexOne], m_asteroids[asteroidIndexTwo]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::HandleEntityReflection(Entity* entityA, Entity* entityB)
{
	if (!IsAlive(entityA) || !IsAlive(entityB))
	{
		return;
	}
	if (!DoDiscsOverlap(entityA->m_position, entityA->m_physicsRadius, entityB->m_position, entityB->m_physicsRadius))
	{
		return;
	}
	PushDiscsOutOfEachOther2D(entityA->m_position, entityA->m_cosmeticRadius, entityB->m_position, entityB->m_cosmeticRadius);
	entityA->m_velocity.Reflect(entityB->m_velocity.GetNormalized());
	entityB->m_velocity.Reflect(entityA->m_velocity.GetNormalized());

}

//-------------------------------------------------------------------------
void Game::HandleEntityPushBack(Entity* entityA, Entity* entityB)
{
	if (!IsAlive(entityA) || !IsAlive(entityB))
	{
		return;
	}
	if (!DoDiscsOverlap(entityA->m_position, entityA->m_physicsRadius, entityB->m_position, entityB->m_physicsRadius))
	{
		return;
	}
	PushDiscsOutOfEachOther2D(entityA->m_position, entityA->m_cosmeticRadius, entityB->m_position, entityB->m_cosmeticRadius);
}

//-------------------------------------------------------------------------
void Game::CheckBulletsVsAsteroidsCollision()
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			CheckForEntityCollision(m_bullets[bulletIndex], m_asteroids[asteroidIndex]);
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckShipVsAsteroidsCollision()
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		CheckForEntityCollision(m_playerShip, m_asteroids[asteroidIndex]);
	}
}

//-------------------------------------------------------------------------
void Game::CheckShipVsBeetlesCollision()
{
	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		CheckForEntityCollision(m_playerShip, m_beetles[beetleIndex]);
	}
}

//-------------------------------------------------------------------------
void Game::CheckShipVsEmbermothsCollision()
{
	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		CheckForEntityCollision(m_playerShip, m_embermoths[embermothIndex]);
	}
}

//-------------------------------------------------------------------------
void Game::CheckShipVsLasersCollision()
{
	if (!m_playerShip)
	{
		return;
	}

	if (m_playerShip && m_playerShip->m_isDead)
	{
		return;
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		Embermoth* moth = m_embermoths[embermothIndex];
		if (moth == nullptr)
		{
			continue;
		}
		if (!moth->m_isLaserFired)
		{
			continue;
		}

		const float stepDistance = 1.f;
		const float thickness = moth->m_laserThickness;

		if (DoesLaserHitPlayer(moth->m_laserStartPos, moth->m_laserEndPos, stepDistance, thickness, m_playerShip->m_position, m_playerShip->m_physicsRadius))
		{
			m_playerShip->TakeDamage(moth->m_damage);
		}	
	}
}

//-------------------------------------------------------------------------
bool Game::DoesLaserHitPlayer(Vec2 const& laserStart, Vec2 const& laserEnd, float stepDistance, float laserThickness, Vec2 const& playerPos, float playerRadius)
{
	Vec2 laserDirection = (laserEnd - laserStart).GetNormalized();
	float totalDistance = (laserEnd - laserStart).GetLength();
	float laserRadius = laserThickness * 0.5f;

	for (float distanceTraveled = 0.f; distanceTraveled <= totalDistance; distanceTraveled += stepDistance)
	{
		Vec2 laserSegment = laserStart + laserDirection * distanceTraveled;

		if (DoDiscsOverlap(laserSegment, laserRadius, playerPos, playerRadius))
		{
			return true;
		}
	}
	return false;
}

//-------------------------------------------------------------------------
void Game::CheckShipVsWaspsCollision()
{
	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		CheckForEntityCollision(m_playerShip, m_wasps[waspIndex]);
	}
}

//-------------------------------------------------------------------------
void Game::DeleteEntities()
{
	if (m_playerShip)
	{
		delete m_playerShip;
		m_playerShip = nullptr;
	}

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		if (m_asteroids[asteroidIndex])
		{
			delete m_asteroids[asteroidIndex];
			m_asteroids[asteroidIndex] = nullptr;
		}
	}

	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		if (m_bullets[bulletIndex])
		{
			delete m_bullets[bulletIndex];
			m_bullets[bulletIndex] = nullptr;
		}
	}

	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		if (m_beetles[beetleIndex])
		{
			delete m_beetles[beetleIndex];
			m_beetles[beetleIndex] = nullptr;
		}
	}

	for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
	{
		if (m_debris[debrisIndex])
		{
			delete m_debris[debrisIndex];
			m_debris[debrisIndex] = nullptr;
		}
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++) {
		if (m_embermoths[embermothIndex]) {
			delete m_embermoths[embermothIndex];
			m_embermoths[embermothIndex] = nullptr;
		}
	}

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		if (m_wasps[waspIndex])
		{
			delete m_wasps[waspIndex];
			m_wasps[waspIndex] = nullptr;
		}
	}
}

//-------------------------------------------------------------------------
void Game::Update()
{
	// float deltaSeconds = (float)m_gameClock.GetDeltaSeconds();
	m_isLastFrameWave = false;
	if (m_starshipState == ATTRACTION_STATE)
	{
		UpdateAttractMode();
	}

	// Check if we are still in attract mode (i.e have not switched to playing)
	if (m_starshipState == ATTRACTION_STATE)
	{
		return;
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_audio->StopSound(m_musicChannel);
		m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop, true, 0.5f, 0.f, 1.0f, false);

		m_starshipState = ATTRACTION_STATE;
		m_isLastFrameWave = true;
		m_isFirstFrameAttractionScreen = true;
	}
	
	UpdateWaves();
	UpdateEntities();
	UpdateCameras();

	CheckForCollisions();
 
	m_tempPauseInput = false;
}

//-------------------------------------------------------------------------
void Game::UpdateCameras()
{
	float deltaSeconds = (float)m_gameClock.GetDeltaSeconds();

	Vec2 viewMins(m_playerShip->m_position.x - PLAYER_VIEW_SIZE_X * 0.5f, m_playerShip->m_position.y - PLAYER_VIEW_SIZE_Y * 0.5f);
	Vec2 viewMaxs(m_playerShip->m_position.x + PLAYER_VIEW_SIZE_X * 0.5f, m_playerShip->m_position.y + PLAYER_VIEW_SIZE_Y * 0.5f);

	// Clamp view to bounds of world camera
	if (viewMins.x < 0.f)
	{
		viewMins.x = 0.f;
		viewMaxs.x = PLAYER_VIEW_SIZE_X;
	}
	if (viewMins.y < 0.f)
	{
		viewMins.y = 0.f;
		viewMaxs.y = PLAYER_VIEW_SIZE_Y;
	}
	if (viewMaxs.x > WORLD_SIZE_X)
	{
		viewMins.x = PLAYER_VIEW_SIZE_X;
		viewMaxs.x = WORLD_SIZE_X;
	}
	if (viewMaxs.y > WORLD_SIZE_Y)
	{
		viewMins.y = PLAYER_VIEW_SIZE_Y;
		viewMaxs.y = WORLD_SIZE_Y;
	}

	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
	m_playerViewCamera->SetOrthoView(viewMins, viewMaxs);
	
	if (m_isPlayerDeathScreenShaking)
	{
		ScreenShake(m_shakeTimer, PLAYER_DEATH_SCREEN_SHAKE_DURATION, PLAYER_DEATH_SCREEN_SHAKE_AMOUNT);
		m_shakeTimer += deltaSeconds;

		if (m_shakeTimer >= PLAYER_DEATH_SCREEN_SHAKE_DURATION)
		{
			m_isPlayerDeathScreenShaking = false;
			m_shakeTimer = 0.f;
		}
	}
	if (m_isEnemyDeathScreenShaking)
	{
		ScreenShake(m_shakeTimer, ENEMY_DEATH_SCREEN_SHAKE_DURATION, ENEMY_DEATH_SCREEN_SHAKE_AMOUNT);
		m_shakeTimer += deltaSeconds;

		if (m_shakeTimer >= ENEMY_DEATH_SCREEN_SHAKE_DURATION)
		{
			m_isEnemyDeathScreenShaking = false;
			m_shakeTimer = 0.f;
		}
	}
	if (m_isEmbermothLaserFiringScreenShaking)
	{
		ScreenShake(m_shakeTimer, EMBERMOTH_LASER_FIRED_SHAKE_DURATION, EMBERMOTH_LASER_FIRED_SCREEN_SHAKE_AMOUNT);
		m_shakeTimer += deltaSeconds;

		if (m_shakeTimer >= EMBERMOTH_LASER_FIRED_SHAKE_DURATION)
		{
			m_isEmbermothLaserFiringScreenShaking = false;
			m_shakeTimer = 0.f;
		}
	}
}

//-------------------------------------------------------------------------
void Game::ScreenShake(float timer, float const& screenShakeDuration, float const& screenShakeScale)
{
	float updatedScreenShake = screenShakeScale - RangeMapClamped(timer, 0.f, screenShakeDuration, 0.f, screenShakeScale);
	float shakeX = g_rng->RollRandomFloatInRange(-updatedScreenShake, updatedScreenShake);
	float shakeY = g_rng->RollRandomFloatInRange(-updatedScreenShake, updatedScreenShake);
	
	m_playerViewCamera->Translate2D(Vec2(shakeX, shakeY));
}

//-------------------------------------------------------------------------
void Game::UpdateEntities()
{
	m_playerShip->Update();

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		if (m_asteroids[asteroidIndex] != nullptr)
		{
			m_asteroids[asteroidIndex]->Update();
			if (m_asteroids[asteroidIndex] && m_asteroids[asteroidIndex]->m_isDead)
			{
				delete m_asteroids[asteroidIndex];
				m_asteroids[asteroidIndex] = nullptr;
			}
		}
	}

	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		if (m_bullets[bulletIndex] != nullptr)
		{
			m_bullets[bulletIndex]->Update();
			if (m_bullets[bulletIndex] && m_bullets[bulletIndex]->m_isDead)
			{
				delete m_bullets[bulletIndex];
				m_bullets[bulletIndex] = nullptr;
			}
		}
	}

	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		if (m_beetles[beetleIndex] != nullptr)
		{
			m_beetles[beetleIndex]->Update();
			if (m_beetles[beetleIndex] && m_beetles[beetleIndex]->m_isDead)
			{
				delete m_beetles[beetleIndex];
				m_beetles[beetleIndex] = nullptr;
			}
		}
	}

	for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
	{
		if (m_debris[debrisIndex] != nullptr)
		{
			m_debris[debrisIndex]->Update();
			if (m_debris[debrisIndex]->m_isDead)
			{
				delete m_debris[debrisIndex];
				m_debris[debrisIndex] = nullptr;
			}		
		}		
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		if (m_embermoths[embermothIndex] != nullptr)
		{
			m_embermoths[embermothIndex]->Update();
			if (m_embermoths[embermothIndex] && m_embermoths[embermothIndex]->m_isDead)
			{
				delete m_embermoths[embermothIndex];
				m_embermoths[embermothIndex] = nullptr;
			}
		}
	}

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		if (m_wasps[waspIndex] != nullptr)
		{
			m_wasps[waspIndex]->Update();
			if (m_wasps[waspIndex] && m_wasps[waspIndex]->m_isDead)
			{
				delete m_wasps[waspIndex];
				m_wasps[waspIndex] = nullptr;
			}
		}
	}

	CheckLastLifeLost();
}

//-------------------------------------------------------------------------
float Game::GetDeltaSeconds() const
{
	return (float)m_gameClock.GetDeltaSeconds();
}

//-------------------------------------------------------------------------
bool Game::IsPaused()
{
	return m_gameClock.isPaused();
}

//-------------------------------------------------------------------------
void Game::UpdateInputFromKeyboard()
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F1))
	{
		g_debugDraw = !g_debugDraw;
	}

	if (g_engine->m_input->wasKeyJustPressed('K') && !IsPaused())
	{
		KillAllEnemies();
	}
}

//-------------------------------------------------------------------------
void Game::UpdateInputFromController()
{
	if (m_playerShip)
	{
		m_playerShip->UpdateFromController();
	}
}

//-------------------------------------------------------------------------
void Game::UpdateAttractMode()
{
	float deltaSeconds = GetDeltaSeconds();

	// First frame render for attraction screen
	if (m_isFirstFrameAttractionScreen)
	{
		m_pulsingIcon = new PulsingIcon();
		m_leftShipIcon = new ShipIcon();
		m_rightShipIcon = new ShipIcon();
		m_isFirstFrameAttractionScreen = false;
	}

	XBoxController const& controller = g_engine->m_input->GetController(0);
	if (((g_engine->m_input->wasKeyJustPressed(' ') 
		|| g_engine->m_input->wasKeyJustPressed('N')
		|| controller.WasButtonJustPressed(XBoxButtonID::XBOX_BUTTON_START) 
		|| controller.WasButtonJustPressed(XBoxButtonID::XBOX_BUTTON_A)
		&& m_starshipState == ATTRACTION_STATE)))
	{
		m_tempPauseInput = true;

		if (m_pulsingIcon) 
		{
			delete m_pulsingIcon;
			m_pulsingIcon = nullptr;
		}

		if (m_leftShipIcon)
		{
			delete m_leftShipIcon;
			m_leftShipIcon = nullptr;
		}

		if (m_rightShipIcon)
		{
			delete m_rightShipIcon;
			m_rightShipIcon = nullptr;
		}

		StartGame();
		m_starshipState = INGAME_STATE;
		return;
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_app->m_isQuitting = true;
	}
	
	for (int starVertex = 0; starVertex < NUM_ATTRACT_STAR_VERTS; starVertex++)
	{
		if (m_isStarFadingAnimation && m_attractStarVerts[starVertex].m_color.a <= 255)
		{
			m_attractStarVerts[starVertex].m_color.a -= static_cast<unsigned char>(g_rng->RollRandomIntInRange(1, 10));
			if (m_attractStarVerts[starVertex].m_color.a < 10 && m_isStarFadingAnimation)
			{
				m_isStarFadingAnimation = false;
			}
		}
		else if (!m_isStarFadingAnimation)
		{
			m_attractStarVerts[starVertex].m_color.a += static_cast<unsigned char>(g_rng->RollRandomIntInRange(1, 10));
			if (m_attractStarVerts[starVertex].m_color.a >= 255 && !m_isStarFadingAnimation)
			{
				m_isStarFadingAnimation = true;
			}
		}
	}

	// Render Attraction Screen
	m_pulsingIcon->UpdatePulse();
	if (m_leftShipIcon)
	{
		m_leftShipIcon->m_orientationDegrees += m_leftShipIcon->m_orientationScale * deltaSeconds;
		if (m_leftShipIcon->m_orientationDegrees >= 360.f)
		{
			m_leftShipIcon->m_orientationDegrees -= 360.f;
		}
	}
	if (m_rightShipIcon)
	{
		m_rightShipIcon->m_orientationDegrees += m_rightShipIcon->m_orientationScale * deltaSeconds;
		if (m_rightShipIcon->m_orientationDegrees >= 360.f)
		{
			m_rightShipIcon->m_orientationDegrees -= 360.f;
		}
	}
}

//-------------------------------------------------------------------------
void Game::Render() const
{
	if (m_starshipState == ATTRACTION_STATE)
	{
		RenderAttractMode();
		return;
	}

	if (m_starshipState == ATTRACTION_STATE)
	{
		return;
	}

	g_engine->m_renderer->BeginCamera(*m_playerViewCamera);
	RenderEntities();
	RenderInGameStars();
	RenderHealthBars();

	// Debug rendering (if enabled)
	if (g_debugDraw)
	{
		Rgba8 darkGrayLine = Rgba8(50, 50, 50, 255);
		// Render world border
		DebugDrawLine(Vec2(0.f, 0.f), Vec2(WORLD_SIZE_X, WORLD_SIZE_Y), BORDER_THICKNESS, Rgba8::MAGENTA);
		DebugDrawLine(Vec2(WORLD_SIZE_X, WORLD_SIZE_Y), Vec2(0.f, 0.f), BORDER_THICKNESS, Rgba8::MAGENTA);
		DebugDrawLine(Vec2(0.f, 0.f), Vec2(0.f, WORLD_SIZE_Y), BORDER_THICKNESS, Rgba8::MAGENTA);
		DebugDrawLine(Vec2(0.f, 0.f), Vec2(WORLD_SIZE_X, 0.f), BORDER_THICKNESS, Rgba8::MAGENTA);
		DebugDrawLine(Vec2(0.f, WORLD_SIZE_Y), Vec2(WORLD_SIZE_X, WORLD_SIZE_Y), BORDER_THICKNESS, Rgba8::MAGENTA);
		DebugDrawLine(Vec2(WORLD_SIZE_X, 0.f), Vec2(WORLD_SIZE_X, WORLD_SIZE_Y), BORDER_THICKNESS, Rgba8::MAGENTA);
		
		// Render playership lines to entity, entity's forward and perpendicular line based on orientation, and yellow velocity lines
		for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
		{
			Asteroid const* asteroid = m_asteroids[asteroidIndex];
			if (asteroid)
			{
				DebugDrawLine(m_playerShip->m_position, asteroid->m_position, DEBUG_LINE_THICKNESS, darkGrayLine);
				asteroid->DebugRender();
				DebugDrawLine(asteroid->m_position, asteroid->m_position + asteroid->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
			}
		}

		for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
		{
			Bullet const* bullet = m_bullets[bulletIndex];
			if (bullet)
			{
				DebugDrawLine(m_playerShip->m_position, bullet->m_position, DEBUG_LINE_THICKNESS, darkGrayLine);
				bullet->DebugRender();
				DebugDrawLine(bullet->m_position, bullet->m_position + bullet->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
			}
		}

		for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
		{
			Beetle const* beetle = m_beetles[beetleIndex];
			if (beetle)
			{
				DebugDrawLine(m_playerShip->m_position, beetle->m_position, DEBUG_LINE_THICKNESS, darkGrayLine);
				beetle->DebugRender();
				DebugDrawLine(beetle->m_position, beetle->m_position + beetle->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
			}
		}

		for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
		{
			Embermoth const* embermoth = m_embermoths[embermothIndex];
			if (embermoth)
			{
				DebugDrawLine(m_playerShip->m_position, embermoth->m_position, DEBUG_LINE_THICKNESS, darkGrayLine);
				embermoth->DebugRender();
				DebugDrawLine(m_playerShip->m_position, embermoth->m_velocity, DEBUG_LINE_THICKNESS, darkGrayLine);
			}
		}

		for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
		{
			Wasp const* wasp = m_wasps[waspIndex];
			if (wasp)
			{
				DebugDrawLine(m_playerShip->m_position, wasp->m_position, DEBUG_LINE_THICKNESS, darkGrayLine);
				wasp->DebugRender();
				DebugDrawLine(wasp->m_position, wasp->m_position + wasp->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
			}
		}
		
		for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
		{
			Debris const* debris = m_debris[debrisIndex];
			if (debris)
			{
				debris->DebugRender();
				DebugDrawLine(debris->m_position, debris->m_position + debris->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
			}
		}

		m_playerShip->DebugRender();
		DebugDrawLine(m_playerShip->m_position, m_playerShip->m_position + m_playerShip->m_velocity, DEBUG_LINE_THICKNESS, Rgba8::YELLOW);
	}

	g_engine->m_renderer->EndCamera(*m_playerViewCamera);

	//UI DRAW
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void Game::RenderHealthBars() const
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		if (m_asteroids[asteroidIndex] != nullptr)
		{
			m_asteroids[asteroidIndex]->RenderHealthBars();
		}
	}
	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		if (m_wasps[waspIndex] != nullptr)
		{
			m_wasps[waspIndex]->RenderHealthBars();
		}
	}
	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		if (m_beetles[beetleIndex] != nullptr)
		{
			m_beetles[beetleIndex]->RenderHealthBars();
		}
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		if (m_embermoths[embermothIndex] != nullptr)
		{
			m_embermoths[embermothIndex]->RenderHealthBars();
		}
	}
}

//-------------------------------------------------------------------------
void Game::RenderInGameStars() const
{
	Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
	Vec2 displacementCenterToPlayer(0.f, 0.f);

	if (m_playerShip)
	{
		displacementCenterToPlayer = m_playerShip->m_position - worldCenter;
	}

	// Allocate tempStarVertsL1 on the heap to avoid large stack allocation
	Vertex* tempStarVertsL1 = new Vertex[NUM_INGAME_STAR_VERTS];
	Vertex* tempStarVertsL2 = new Vertex[NUM_INGAME_STAR_VERTS];

	Vec2 nearStarDisplacement = -0.5f * displacementCenterToPlayer;
	for (int starIndex = 0; starIndex < NUM_INGAME_STAR_VERTS; starIndex++)
	{
		Vertex& vert = tempStarVertsL1[starIndex];
		vert = m_inGameStarVertsLayerOne[starIndex];
		vert.m_position.x += nearStarDisplacement.x;
		vert.m_position.y += nearStarDisplacement.y;
		vert.m_color = m_inGameStarVertsLayerOne->m_color;
	}
	g_engine->m_renderer->DrawVertexArray(NUM_INGAME_STAR_VERTS, tempStarVertsL1);

	Vec2 farStarDisplacement = -0.2f * displacementCenterToPlayer;
	for (int starIndex = 0; starIndex < NUM_INGAME_STAR_VERTS; starIndex++)
	{
		Vertex& vert = tempStarVertsL2[starIndex];
		vert = m_inGameStarVertsLayerTwo[starIndex];
		vert.m_position.x += farStarDisplacement.x;
		vert.m_position.y += farStarDisplacement.y;
		vert.m_color = m_inGameStarVertsLayerTwo->m_color;
	}
	g_engine->m_renderer->DrawVertexArray(NUM_INGAME_STAR_VERTS, tempStarVertsL2);
	
	delete[] tempStarVertsL1;
	delete[] tempStarVertsL2;
}

//-------------------------------------------------------------------------
void Game::RenderEntities() const
{
	for (int bulletIndex = 0; bulletIndex < MAX_BULLETS; bulletIndex++)
	{
		Bullet const* bullet = m_bullets[bulletIndex];
		if (bullet)
		{
			bullet->Render();
		}
	}

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid const* asteroid = m_asteroids[asteroidIndex];
		if (asteroid)
		{
			asteroid->Render();
		}
	}

	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		Beetle const* beetle = m_beetles[beetleIndex];
		if (beetle)
		{
			beetle->Render();
		}
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		Embermoth const* embermoth = m_embermoths[embermothIndex];
		if (embermoth)
		{
			embermoth->Render();
		}
	}

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		Wasp const* wasp = m_wasps[waspIndex];
		if (wasp)
		{
			wasp->Render();
		}
	}

	for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
	{
		Debris const* debris = m_debris[debrisIndex];
		if (debris)
		{
			debris->Render();
		}
	}

	m_playerShip->Render();
}

//-------------------------------------------------------------------------
void Game::RenderUI() const
{
	Vertex PlayerLifeOne[NUM_SHIP_VERTS];
	Vertex PlayerLifeTwo[NUM_SHIP_VERTS];
	Vertex PlayerLifeThree[NUM_SHIP_VERTS];

	PlayerShip::InitializeLocalPlayerVerts(PlayerLifeOne);
	PlayerShip::InitializeLocalPlayerVerts(PlayerLifeTwo);
	PlayerShip::InitializeLocalPlayerVerts(PlayerLifeThree);

	// Transform vertex array to top left corner of the screen
	TransformVertexArrayXY3D(NUM_SHIP_VERTS, PlayerLifeOne, 8.f, 90.f, Vec2(24.f, 784.f));
	TransformVertexArrayXY3D(NUM_SHIP_VERTS, PlayerLifeTwo, 8.f, 90.f, Vec2(60.f, 784.f));
	TransformVertexArrayXY3D(NUM_SHIP_VERTS, PlayerLifeThree, 8.f, 90.f, Vec2(96.f, 784.f));

	if (m_livesIcons >= 1)
	{
		g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, PlayerLifeOne);
	}

	if (m_livesIcons >= 2)
	{
		g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, PlayerLifeTwo);
	}

	if (m_livesIcons >= 3)
	{
		g_engine->m_renderer->DrawVertexArray(NUM_SHIP_VERTS, PlayerLifeThree);
	}

	std::vector<Vertex> m_attractionTextVerts;
	AddVertsForTextTriangles2D(m_attractionTextVerts, Stringf("Wave %i of 10", m_waveNumber), Vec2(650.f, 700.f), 32.f, Rgba8(255, 255, 255, 128));
	AddVertsForTextTriangles2D(m_attractionTextVerts, Stringf("Enemies Left: %i", m_inGameEnemiesLeft), Vec2(650.f, 675.f), 16.f, Rgba8(255, 255, 255, 128));
	g_engine->m_renderer->DrawVertexArray((int)m_attractionTextVerts.size(), m_attractionTextVerts.data());
}

//-------------------------------------------------------------------------
void Game::RenderAttractMode() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	// If we are at the last frame of the gameplay, do not render attraction mode just yet;
	// continue to render game scene before transitioning to attraction screen
	if (m_isLastFrameWave)
	{
		return;
	}

	g_engine->m_renderer->DrawVertexArray(NUM_ATTRACT_STAR_VERTS, m_attractStarVerts);
	
	Vertex tempLeftVerts[NUM_SHIP_ICON_VERTS];
	Vertex tempRightVerts[NUM_SHIP_ICON_VERTS];

	for (int vertexIndex = 0; vertexIndex < NUM_SHIP_ICON_VERTS; ++vertexIndex) 
	{
		tempLeftVerts[vertexIndex] = m_leftShipIcon->m_localVerts[vertexIndex];
		tempRightVerts[vertexIndex] = m_rightShipIcon->m_localVerts[vertexIndex];
	}

	std::vector<Vertex> m_attractionTextVerts;
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Starship Gold", Vec2(504.f, 596.f), 64.f, Rgba8(127, 127, 0, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Starship Gold", Vec2(500.f, 600.f), 64.f, Rgba8(255, 255, 0, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press START or SPACEBAR to start the game", Vec2(352.f, 198.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press START or SPACEBAR to start the game", Vec2(350.f, 200.f), 32.f, Rgba8(255, 255, 255, 255));
	g_engine->m_renderer->DrawVertexArray((int)m_attractionTextVerts.size(), m_attractionTextVerts.data());

	TransformVertexArrayXY3D(NUM_SHIP_ICON_VERTS, tempLeftVerts, 64.f, m_leftShipIcon->m_orientationDegrees, Vec2(400.f, 400.f));
	g_engine->m_renderer->DrawVertexArray(NUM_SHIP_ICON_VERTS, tempLeftVerts);
	
	TransformVertexArrayXY3D(NUM_SHIP_ICON_VERTS, tempRightVerts, 64.f, -1.f * (180.f + m_rightShipIcon->m_orientationDegrees), Vec2(1200.f, 400.f));
	g_engine->m_renderer->DrawVertexArray(NUM_SHIP_ICON_VERTS, tempRightVerts);
	
	g_engine->m_renderer->DrawVertexArray(NUM_VERTS, m_pulsingIcon->m_localVerts);		
	
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

void Game::RenderConsole() const
{
	if (g_engine->m_console->IsOpen())
	{
		g_engine->m_console->Render(AABB2(m_screenCamera->GetOrthoBottomLeft(), m_screenCamera->GetOrthoTopRight()));
	}
}

//-------------------------------------------------------------------------
int Game::GetNumLivingEntities() const
{
	int numLivingEntities = 0;

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		Wasp* wasp = m_wasps[waspIndex];
		if (IsAlive(wasp))
		{
			++numLivingEntities;
		}
	}

	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		Beetle* beetle = m_beetles[beetleIndex];
		if (IsAlive(beetle))
		{
			++numLivingEntities;
		}
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		Embermoth* embermoth = m_embermoths[embermothIndex];
		if (IsAlive(embermoth))
		{
			++numLivingEntities;
		}
	}

	return numLivingEntities;
}

//-------------------------------------------------------------------------
void Game::KillAllEnemies()
{
	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		Asteroid* asteroid = m_asteroids[asteroidIndex];
		if (IsAlive(asteroid))
		{
			asteroid->Die();
		}
	}
	
	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		Beetle* beetle = m_beetles[beetleIndex];
		if (IsAlive(beetle))
		{
			beetle->Die();
		}
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		Embermoth* embermoth = m_embermoths[embermothIndex];
		if (IsAlive(embermoth))
		{
			embermoth->Die();
		}
	}

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		Wasp* wasp = m_wasps[waspIndex];
		if (IsAlive(wasp))
		{
			wasp->Die();
		}
	}
}

//-------------------------------------------------------------------------
void Game::CheckLastLifeLost()
{
	if (m_playerShip->m_lives == 0)
	{
		m_disableRespawn = true;
		bool emptyPlayerDebrisArray = true;
		if (m_canPlayDefeatSound)
		{
			g_engine->m_audio->StartSound(m_defeatSound, false, 1.5f);
			m_canPlayDefeatSound = false;
		}

		for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
		{
			Debris* debris = m_debris[debrisIndex];
			if (debris && debris->m_color.r == m_playerShip->m_color.r
			&& debris->m_color.g == m_playerShip->m_color.g
			&& debris->m_color.b == m_playerShip->m_color.b)
			{
				emptyPlayerDebrisArray = false;
			}
		}
		if (emptyPlayerDebrisArray && m_playerShip->m_deltaSecondsSinceLastLifeDeath > 3.0f)
		{
			g_engine->m_audio->StopSound(m_musicChannel);
			m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop, true, 0.5f, 0.f, 1.0f, false);
			m_isLastFrameWave = true;
			m_tempPauseInput = true;
			m_starshipState = ATTRACTION_STATE;
			m_isFirstFrameAttractionScreen = true;
			m_playerShip->m_deltaSecondsSinceLastLifeDeath = 0.f;
		}
	}
}

//-------------------------------------------------------------------------
void Game::StartNextWave()
{
	int currentWaveNumber = m_waveNumber - 1;
	int asteroidCount = NUM_ASTEROIDS_PER_WAVE[currentWaveNumber];
	int beetleCount = NUM_BEETLES_PER_WAVE[currentWaveNumber];
	int embermothCount = NUM_EMBERMOTHS_PER_WAVE[currentWaveNumber];
	int waspCount = NUM_WASPS_PER_WAVE[currentWaveNumber];

	for (int asteroidIndex = 0; asteroidIndex < MAX_ASTEROIDS; asteroidIndex++)
	{
		if (asteroidCount > 0 && m_asteroids[asteroidIndex] == nullptr)
		{
			m_asteroids[asteroidIndex] = SpawnRandomAsteroid();
			asteroidCount--;
			
		}
	}
	if (asteroidCount > 0)
	{
		ERROR_RECOVERABLE("Cannot spawn a new asteroid; all slots are full!");
		asteroidCount = 0;
	}

	for (int beetleIndex = 0; beetleIndex < MAX_BEETLES; beetleIndex++)
	{
		if (beetleCount > 0 && m_beetles[beetleIndex] == nullptr)
		{
			m_beetles[beetleIndex] = SpawnNewBeetle();
			beetleCount--;
		}
	}
	if (beetleCount > 0)
	{
		ERROR_RECOVERABLE("Cannot spawn a new beetle; all slots are full!");
		beetleCount = 0;
	}

	for (int embermothIndex = 0; embermothIndex < MAX_EMBERMOTHS; embermothIndex++)
	{
		if (embermothCount > 0 && m_embermoths[embermothIndex] == nullptr)
		{
			m_embermoths[embermothIndex] = SpawnNewEmbermoth();
			embermothCount--;
		}
	}
	if (embermothCount > 0)
	{
		ERROR_RECOVERABLE("Cannot spawn a new embermoth; all slots are full!");
		embermothCount = 0;
	}

	for (int waspIndex = 0; waspIndex < MAX_WASPS; waspIndex++)
	{
		if (waspCount > 0 && m_wasps[waspIndex] == nullptr)
		{
			m_wasps[waspIndex] = SpawnNewWasp();
			waspCount--;
		}
	}
	if (waspCount > 0)
	{
		ERROR_RECOVERABLE("Cannot spawn a new wasp; all slots are full!");
		waspCount = 0;
	}

	if (currentWaveNumber >= 1)
	{
		g_engine->m_audio->StartSound(m_newWaveSound, false, 2.0f, 1.0f, 1.0f, false);
	}

	m_canPlayVictorySound = true;
}

//-------------------------------------------------------------------------
bool Game::isReadyToStartNextWave()
{
	m_inGameEnemiesLeft = GetNumLivingEntities();
	if (m_inGameEnemiesLeft == 0)
	{
		return true;
	}
	return false;
}

//-------------------------------------------------------------------------
void Game::UpdateWaves()
{
	if (isReadyToStartNextWave())
	{
		if (m_waveNumber < NUM_WAVES)
		{
			m_waveNumber++;
 			StartNextWave();
		}
		else
		{
			// All 10 Waves done
			if (m_canPlayVictorySound)
			{
				m_victorySoundChannel = g_engine->m_audio->StartSound(m_victorySound, false, 1.5f, 0.0f, 1.0f, false);
				m_canPlayVictorySound = false;
			}

			bool emptyDebrisArray = true;
			for (int debrisIndex = 0; debrisIndex < MAX_DEBRIS; debrisIndex++)
			{
				Debris* debris = m_debris[debrisIndex];
				if (debris)
				{
					emptyDebrisArray = false;
				}
			}
			if (emptyDebrisArray)
			{
				g_engine->m_audio->StopSound(m_victorySoundChannel);
				g_engine->m_audio->StopSound(m_musicChannel);
				m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop, true, 0.5f, 0.f, 1.0f, false);
				m_isLastFrameWave = true;
				m_starshipState = ATTRACTION_STATE;
				m_isFirstFrameAttractionScreen = true;
			}
		}
	}
}

//-------------------------------------------------------------------------
bool Game::IsAlive(Entity* entity) const
{
	if (entity && !entity->m_isDead)
	{
		return true;
	}
	return false;
}