/*
gl_hloe_fx.c - Half-Life: Oscars' Edition post-process & flashlight state
Copyright (C) 2026 OscarLeonel17

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.
*/

#include "gl_local.h"
#include "studio.h"

CVAR_DEFINE_AUTO( r_hloe_fx, "1", FCVAR_GLCONFIG, "enable HLOE post-process effects (bloom, tonemap, blur, underwater FX)" );
CVAR_DEFINE_AUTO( r_hloe_flashlight, "1", FCVAR_GLCONFIG, "enable HL2-style projected flashlight cone independently of potato mode" );
CVAR_DEFINE_AUTO( r_hloe_bloom_enable, "1", FCVAR_GLCONFIG, "quick toggle for bloom & sky bloom (turn off to boost FPS)" );
CVAR_DEFINE_AUTO( r_hloe_blur_enable, "1", FCVAR_GLCONFIG, "quick toggle for camera/explosion/aim blur (turn off to boost FPS)" );
CVAR_DEFINE_AUTO( r_hloe_tonemap_enable, "1", FCVAR_GLCONFIG, "quick toggle for GTA-style dark contrast curve" );
CVAR_DEFINE_AUTO( r_hloe_water_enable, "1", FCVAR_GLCONFIG, "quick toggle for underwater waves, darkening & caustics" );
CVAR_DEFINE_AUTO( r_hloe_blur, "1.0", FCVAR_GLCONFIG, "subtle rotational motion blur strength when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_contrast, "1.08", FCVAR_GLCONFIG, "subtle contrast boost when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_saturation, "1.12", FCVAR_GLCONFIG, "subtle saturation boost when r_hloe_fx is 1" );
CVAR_DEFINE_AUTO( r_hloe_bloom, "0.75", FCVAR_GLCONFIG, "bloom glow intensity when r_hloe_fx is 1 (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_bloom_threshold, "0.72", FCVAR_GLCONFIG, "brightness threshold for bloom glow (0.1 to 0.98)" );
CVAR_DEFINE_AUTO( r_hloe_sky_bloom, "0.85", FCVAR_GLCONFIG, "MetaRenderer-style skybox bloom intensity (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_tonemap, "0.85", FCVAR_GLCONFIG, "GTA-style dark shadow & highlight contrast curve (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_water, "1.0", FCVAR_GLCONFIG, "underwater waves, depth darkening and surface shimmer (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_vm_light, "1.0", FCVAR_GLCONFIG, "natural first-person arms & weapon lighting reaction (0 = vanilla)" );
CVAR_DEFINE_AUTO( r_hloe_exp_blur, "1.0", FCVAR_GLCONFIG, "explosion concussion radial blur strength (0 = off)" );
CVAR_DEFINE_AUTO( r_hloe_aim_blur, "0.0", FCVAR_GLCONFIG, "blur world background during reload/zoom while keeping weapon sharp" );
CVAR_DEFINE_AUTO( cl_hloe_screen_blur, "0.0", 0, "persistent screen blur for SDK effects like drowning/death (0 to 10)" );
CVAR_DEFINE_AUTO( r_hloe_dlight_boost, "1.35", FCVAR_GLCONFIG, "dynamic light brightness boost when r_hloe_fx is 1 (1.0 = normal)" );
CVAR_DEFINE_AUTO( r_hloe_reflections, "1", FCVAR_GLCONFIG, "HL: Source style screen-space reflections on smooth floors, metal & glass (never dirt/grass/rock)" );
CVAR_DEFINE_AUTO( r_hloe_water_reflect, "1", FCVAR_GLCONFIG, "HL: Source style transparent water with animated ripples, refraction & reflection" );
CVAR_DEFINE_AUTO( r_hloe_weapon_refl, "1", FCVAR_GLCONFIG, "lightweight metallic Fresnel reflection on first-person weapons" );
CVAR_DEFINE_AUTO( r_potato, "0", FCVAR_GLCONFIG, "potato mode: disable FX and drop filtering/dynamic lights for maximum FPS" );

#define MAX_SUPPRESSED_DLIGHTS 4
static dlight_t *hloe_suppressed_dls[MAX_SUPPRESSED_DLIGHTS];
static float hloe_saved_dl_radii[MAX_SUPPRESSED_DLIGHTS];
static int hloe_suppressed_count = 0;

void GL_HLOE_InitCvars( void )
{
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_fx );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_flashlight );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_bloom_enable );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_blur_enable );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_tonemap_enable );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_water_enable );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_blur );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_contrast );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_saturation );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_bloom );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_bloom_threshold );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_sky_bloom );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_tonemap );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_water );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_vm_light );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_exp_blur );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_aim_blur );
	gEngfuncs.Cvar_RegisterVariable( &cl_hloe_screen_blur );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_dlight_boost );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_reflections );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_water_reflect );
	gEngfuncs.Cvar_RegisterVariable( &r_hloe_weapon_refl );
	gEngfuncs.Cvar_RegisterVariable( &r_potato );
}

qboolean GL_HLOE_PostProcessActive( void )
{
	// Allow contrast and saturation adjustments even in Potato mode
	if( fabs( r_hloe_contrast.value - 1.0f ) > 0.001f || fabs( r_hloe_saturation.value - 1.0f ) > 0.001f )
		return true;

	if( r_potato.value || !r_hloe_fx.value )
		return false;

	if( cl_hloe_screen_blur.value > 0.01f )
		return true;

	if( r_hloe_blur_enable.value && ( r_hloe_blur.value > 0.0f || r_hloe_exp_blur.value > 0.01f || r_hloe_aim_blur.value > 0.01f ))
		return true;

	if( r_hloe_tonemap_enable.value && r_hloe_tonemap.value > 0.01f )
		return true;

	if( r_hloe_water_enable.value && r_hloe_water.value > 0.01f && ( tr.hloe_water_active || ENGINE_GET_PARM( PARM_WATER_LEVEL ) >= 3 ))
		return true;

	if( fabs( r_hloe_contrast.value - 1.0f ) > 0.001f )
		return true;

	if( fabs( r_hloe_saturation.value - 1.0f ) > 0.001f )
		return true;

	return false;
}

qboolean GL_HLOE_BloomActive( void )
{
	if( r_potato.value || !r_hloe_fx.value || !r_hloe_bloom_enable.value )
		return false;

	return r_hloe_bloom.value > 0.01f;
}

qboolean GL_HLOE_ReflActive( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return false;
	return r_hloe_reflections.value > 0.01f;
}

qboolean GL_HLOE_WaterReflectActive( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return false;
	return r_hloe_water_reflect.value > 0.01f;
}

qboolean GL_HLOE_WeaponReflActive( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return false;
	return r_hloe_weapon_refl.value > 0.01f;
}

void GL_HLOE_BindReflTex( void )
{
	if( !tr.targets.refl.texnum || !pglActiveTextureARB )
		return;
	gl_texture_t *tex = R_GetTexture( tr.targets.refl.texnum );
	if( !tex || !tex->texnum )
		return;
	pglActiveTextureARB( GL_TEXTURE0_ARB + 3 );
	pglBindTexture( GL_TEXTURE_2D, tex->texnum );
	pglTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	pglTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	pglActiveTextureARB( GL_TEXTURE0_ARB + glState.activeTMU );
	float inv_w = ( tr.targets.scene.width > 0 ) ? ( 1.0f / (float)tr.targets.scene.width ) : ( 1.0f / (float)Q_max( 1, gpGlobals->width ));
	float inv_h = ( tr.targets.scene.height > 0 ) ? ( 1.0f / (float)tr.targets.scene.height ) : ( 1.0f / (float)Q_max( 1, gpGlobals->height ));
	float ux = RI.vright[2];
	float uy = RI.vup[2];
	float uz = -RI.vforward[2];
	GL2_SetHloeRefl( inv_w, inv_h, ux, uy );
	GL2_SetHloeUp( ux, uy, uz, 0.0f );
}

// Returns: 0 = matte (dirt/sand/grass/rock/wood/concrete), 1 = tile/floor, 2 = metal, 3 = glass/window
int GL_HLOE_ClassifyTexture( const char *name )
{
	static const char *const deny[] = {
		"dirt", "mud", "sand", "grass", "moss", "rock", "stone", "cliff",
		"canyon", "mesa", "desert", "gravel", "snow", "soil", "earth", "ground",
		"tierra", "arena", "pasto", "roca", "wood", "crate", "box", "ply",
		"bark", "tree", "leaf", "bush", "plant", "vine", "fabric", "carpet",
		"cloth", "paper", "card", "flesh", "blood", "bone", "organic", "meat",
		"rust", "brick", "asphalt", "cobble", "plaster", "stucco", "drywall",
		"out_", "sky", "clip", "nodraw", "trigger", "origin", "hint", "skip", "concrete", "cement", "conc", NULL
	};
	static const char *const glass_ok[] = {
		"glass", "window", "wnd", "glz", "mirror", "screen", "monitor", "vidrio", "cristal", NULL
	};
	static const char *const metal_ok[] = {
		"metal", "steel", "iron", "chrome", "grate", "duct", "vent", "pipe",
		"mach", "comp", "panel", "tech", "lift", "elev", "door", "hev",
		"charg", "vend", "soda", "disp", "sil", "plat", "alum", "tank", "rail", "trm", NULL
	};
	static const char *const tile_ok[] = {
		"tile", "marble", "ceramic", "linol", "bath", "wc", "sink", "clean",
		"check", "flr", "floor", "piso", "mosaico", "lab1_flr", "c1a0_flr", "c2a4_flr", "fifties_flr", NULL
	};

	if( !name || !name[0] || name[0] == '!' || name[0] == '*' || name[0] == '{' )
		return 0;

	for( int i = 0; deny[i]; i++ )
		if( Q_stristr( name, deny[i] ))
			return 0;

	for( int i = 0; glass_ok[i]; i++ )
		if( Q_stristr( name, glass_ok[i] ))
			return 3;

	for( int i = 0; metal_ok[i]; i++ )
		if( Q_stristr( name, metal_ok[i] ))
			return 2;

	for( int i = 0; tile_ok[i]; i++ )
		if( Q_stristr( name, tile_ok[i] ))
			return 1;

	return 0;
}

float GL_HLOE_DlightScale( void )
{
	if( r_potato.value || !r_hloe_fx.value )
		return 1.0f;

	return bound( 0.2f, r_hloe_dlight_boost.value, 4.0f );
}

float GL_HLOE_GetWaterDepth( void )
{
	return tr.hloe_water_active ? tr.hloe_water_depth : 0.0f;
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

	if( r_potato.value || !r_hloe_fx.value || !r_hloe_blur_enable.value || r_hloe_blur.value <= 0.0f || dt <= 0.0001f || dt > 0.25f )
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

static void GL_HLOE_UpdateExplosionAndAimBlur( void )
{
	static cvar_t *cl_exp_hit = NULL;
	static float exp_timer = 0.0f;
	static float aim_smooth = 0.0f;
	float dt = (float)tr.frametime;

	if( dt < 0.0f || dt > 0.25f )
		dt = 0.016f;

	if( !cl_exp_hit )
		cl_exp_hit = gEngfuncs.pfnGetCvarPointer( "cl_hloe_exp_hit" );

	if( cl_exp_hit && cl_exp_hit->value > 0.001f )
	{
		float hit = bound( 0.0f, cl_exp_hit->value, 1.0f );
		if( hit > exp_timer )
			exp_timer = hit;
		gEngfuncs.Cvar_SetValue( "cl_hloe_exp_hit", 0.0f );
	}

	if( exp_timer > 0.0f )
	{
		exp_timer -= dt * 0.45f;
		if( exp_timer < 0.0f )
			exp_timer = 0.0f;
	}

	if( r_potato.value || !r_hloe_fx.value )
		tr.hloe_exp_blur = 0.0f;
	else
	{
		float exp_blur = ( r_hloe_blur_enable.value && r_hloe_exp_blur.value > 0.01f ) ? bound( 0.0f, exp_timer * exp_timer * 1.15f * r_hloe_exp_blur.value, 2.0f ) : 0.0f;
		float screen_blur = bound( 0.0f, cl_hloe_screen_blur.value, 10.0f ) * 0.25f;
		tr.hloe_exp_blur = bound( 0.0f, exp_blur + screen_blur, 2.5f );
	}

	// Reload / Aim background blur (only when enabled by user and render targets are active)
	qboolean want_aim = false;
	if( !r_potato.value && r_hloe_fx.value && r_hloe_blur_enable.value && r_hloe_aim_blur.value > 0.01f && !ENGINE_GET_PARM( PARM_THIRDPERSON ) && ENGINE_GET_PARM( PARM_LOCAL_HEALTH ) > 0 )
	{
		if( RI.rvp.fov_x > 1.0f && RI.rvp.fov_x < 75.0f )
			want_aim = true;
		else if( tr.viewent && tr.viewent->model && tr.viewent->model->type == mod_studio )
		{
			studiohdr_t *phdr = (studiohdr_t *)gEngfuncs.Mod_Extradata( mod_studio, tr.viewent->model );
			int seq = tr.viewent->curstate.sequence;
			if( phdr && seq >= 0 && seq < phdr->numseq )
			{
				mstudioseqdesc_t *pseq = (mstudioseqdesc_t *)((byte *)phdr + phdr->seqindex) + seq;
				if( Q_stristr( pseq->label, "reload" ) || Q_stristr( pseq->label, "insert" ))
					want_aim = true;
			}
		}
	}

	float aim_target = want_aim ? bound( 0.0f, r_hloe_aim_blur.value * 0.65f, 1.5f ) : 0.0f;
	aim_smooth += ( aim_target - aim_smooth ) * bound( 0.0f, dt * 8.0f, 1.0f );
	if( aim_smooth < 0.005f )
		aim_smooth = 0.0f;

	tr.hloe_aim_blur = aim_smooth;
	tr.hloe_late_viewmodel = ( aim_smooth > 0.01f && GL_RenderTargetsActive() );
}

static void GL_HLOE_UpdateUnderwater( void )
{
	if( r_potato.value || !r_hloe_fx.value || !r_hloe_water_enable.value || r_hloe_water.value <= 0.01f || !WORLDMODEL )
	{
		tr.hloe_water_active = false;
		tr.hloe_water_depth = 0.0f;
		tr.hloe_water_lookup = 0.0f;
		return;
	}

	int wl = RI.cached_waterlevel;
	if( wl < 3 )
		wl = ENGINE_GET_PARM( PARM_WATER_LEVEL );

	if( wl < 3 )
	{
		tr.hloe_water_active = false;
		tr.hloe_water_depth = 0.0f;
		tr.hloe_water_lookup = 0.0f;
		return;
	}

	float depth_units = 48.0f;
	cl_entity_t *water_ent = gEngfuncs.CL_GetWaterEntity( RI.rvp.vieworigin );

	if( water_ent && water_ent->model )
	{
		float top_z = water_ent->curstate.origin[2] + water_ent->model->maxs[2];
		if( top_z > RI.rvp.vieworigin[2] )
			depth_units = top_z - RI.rvp.vieworigin[2];
	}
	else
	{
		vec3_t probe;
		VectorCopy( RI.rvp.vieworigin, probe );
		for( int step = 1; step <= 32; step++ )
		{
			probe[2] = RI.rvp.vieworigin[2] + (float)( step * 16 );
			mleaf_t *leaf = gEngfuncs.Mod_PointInLeaf( probe, WORLDMODEL->nodes, WORLDMODEL );
			if( !leaf || ( leaf->contents != CONTENTS_WATER && leaf->contents != CONTENTS_SLIME && leaf->contents != CONTENTS_LAVA ))
			{
				depth_units = (float)( step * 16 );
				break;
			}
			depth_units = (float)( step * 16 );
		}
	}

	tr.hloe_water_active = true;
	tr.hloe_water_depth = bound( 0.0f, depth_units / 360.0f, 1.0f );
	tr.hloe_water_lookup = bound( 0.0f, RI.vforward[2], 1.0f );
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
	qboolean use_hl1_flashlight = false;

	hloe_suppressed_count = 0;

	if( FBitSet( RI.rvp.flags, RF_DRAW_WORLD ) && !FBitSet( RI.rvp.flags, RF_DRAW_CUBEMAP ))
	{
		GL_HLOE_UpdateMotionBlur();
		GL_HLOE_UpdateExplosionAndAimBlur();
		GL_HLOE_UpdateUnderwater();
		tr.hloe_sky_tag = ( GL_HLOE_BloomActive() && r_hloe_sky_bloom.value > 0.01f );
	}
	else
	{
		tr.hloe_late_viewmodel = false;
		tr.hloe_sky_tag = false;
	}

	// Decoupled from r_potato / r_hloe_fx so flashlight works in Potato Mode too
	if( !FBitSet( RI.rvp.flags, RF_DRAW_CUBEMAP ) && CL_IsViewEntityLocalPlayer( ))
	{
		int local_key = gp_cl->playernum + 1;
		cl_entity_t *local_player = CL_GetEntityByIndex( local_key );

		if( r_hloe_flashlight.value )
		{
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
		else
		{
			// Classic HL1 flashlight fallback: keep dlight active even if r_dynamic is 0 / Potato mode
			for( int i = 0; i < MAX_DLIGHTS; i++ )
			{
				dlight_t *dl = &gp_dlights[i];
				if( GL_HLOE_IsLocalFlashlightDlight( dl, local_key ))
				{
					use_hl1_flashlight = true;
					break;
				}
			}
			if( !use_hl1_flashlight && local_player && FBitSet( local_player->curstate.effects, EF_DIMLIGHT ) && !FBitSet( local_player->curstate.effects, EF_BRIGHTLIGHT ))
				use_hl1_flashlight = true;
		}
	}

	tr.hloe_flashlight_active = use_flashlight;
	tr.hloe_hl1_flashlight = use_hl1_flashlight;
	if( FBitSet( RI.rvp.flags, RF_DRAW_WORLD ) && !FBitSet( RI.rvp.flags, RF_DRAW_CUBEMAP ))
		tr.hloe_late_flashlight = use_flashlight;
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
	tr.hloe_hl1_flashlight = false;
	GL2_SetFlashlightMode( 0, 0.0f );
}