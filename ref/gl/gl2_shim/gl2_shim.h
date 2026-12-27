/*
vgl_shim.h - vitaGL custom immediate mode shim
Copyright (C) 2023 fgsfds

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#pragma once

// max verts in a single frame
#define GL2_MAX_VERTS 32768

int GL2_ShimInit( void );
void GL2_ShimInstall( void );
void GL2_ShimShutdown( void );
void GL2_ShimEndFrame( void );
void GL2_SetFlashlightMode( int mode, float intensity );
void GL2_SetPostFX( float blur_x, float blur_y, float contrast, float saturation );
void GL2_SetBloomPass( int mode, float p1, float p2, float p3 );
void GL2_SetHloeExtra( float p0, float p1, float p2, float p3 );
void GL2_SetWaterFX( float intensity, float depth, float time, float look_up );
void GL2_SetHloeMat( float mode, float strength, float time, float subtype );
void GL2_SetHloeRefl( float inv_w, float inv_h, float up_x, float up_y );
void GL2_SetHloeUp( float up_x, float up_y, float up_z, float extra );