#pragma once

#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------
// Camera Size Configuration
constexpr float		PLAYER_VIEW_SIZE_X = 200.f;
constexpr float		PLAYER_VIEW_SIZE_Y = 100.f;

constexpr float		WORLD_SIZE_X = 400.f;
constexpr float		WORLD_SIZE_Y = 200.f;

constexpr float		SCREEN_SIZE_X = 1600.f;
constexpr float		SCREEN_SIZE_Y = 800.f;

constexpr float		WORLD_CENTER_X = WORLD_SIZE_X / 2.f;
constexpr float		WORLD_CENTER_Y = WORLD_SIZE_Y / 2.f;

//-----------------------------------------------------------------------------
// Game Wave Configuration
constexpr int		NUM_WAVES = 10;
constexpr int		NUM_ASTEROIDS_PER_WAVE[NUM_WAVES]	= { 20, 20, 20, 20, 20, 20, 20, 20, 20, 20 };
constexpr int		NUM_BEETLES_PER_WAVE[NUM_WAVES]		= {  3,  0,  5,  9,  5,  6,  9, 16, 24, 30 };
constexpr int		NUM_WASPS_PER_WAVE[NUM_WAVES]		= {  0,  3,  5,  7,  0,  4,  7, 13, 20, 25 };
constexpr int		NUM_EMBERMOTHS_PER_WAVE[NUM_WAVES]  = {  0,  0,  0,  0,  3,  5,  9, 11, 14, 15 };

constexpr float		ENTITY_HEALTH_INCREASE_MODIFIER = 1.2f;

//-----------------------------------------------------------------------------
// Asteroid Angular Velocity Configuration
constexpr float		MIN_ASTEROID_ANGULAR_VELOCITY_DEGREES = -200.0f;
constexpr float		MAX_ASTEROID_ANGULAR_VELOCITY_DEGREES = 200.0f;

//-----------------------------------------------------------------------------
// Max Entities Configuration
constexpr int		MAX_ASTEROIDS = 500;
constexpr int		MAX_BEETLES = 100;
constexpr int		MAX_BULLETS = 100;
constexpr int		MAX_EMBERMOTHS = 100;
constexpr int		MAX_WASPS = 100;
constexpr int		MAX_DEBRIS = 10000;

//-----------------------------------------------------------------------------
// Attraction Screen Configuration
constexpr int		VERTS_PER_STAR = 3;

constexpr int		MAX_ATTRACTION_STARS = 100;
constexpr int		NUM_ATTRACT_STAR_VERTS = MAX_ATTRACTION_STARS * VERTS_PER_STAR;

//-----------------------------------------------------------------------------
// Attraction Screen Configuration
constexpr int		MAX_INGAME_BACKGROUND_STARS = 2500;
constexpr int		NUM_INGAME_STAR_VERTS = MAX_INGAME_BACKGROUND_STARS * VERTS_PER_STAR;

//-----------------------------------------------------------------------------
// Entity Movement + AI Configuration
constexpr float		ASTEROID_SPEED = 20.f;

constexpr float		BEETLE_SPEED = 25.f;

constexpr float		BULLET_SPEED = 75.f;

constexpr float		EMBERMOTH_SPEED = 15.f;

constexpr float		WASP_MAX_SPEED = 70.f;
constexpr float		WASP_ACCELERATION = 70.f;

constexpr float		EMBERMOTH_LASER_WARMUP_SECONDS = 1.0f;
constexpr float		EMBERMOTH_FIRE_COOLDOWN_SECONDS = 2.0f;
constexpr float		EMBERMOTH_FIRING_DURATION_SECONDS = 2.0f;
constexpr float		EMBERMOTH_LASER_AIMING_THICKNESS = 0.1f;
constexpr float		EMBERMOTH_LASER_FIRED_MAX_THICKNESS = 1.0f;
constexpr float		EMBERMOTH_LASER_FIRED_MIN_THICKNESS = 0.5f;

//-----------------------------------------------------------------------------
// Player Ship Configuration
constexpr float		PLAYER_SHIP_ACCELERATION = 30.f;
constexpr float		PLAYER_SHIP_TURN_SPEED = 300.f;
constexpr float		PLAYER_SHIP_INVINCIBILITY_SECONDS = 2.0f;
															  
//-----------------------------------------------------------------------------
// Entity Lifetime Configuration
constexpr float		BULLET_LIFETIME_SECONDS = 2.0f;
constexpr float		DEBRIS_LIFETIME_SECONDS = 2.0f;
		  
//-----------------------------------------------------------------------------
// Entity Debris Count Configuration
constexpr int		MIN_ENTITY_DEBRIS_COUNT = 3;
constexpr int		MAX_ENTITY_DEBRIS_COUNT = 12;
		  
constexpr int		MIN_PLAYERSHIP_DEBRIS_COUNT = 5;
constexpr int		MAX_PLAYERSHIP_DEBRIS_COUNT = 30;
		  
constexpr int		MIN_BULLET_DEBRIS_COUNT = 1;
constexpr int		MAX_BULLET_DEBRIS_COUNT = 3;

//-----------------------------------------------------------------------------
// Screen Shake Configuration
constexpr float		PLAYER_DEATH_SCREEN_SHAKE_AMOUNT = 0.65f;
constexpr float		PLAYER_DEATH_SCREEN_SHAKE_DURATION = 2.0f;

constexpr float		ENEMY_DEATH_SCREEN_SHAKE_AMOUNT = 1.f;
constexpr float		ENEMY_DEATH_SCREEN_SHAKE_DURATION = .25f;

constexpr float		EMBERMOTH_LASER_FIRED_SCREEN_SHAKE_AMOUNT = 0.5f;
constexpr float		EMBERMOTH_LASER_FIRED_SHAKE_DURATION = 2.0f;

//-----------------------------------------------------------------------------
// Entity Debug Radii Configuration
constexpr float		ASTEROID_PHYSICS_RADIUS = 1.6f;
constexpr float		ASTEROID_COSMETIC_RADIUS = 2.0f;

constexpr float		BEETLE_COSMETIC_RADIUS = 2.25f;
constexpr float		BEETLE_PHYSICS_RADIUS = 1.75f;

constexpr float		BULLET_PHYSICS_RADIUS = 0.5f;
constexpr float		BULLET_COSMETIC_RADIUS = 2.0f;

constexpr float		EMBERMOTH_COSMETIC_RADIUS = 2.25f;
constexpr float		EMBERMOTH_PHYSICS_RADIUS = 1.75f;

constexpr float		PLAYER_SHIP_PHYSICS_RADIUS = 1.75f;
constexpr float		PLAYER_SHIP_COSMETIC_RADIUS = 2.25f;

constexpr float		WASP_COSMETIC_RADIUS = 2.25f;
constexpr float		WASP_PHYSICS_RADIUS = 1.75f;

//-------------------------------------------------------------------------------------------
// Debug Border Configuration
constexpr float		BORDER_THICKNESS = 4.f;
constexpr float		DEBUG_LINE_THICKNESS = 0.1f;

//-------------------------------------------------------------------------------------------
// Debug Draw Functions
void				DebugDrawRing(Vec2 const& center, float radius, float thickness, Rgba8 const& color);
void				DebugDrawLine(Vec2 const& start, Vec2 const& end, float thickness, Rgba8 const& color);