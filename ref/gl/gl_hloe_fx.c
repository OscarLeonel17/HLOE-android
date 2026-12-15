/*
gl_hloe_fx.c - Half-Life: Opposing Effect visual FX & potato mode
Copyright (C) 2026 OscarLeonel17

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.
*/

#include "gl_local.h"

CVAR_DEFINE_AUTO( r_hloe_fx, "1", FCVAR_GLCONFIG, "enable HL2 flashlight cone, subtle motion blur, bloom and color boost" );
CVAR_DEFINE_AUTO( r_hloe_flashlight, "1", FCVAR_GLCONFIG, "enable HL2-style projected flashlight cone when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_blur, "1.0", FCVAR_GLCONFIG, "subtle rotational motion blur strength when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_contrast, "1.08", FCVAR_GLCONFIG, "subtle contrast boost when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_saturation, "1.12", FCVAR_GLCONFIG, "subtle saturation boost when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_bloom, "0.75", FCVAR_GLCONFIG, "bloom glow intensity when r_hloe_fx is 1 (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_bloom_threshold, "0.72", FCVAR_GLCONFIG, "brightness threshold for bloom glow (0.1 to 0.98)" );
CVAR_DEFINE_AUTO( r_hloe_dlight_boost, "1.35", FCVAR_GLCONFIG, "dynamic light brightness boost when r_hloe_fx is 1 (1.0 = normal)" );
CVAR_DEFINE_AUTO( r_potato, "0", FCVAR_GLCONFIG, "potato mode: disable FX and drop filtering/dynamic lights for maximum FPS" );

#define MAX_SUPPRESSED_DLIGHTS 4
static dlight_t *hloe_suppressed_dls[MAX_SUPPRESSED_DLIGHTS];
static float hloe_saved_dl_radii[MAX_SUPPRESSED_DLIGHTS];
static int hloe_suppressed_count = 0;

void GL_HLOE_InitCvars( void )
{
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_fx );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_flashlight );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_blur );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_contrast );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_saturation );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_bloom );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_bloom_threshold );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_dlight_boost );
	gEngfuncs.Cvar_RegisterVariable( &r_potato );
}

qboolean GL_HLOE_PostProcessActive( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return false;

	if( r_hloe_blur.value > 0.0f )
		return true;

	if( fabs( r_hloe_contrast.value - 1.0f ) > 0.001f )
		return true;

	if( fabs( r_hloe_saturation.value - 1.0f ) > 0.001f )
		return true;

	return false;
}

qboolean GL_HLOE_BloomActive( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return false;

	return r_hloe_bloom.value > 0.01f;
}

float GL_HLOE_DlightScale( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return 1.0f;

	return bound( 0.2f, r_hloe_dlight_boost.value, 4.0f );
}

void GL_HLOE_CheckCvars( void )
{
	if( FBitSet( r_potato.flags, FCVAR_CHANGED ))
	{
		ClearBits( r_potato.flags, FCVAR_CHANGED );

		if( r_potato.value )
		{
			gEngfuncs.Cvar_SetValue( "r_hloe_fx", 0.0f );
			gEngfuncs.Cvar_SetValue( "r_dynamic", 0.0f );
			gEngfuncs.Cvar_SetValue( "r_shadows", 0.0f );
			gEngfuncs.Cvar_SetValue( "r_detailtextures", 0.0f );
			gEngfuncs.Cvar_SetValue( "gl_texture_nearest", 1.0f );
			gEngfuncs.Cvar_SetValue( "gl_lightmap_nearest", 1.0f );
			gEngfuncs.Cvar_SetValue( "gl_msaa", 0.0f );
			gEngfuncs.Cvar_SetValue( "r_decals", 32.0f );
		}
		else
		{
			gEngfuncs.Cvar_SetValue( "r_hloe_fx", 1.0f );
			gEngfuncs.Cvar_SetValue( "r_dynamic", 1.0f );
			gEngfuncs.Cvar_SetValue( "r_detailtextures", 1.0f );
			gEngfuncs.Cvar_SetValue( "gl_texture_nearest", 0.0f );
			gEngfuncs.Cvar_SetValue( "gl_lightmap_nearest", 0.0f );
			gEngfuncs.Cvar_SetValue( "r_decals", 4096.0f );
		}
	}
}

static float GL_HLOE_AngleDelta( float a, float b )
{
	float d = anglemod( a ) - anglemod( b );

	if( d > 180.0f )
		d -= 360.0f;
	else if( d < -180.0f )
		d += 360.0f;

	return d;
}

static void GL_HLOE_UpdateMotionBlur( void )
{
	static qboolean have_prev = false;
	static vec3_t prev_angles = { 0.0f, 0.0f, 0.0f };
	static float smooth_x = 0.0f;
	static float smooth_y = 0.0f;
	float dt = (float)tr.frametime;

	if( r_potato.value || !r_hloe_fx.value || r_hloe_blur.value <= 0.0f || dt <= 0.0001f || dt > 0.25f )
	{
		smooth_x = 0.0f;
		smooth_y = 0.0f;
		tr.hloe_blur_x = 0.0f;
		tr.hloe_blur_y = 0.0f;
		VectorCopy( RI.rvp.viewangles, prev_angles );
		have_prev = true;
		return;
	}

	if( !have_prev )
	{
		VectorCopy( RI.rvp.viewangles, prev_angles );
		have_prev = true;
		tr.hloe_blur_x = 0.0f;
		tr.hloe_blur_y = 0.0f;
		return;
	}

	float dyaw = GL_HLOE_AngleDelta( RI.rvp.viewangles[YAW], prev_angles[YAW] );
	float dpitch = GL_HLOE_AngleDelta( RI.rvp.viewangles[PITCH], prev_angles[PITCH] );
	VectorCopy( RI.rvp.viewangles, prev_angles );

	float yaw_speed = dyaw / dt;
	float pitch_speed = dpitch / dt;
	float total_speed = (float)sqrt( yaw_speed * yaw_speed + pitch_speed * pitch_speed );

	float target_x = 0.0f;
	float target_y = 0.0f;
	const float deadzone = 110.0f;

	if( total_speed > deadzone )
	{
		float strength = bound( 0.0f, r_hloe_blur.value, 4.0f );
		float mag = bound( 0.0f, ( total_speed - deadzone ) / 520.0f, 1.0f ) * 0.011f * strength;

		target_x = ( -yaw_speed / total_speed ) * mag;
		target_y = ( pitch_speed / total_speed ) * mag;
	}

	float lerp = bound( 0.0f, dt * 16.0f, 1.0f );
	smooth_x += ( target_x - smooth_x ) * lerp;
	smooth_y += ( target_y - smooth_y ) * lerp;

	if( fabs( smooth_x ) < 0.00005f )
		smooth_x = 0.0f;
	if( fabs( smooth_y ) < 0.00005f )
		smooth_y = 0.0f;

	if( tr.rotation & 1 )
	{
		tr.hloe_blur_x = bound( -0.030f, smooth_y, 0.030f );
		tr.hloe_blur_y = bound( -0.030f, -smooth_x, 0.030f );
	}
	else
	{
		tr.hloe_blur_x = bound( -0.030f, smooth_x, 0.030f );
		tr.hloe_blur_y = bound( -0.030f, smooth_y, 0.030f );
	}
}

static qboolean GL_HLOE_IsLocalFlashlightDlight( const dlight_t *dl, int local_key )
{
	if( dl->die < gp_cl->time || dl->radius <= 0.0f )
		return false;

	// Vanilla Half-Life flashlight dlight
	if( dl->key == local_key && dl->radius <= 85.0f )
		return true;

	// Custom HLOE UpdateClearFlashlight dlFar (ent->index + 64)
	if( dl->key == ( local_key + 64 ) && fabs( dl->radius - 215.0f ) < 2.0f )
		return true;

	// Custom HLOE UpdateClearFlashlight dlNear (ent->index)
	if( dl->key == local_key && fabs( dl->radius - 150.0f ) < 2.0f &&
		dl->color.r == 215 && dl->color.g == 225 && dl->color.b == 240 )
		return true;

	return false;
}

void GL_HLOE_BeginScene( void )
{
	qboolean use_flashlight = false;

	hloe_suppressed_count = 0;

	if( FBitSet( RI.rvp.flags, RF_DRAW_WORLD ) && !FBitSet( RI.rvp.flags, RF_DRAW_CUBEMAP ))
		GL_HLOE_UpdateMotionBlur();

	if( !FBitSet( RI.rvp.flags, RF_DRAW_CUBEMAP ) && !r_potato.value && r_hloe_fx.value && r_hloe_flashlight.value && CL_IsViewEntityLocalPlayer( ))
	{
		int local_key = gp_cl->playernum + 1;
		cl_entity_t *local_player = CL_GetEntityByIndex( local_key );

		for( int i = 0; i < MAX_DLIGHTS; i++ )
		{
			dlight_t *dl = &gp_dlights[i];
			if( GL_HLOE_IsLocalFlashlightDlight( dl, local_key ))
			{
				if( hloe_suppressed_count < MAX_SUPPRESSED_DLIGHTS )
				{
					hloe_suppressed_dls[hloe_suppressed_count] = dl;
					hloe_saved_dl_radii[hloe_suppressed_count] = dl->radius;
					hloe_suppressed_count++;
				}
				dl->radius = 0.0f;
				use_flashlight = true;
			}
		}

		if( !use_flashlight && local_player && FBitSet( local_player->curstate.effects, EF_DIMLIGHT ) && !FBitSet( local_player->curstate.effects, EF_BRIGHTLIGHT ))
			use_flashlight = true;
	}

	tr.hloe_flashlight_active = use_flashlight;
	GL2_SetFlashlightMode( 0, 0.0f );
}

void GL_HLOE_EndScene( void )
{
	for( int i = 0; i < hloe_suppressed_count; i++ )
	{
		if( hloe_suppressed_dls[i] )
			hloe_suppressed_dls[i]->radius = hloe_saved_dl_radii[i];
	}
	hloe_suppressed_count = 0;

	tr.hloe_flashlight_active = false;
	GL2_SetFlashlightMode( 0, 0.0f );
}