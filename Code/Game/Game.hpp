#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Game/ShipIcon.hpp"
#include "Game/StarshipStates.hpp"

class App;
class PlayerShip;
class Asteroid;
class Bullet;
class Embermoth;
class Entity;
class Beetle;
class Wasp;
class PulsingIcon;
class Debris;

class Game
{
public:
	Game();
	~Game();

	void			StartGame();

	Bullet* SpawnBullet(Vec2 const& pos, float forwardDegrees);
	Asteroid* SpawnRandomAsteroid();
	Beetle* SpawnNewBeetle();
	Embermoth* SpawnNewEmbermoth();
	Wasp* SpawnNewWasp();

	int				FindEmptyAsteroidSlot();
	int				FindEmptyBulletSlot();

	void			CheckLastLifeLost();

	void			Update(float deltaSeconds);
	void			UpdateCameras(float deltaSeconds);
	void			ScreenShake(float& screenShakeScale);
	void			UpdateWaves();

	void			UpdateInputFromKeyboard();
	void			UpdateInputFromController(float deltaSeconds);

	void			DeleteEntities();
	void			Render() const;
	void			RenderInGameStars() const;
	Vec2			EntityRandomSpawnOffScreen(float radius);

	bool			IsAlive(Entity* entity) const;

	Debris*			SpawnNewDebris(int index, Vec2 const& pos, Vec2 const& velocity, float radius, Rgba8 const& color, float lifetimeSeconds);
	void			SpawnNewDebrisCluter(int count, Vec2 const& pos, Vec2 const& clusterVelocity, float radius, Rgba8 const& color, float lifetimeSeconds);

public:
	Camera* m_playerViewCamera = nullptr;
	Camera* m_screenCamera = nullptr;

	Game* m_game = nullptr;

	Asteroid* m_asteroids[MAX_ASTEROIDS] = {};
	Beetle* m_beetles[MAX_BEETLES] = {};
	Bullet* m_bullets[MAX_BULLETS] = {};
	Debris* m_debris[MAX_DEBRIS] = {};
	Embermoth* m_embermoths[MAX_EMBERMOTHS] = {};
	Wasp* m_wasps[MAX_WASPS] = {};

	PlayerShip* m_playerShip = nullptr;
	PulsingIcon* m_pulsingIcon = nullptr;
	ShipIcon* m_leftShipIcon = nullptr;
	ShipIcon* m_rightShipIcon = nullptr;

	StarshipStates	m_starshipState = ATTRACTION_STATE;

	bool			m_isFirstFrameAttractionScreen = true;

	bool			m_tempPauseInput = false;
	bool			m_disableRespawn = false;
	bool			m_isLastFrameWave = false;

	bool			m_isScreenShaking = false;
	float			m_screenShakeScaleOverTime = 0.f;

	int				m_waveNumber = -1;
	int				m_livesIcons = 1;

	float			m_shakeTimer = 0.f;
	float			m_screenShakeAmount = SCREEN_SHAKE_AMOUNT;
	float			m_screenShakeDuration = SCREEN_SHAKE_DURATION;

	bool			m_canPlayVictorySound = false;
	bool			m_canPlayDefeatSound = false;

	Vertex			m_inGameStarVertsLayerOne[NUM_INGAME_STAR_VERTS];
	Vertex			m_inGameStarVertsLayerTwo[NUM_INGAME_STAR_VERTS];


	Vertex			m_attractStarVerts[NUM_ATTRACT_STAR_VERTS];
	bool			m_isStarFadingAnimation = true;


	SoundID			m_menuMusicLoop = MISSING_SOUND_ID;
	SoundID			m_gameMusicLoop = MISSING_SOUND_ID;
	SoundID			m_victorySound = MISSING_SOUND_ID;
	SoundID			m_defeatSound = MISSING_SOUND_ID;
	SoundID			m_newWaveSound = MISSING_SOUND_ID;
	SoundID			m_playerFireSound = MISSING_SOUND_ID;
	SoundID			m_bulletEnemyDamageSound = MISSING_SOUND_ID;
	SoundID			m_enemyDeathSound = MISSING_SOUND_ID;
	SoundID			m_playerDeathSound = MISSING_SOUND_ID;
	SoundID			m_playerRespawnSound = MISSING_SOUND_ID;

	SoundPlaybackID m_musicChannel = MISSING_SOUND_ID;
	SoundPlaybackID m_playerShipFireChannel = MISSING_SOUND_ID;
	SoundPlaybackID m_playerRespawnChannel = MISSING_SOUND_ID;
	SoundPlaybackID m_victorySoundChannel = MISSING_SOUND_ID;

protected:

	void			CheckForCollisions();
	void			CheckForEntityCollision(Entity* entityA, Entity* entityB);

	void			HandleEntityPushBack(Entity* entityA, Entity* entityB);
	
	void			CheckBulletsVsAsteroidsCollision();
	void			CheckBulletsVsBeetlesCollision();
	void			CheckBulletsVsWaspsCollision();
	void			CheckBulletsVsEmbermothsCollision();

	void			CheckBeetlesVsBeetlesCollision();

	void			CheckShipVsAsteroidsCollision();
	void			CheckShipVsBeetlesCollision();
	void			CheckShipVsWaspsCollision();
	void			CheckShipVsEmbermothsCollision();

	void			UpdateEntities(float deltaSeconds);
	void			UpdateAttractMode(float deltaSeconds);

	void			RenderEntities() const;
	void			RenderAttractMode() const;
	void			RenderUI() const;
	void			RenderHealthBars() const;

	bool			isReadyToStartNextWave() const;
	void			StartNextWave();
	int				GetNumLivingEntities() const;

private:
	void			KillAllEnemies();

	void			InitializeSounds();
	void			InitializeCameras();
	void			InitializeTexts();

	void			ShutdownCameras();

	void			GenerateStarFields();
	void			CheckShipVsLasersCollision();
};