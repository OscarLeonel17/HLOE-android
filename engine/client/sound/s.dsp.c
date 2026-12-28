/*
s_dsp.c - digital signal processing algorithms for audio FX (HLOE stereo echo & water FX)
Copyright (C) 2009 Uncle Mike
Copyright (C) 2016-2024 Alibek Omarov

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#include "common.h"
#include "client.h"
#include "sound.h"

#define MAX_ROOM_TYPES   ARRAYSIZE( rgsxpre )
#define MAX_MONO_DELAY   0.4f
#define MAX_REVERB_DELAY 0.1f
#define REVERB_XFADE     32
#define MAX_STEREO_DELAY 0.1f
#define MAXLP            10

typedef struct sx_preset_s
{
	float	room_lp;	// lowpass
	float	room_mod;	// modulation

	// reverb
	float	room_size;
	float	room_refl;
	float	room_rvblp;

	// delay
	float	room_delay;
	float	room_feedback;
	float	room_dlylp;
	float	room_left;
} sx_preset_t;

typedef struct dly_s
{
	size_t	cdelaysamplesmax;	// delay line array size

	// delay line pointers
	size_t	idelayinput;
	size_t	idelayoutput;

	// crossfade
	int	idelayoutputxf;	// output pointer
	int	xfade;		// value

	int	delaysamples;	// delay setting
	int	delayfeedback;	// feedback setting

	// lowpass
	int	lp;		// is lowpass enabled
	int	lp0, lp1, lp2;	// lowpass buffer

	// modulation
	int	mod;
	int	modcur;

	// delay line
	int	*lpdelayline;
} dly_t;

static const sx_preset_t rgsxpre[] =
{
//          -------reverb--------  -------delay--------
// lp  mod  size   refl   rvblp  delay  feedback  dlylp  left
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.0,   0.0,      2.0,   0.0    }, // 0 off
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.065, 0.1,      0.0,   0.01   }, // 1 generic
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.02,  0.75,     0.0,   0.01   }, // 2 metalic
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.03,  0.78,     0.0,   0.02   }, // 3
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.06,  0.77,     0.0,   0.03   }, // 4
{ 0.0, 0.0, 0.05,  0.85,  1.0,   0.008, 0.96,     2.0,   0.01   }, // 5 tunnel
{ 0.0, 0.0, 0.05,  0.88,  1.0,   0.01,  0.98,     2.0,   0.02   }, // 6
{ 0.0, 0.0, 0.05,  0.92,  1.0,   0.015, 0.995,    2.0,   0.04   }, // 7
{ 0.0, 0.0, 0.05,  0.84,  1.0,   0.0,   0.0,      2.0,   0.012  }, // 8 chamber
{ 0.0, 0.0, 0.05,  0.9,   1.0,   0.0,   0.0,      2.0,   0.008  }, // 9
{ 0.0, 0.0, 0.05,  0.95,  1.0,   0.0,   0.0,      2.0,   0.004  }, // 10
{ 0.0, 0.0, 0.05,  0.7,   0.0,   0.0,   0.0,      2.0,   0.012  }, // 11 brite
{ 0.0, 0.0, 0.055, 0.78,  0.0,   0.0,   0.0,      2.0,   0.008  }, // 12
{ 0.0, 0.0, 0.05,  0.86,  0.0,   0.0,   0.0,      2.0,   0.002  }, // 13
{ 1.0, 0.0, 0.0,   0.0,   1.0,   0.0,   0.0,      2.0,   0.01   }, // 14 water
{ 1.0, 0.0, 0.0,   0.0,   1.0,   0.06,  0.85,     2.0,   0.02   }, // 15
{ 1.0, 0.0, 0.0,   0.0,   1.0,   0.2,   0.6,      2.0,   0.05   }, // 16
{ 0.0, 0.0, 0.05,  0.8,   1.0,   0.0,   0.48,     2.0,   0.016  }, // 17 concrete
{ 0.0, 0.0, 0.06,  0.9,   1.0,   0.0,   0.52,     2.0,   0.01   }, // 18
{ 0.0, 0.0, 0.07,  0.94,  1.0,   0.3,   0.6,      2.0,   0.008  }, // 19
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.3,   0.42,     2.0,   0.0    }, // 20 outside
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.35,  0.48,     2.0,   0.0    }, // 21
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.38,  0.6,      2.0,   0.0    }, // 22
{ 0.0, 0.0, 0.05,  0.9,   1.0,   0.2,   0.28,     0.0,   0.0    }, // 23 cavern
{ 0.0, 0.0, 0.07,  0.9,   1.0,   0.3,   0.4,      0.0,   0.0    }, // 24
{ 0.0, 0.0, 0.09,  0.9,   1.0,   0.35,  0.5,      0.0,   0.0    }, // 25
{ 0.0, 1.0, 0.01,  0.9,   0.0,   0.0,   0.0,      2.0,   0.05   }, // 26 weirdo
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.009, 0.999,    2.0,   0.04   }, // 27
{ 0.0, 0.0, 0.001, 0.999, 0.0,   0.2,   0.8,      2.0,   0.05   }  // 28
};

// 0x0045dca8 enginegl.exe
// SHA256: 42383d32cd712e59ee2c1bd78b7ba48814e680e7026c4223e730111f34a60d66
static const sx_preset_t rgsxpre_hlalpha052[] =
{
//          -------reverb--------  -------delay--------
// lp  mod  size   refl   rvblp  delay  feedback  dlylp  left
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.0,   0.0,      2.0,   0.0    }, // 0 off
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.08,  0.8,      2.0,   0.0    }, // 1 generic
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.02,  0.75,     0.0,   0.001  }, // 2 metalic
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.03,  0.78,     0.0,   0.002  }, // 3
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.06,  0.77,     0.0,   0.003  }, // 4
{ 0.0, 0.0, 0.05,  0.85,  1.0,   0.008, 0.96,     2.0,   0.01   }, // 5 tunnel
{ 0.0, 0.0, 0.05,  0.88,  1.0,   0.01,  0.98,     2.0,   0.02   }, // 6
{ 0.0, 0.0, 0.05,  0.92,  1.0,   0.015, 0.995,    2.0,   0.04   }, // 7
{ 0.0, 0.0, 0.05,  0.84,  1.0,   0.0,   0.0,      2.0,   0.003  }, // 8 chamber
{ 0.0, 0.0, 0.05,  0.9,   1.0,   0.0,   0.0,      2.0,   0.002  }, // 9
{ 0.0, 0.0, 0.05,  0.95,  1.0,   0.0,   0.0,      2.0,   0.001  }, // 10
{ 0.0, 0.0, 0.05,  0.7,   0.0,   0.0,   0.0,      2.0,   0.003  }, // 11 brite
{ 0.0, 0.0, 0.055, 0.78,  0.0,   0.0,   0.0,      2.0,   0.002  }, // 12
{ 0.0, 0.0, 0.05,  0.86,  0.0,   0.0,   0.0,      2.0,   0.001  }, // 13
{ 1.0, 1.0, 0.0,   0.0,   1.0,   0.0,   0.0,      2.0,   0.01   }, // 14 water
{ 1.0, 1.0, 0.0,   0.0,   1.0,   0.06,  0.85,     2.0,   0.02   }, // 15
{ 1.0, 1.0, 0.0,   0.0,   1.0,   0.2,   0.6,      2.0,   0.05   }, // 16
{ 0.0, 0.0, 0.05,  0.8,   1.0,   0.15,  0.48,     2.0,   0.008  }, // 17 concrete
{ 0.0, 0.0, 0.06,  0.9,   1.0,   0.22,  0.52,     2.0,   0.005  }, // 18
{ 0.0, 0.0, 0.07,  0.94,  1.0,   0.3,   0.6,      2.0,   0.001  }, // 19
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.3,   0.42,     2.0,   0.0    }, // 20 outside
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.35,  0.48,     2.0,   0.0    }, // 21
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.38,  0.6,      2.0,   0.0    }, // 22
{ 0.0, 0.0, 0.05,  0.9,   1.0,   0.2,   0.28,     0.0,   0.0    }, // 23 cavern
{ 0.0, 0.0, 0.07,  0.9,   1.0,   0.3,   0.4,      0.0,   0.0    }, // 24
{ 0.0, 0.0, 0.09,  0.9,   1.0,   0.35,  0.5,      0.0,   0.0    }, // 25
{ 0.0, 1.0, 0.01,  0.9,   0.0,   0.0,   0.0,      2.0,   0.05   }, // 26 weirdo
{ 0.0, 0.0, 0.0,   0.0,   1.0,   0.009, 0.999,    2.0,   0.04   }, // 27
{ 0.0, 0.0, 0.001, 0.999, 0.0,   0.2,   0.8,      2.0,   0.05   }, // 28
};

static const sx_preset_t *ptable = rgsxpre;

// cvars
static CVAR_DEFINE_AUTO( room_off, "0", FCVAR_ARCHIVE, "disable DSP processing (GoldSrc compatible cvar)" );
static CVAR_DEFINE_AUTO( dsp_coeff_table, "0", FCVAR_ARCHIVE, "select DSP coefficient table: 0 for release or 1 for alpha 0.52" );
static CVAR_DEFINE_AUTO( room_type, "0",  0, "current room type preset" );
static CVAR_DEFINE( roomwater_type, "waterroom_type", "14", 0, "water room type" );
static CVAR_DEFINE( hisound, "room_hires", "2", FCVAR_ARCHIVE, "dsp quality. 1 for 22k, 2 for 44k(recommended) and 3 for 96k" );

// underwater/special fx modulations
static CVAR_DEFINE( sxmod_mod, "room_mod", "0", 0, "stereo amptitude modulation for room" );
static CVAR_DEFINE( sxmod_lowpass, "room_lp", "0", 0, "for water fx, lowpass for entire room" );

// stereo delay(no feedback)
static CVAR_DEFINE( sxste_delay, "room_left", "0", 0, "left channel delay time" );

// mono reverb
static CVAR_DEFINE( sxrvb_lp, "room_rvblp", "1", 0, "reverb: low pass filtering level" );
static CVAR_DEFINE( sxrvb_feedback, "room_refl", "0", 0, "reverb: decay time" );
static CVAR_DEFINE( sxrvb_size, "room_size", "0", 0, "reverb: initial reflection size" );

// mono delay
static CVAR_DEFINE( sxdly_lp, "room_dlylp", "1", 0, "mono delay: low pass filtering level" );
static CVAR_DEFINE( sxdly_feedback, "room_feedback", "0.2", 0, "mono delay: decay time" );
static CVAR_DEFINE( sxdly_delay, "room_delay", "0.8", 0, "mono delay: delay time" );

static int			idsp_dma_speed;
int			idsp_room;
static int			room_typeprev;
static int			hloe_sp_room = 0;
static int			hloe_sp_pending_room = 0;
static int			hloe_sp_pending_hits = 0;
static float			hloe_sp_muffle = 0.0f;
static float			hloe_sp_next_check = 0.0f;
static int			hloe_dly_prev_r = 0;

// routines
static int			sxamodl, sxamodr;      // amplitude modulation values
static int			sxamodlt, sxamodrt;    // modulation targets
static int			sxmod1cur, sxmod2cur;
static int			sxmod1, sxmod2;
static int			sxhires;

static dly_t monodly;
static dly_t reverbdly[2];
static dly_t stereodly;
static int			rgsxlp[MAXLP];

static void SX_Profiling_f( void );

/*
============
SX_ReloadRoomFX

============
*/
static void SX_ReloadRoomFX( void )
{
	SetBits( sxste_delay.flags, FCVAR_CHANGED );
	SetBits( sxrvb_size.flags, FCVAR_CHANGED );
	SetBits( sxrvb_feedback.flags, FCVAR_CHANGED );
	SetBits( sxdly_delay.flags, FCVAR_CHANGED );
	SetBits( room_type.flags, FCVAR_CHANGED );
}

/*
============
SX_Init()

Starts sound crackling system
============
*/
void SX_Init( void )
{
	dly_t nulldly = { 0 };

	monodly = nulldly;
	reverbdly[0] = nulldly;
	reverbdly[1] = nulldly;
	stereodly = nulldly;

	memset( rgsxlp, 0, sizeof( rgsxlp ));
	sxamodr = sxamodl = sxamodrt = sxamodlt = 255;

	idsp_dma_speed = SOUND_11k;
	Cvar_RegisterVariable( &hisound );
	sxhires = 2;

	sxmod1cur = sxmod1 = 350 * ( idsp_dma_speed / SOUND_11k );
	sxmod2cur = sxmod2 = 450 * ( idsp_dma_speed / SOUND_11k );

	Cvar_RegisterVariable( &room_off );
	Cvar_RegisterVariable( &dsp_coeff_table );
	Cvar_RegisterVariable( &roomwater_type );
	Cvar_RegisterVariable( &room_type );

	Cvar_RegisterVariable( &sxmod_lowpass );
	Cvar_RegisterVariable( &sxmod_mod );
	Cvar_RegisterVariable( &sxrvb_size );
	Cvar_RegisterVariable( &sxrvb_feedback );
	Cvar_RegisterVariable( &sxrvb_lp );
	Cvar_RegisterVariable( &sxdly_delay );
	Cvar_RegisterVariable( &sxdly_feedback );
	Cvar_RegisterVariable( &sxdly_lp );
	Cvar_RegisterVariable( &sxste_delay );

	Cmd_AddRestrictedCommand( "dsp_profile", SX_Profiling_f, "dsp stress-test, first argument is room_type" );

	SX_ReloadRoomFX();
}

/*
===========
DLY_Free

Free memory allocated for DSP
===========
*/
static void DLY_Free( dly_t *dly )
{
	if( dly->lpdelayline )
	{
		Mem_Free( dly->lpdelayline );
		dly->lpdelayline = NULL;
	}

	dly->cdelaysamplesmax = 0;
	dly->idelayinput = 0;
	dly->idelayoutput = 0;
	dly->idelayoutputxf = 0;
	dly->xfade = 0;
	dly->delaysamples = 0;
	dly->delayfeedback = 0;
	dly->lp0 = dly->lp1 = dly->lp2 = 0;
	dly->mod = dly->modcur = 0;
}

/*
==========
SX_Shutdown

Stop DSP processor
==========
*/
void SX_Free( void )
{
	DLY_Free( &monodly );
	DLY_Free( &reverbdly[0] );
	DLY_Free( &reverbdly[1] );
	DLY_Free( &stereodly );

	Cmd_RemoveCommand( "dsp_profile" );
}

/*
===========
DLY_Init

Initialize dly
===========
*/
static void DLY_Init( dly_t *cur, float delay )
{
	int saved_delay = cur->delaysamples;
	DLY_Free( cur ); // free dly if it's allocated

	cur->cdelaysamplesmax = (size_t)Q_max( 2, ((int)(delay * idsp_dma_speed) << sxhires) + 2 );
	cur->lpdelayline = (int *)Mem_Calloc( sndpool, cur->cdelaysamplesmax * sizeof( int ));
	if( !cur->lpdelayline )
	{
		cur->cdelaysamplesmax = 0;
		return;
	}

	cur->delaysamples = bound( 1, saved_delay, (int)cur->cdelaysamplesmax - 1 );
	cur->xfade = 0;

	// init modulation
	cur->mod = cur->modcur = 0;

	// init lowpass
	cur->lp = 1;
	cur->lp0 = cur->lp1 = cur->lp2 = 0;

	cur->idelayinput = 0;
	cur->idelayoutput = cur->cdelaysamplesmax - (size_t)cur->delaysamples;
	cur->idelayoutputxf = (int)cur->idelayoutput;
}

/*
============
DLY_MovePointer

Checks overflow and moves pointer
============
*/
static void DLY_MovePointer( dly_t *dly )
{
	if( ++dly->idelayinput >= dly->cdelaysamplesmax )
		dly->idelayinput = 0;

	if( ++dly->idelayoutput >= dly->cdelaysamplesmax )
		dly->idelayoutput = 0;
}

/*
=============
DLY_CheckNewStereoDelayVal

Update stereo processor settings if we are in new room
=============
*/
static void DLY_CheckNewStereoDelayVal( void )
{
	dly_t *dly = &stereodly;
	float delay = sxste_delay.value;

	if( !FBitSet( sxste_delay.flags, FCVAR_CHANGED ))
		return;

	if( delay == 0 )
	{
		DLY_Free( dly );
	}
	else
	{
		int	samples;

		delay = Q_min( delay, MAX_STEREO_DELAY );
		samples = (int)(delay * idsp_dma_speed) << sxhires;
		if( samples <= 0 )
		{
			DLY_Free( dly );
			return;
		}

		// re-init dly
		if( !dly->lpdelayline )
		{
			dly->delaysamples = samples;
			DLY_Init( dly, MAX_STEREO_DELAY );
			if( !dly->lpdelayline )
				return;
		}

		samples = bound( 1, samples, (int)dly->cdelaysamplesmax - 1 );

		if( dly->delaysamples != samples )
		{
			int max_s = (int)dly->cdelaysamplesmax;
			int target = (int)dly->idelayinput - samples;
			while( target < 0 ) target += max_s;
			dly->idelayoutputxf = target % max_s;
			dly->xfade = 128;
			dly->delaysamples = samples;
		}

		dly->modcur = dly->mod = 0;
	}
}

/*
=============
DLY_DoStereoDelay

Do stereo processing
=============
*/
static void DLY_DoStereoDelay( portable_samplepair_t *paint, int count )
{
	dly_t *dly = &stereodly;

	if( !dly->lpdelayline )
		return; // inactive

	for( ; count; count--, paint++ )
	{
		int delay;

		if( dly->mod && --dly->modcur < 0 )
			dly->modcur = dly->mod;

		delay = dly->lpdelayline[dly->idelayoutput];

		// process only if crossfading, active left value or delayline
		if( delay || paint->left || dly->xfade )
		{
			// set up new crossfade, if not crossfading, not modulating, but going to
			if( !dly->xfade && !dly->modcur && dly->mod )
			{
				dly->idelayoutputxf = dly->idelayoutput + ((COM_RandomLong( 0, 255 ) * dly->delaysamples ) >> 9 );
				dly->xfade = 128;
			}

			{
				int max_s = (int)dly->cdelaysamplesmax;
				int xf = dly->idelayoutputxf % max_s;
				if( xf < 0 ) xf += max_s;
				dly->idelayoutputxf = xf;
			}

			// modify delay, if crossfading
			if( dly->xfade )
			{
				int samplexf = dly->lpdelayline[dly->idelayoutputxf] * (128 - dly->xfade) >> 7;
				delay = samplexf + ((delay * dly->xfade) >> 7);
				if( ++dly->idelayoutputxf >= dly->cdelaysamplesmax )
					dly->idelayoutputxf = 0;
				if( --dly->xfade == 0 )
					dly->idelayoutput = dly->idelayoutputxf;
			}

			// save left value to delay line
			dly->lpdelayline[dly->idelayinput] = CLIP16( paint->left );

			// paint new delay value
			paint->left = delay;
		}
		else
		{
			// clear delay line
			dly->lpdelayline[dly->idelayinput] = 0;
		}

		DLY_MovePointer( dly );
	}
}

/*
=============
DLY_CheckNewDelayVal

Update delay processor settings if we are in new room
=============
*/
static void DLY_CheckNewDelayVal( void )
{
	dly_t *dly = &monodly;
	float delay = sxdly_delay.value;

	if( FBitSet( sxdly_delay.flags, FCVAR_CHANGED ))
	{
		if( delay == 0 )
		{
			DLY_Free( dly );
		}
		else
		{
			int samples;

			delay = Q_min( delay, MAX_MONO_DELAY );
			samples = (int)(delay * idsp_dma_speed) << sxhires;
			if( samples <= 0 )
			{
				DLY_Free( dly );
			}
			else
			{
				// init dly only if not allocated (avoids harsh click on room changes)
				if( !dly->lpdelayline )
				{
					dly->delaysamples = samples;
					DLY_Init( dly, MAX_MONO_DELAY );
				}

				if( dly->lpdelayline && dly->cdelaysamplesmax > 1 )
				{
					samples = bound( 1, samples, (int)dly->cdelaysamplesmax - 1 );
					dly->delaysamples = samples;
					if( dly->idelayinput >= dly->cdelaysamplesmax )
						dly->idelayinput = 0;
					{
						int max_s = (int)dly->cdelaysamplesmax;
						int outp = (int)dly->idelayinput - samples;
						while( outp < 0 ) outp += max_s;
						dly->idelayoutput = (size_t)( outp % max_s );
					}
				}
			}
		}
	}

	dly->lp = sxdly_lp.value;
	dly->delayfeedback = Q_min( 224, (int)( 255.0f * bound( 0.0f, sxdly_feedback.value, 0.88f )));
}

/*
=============
DLY_DoDelay

Do delay processing
=============
*/
static void DLY_DoDelay( portable_samplepair_t *paint, int count )
{
	dly_t *dly = &monodly;

	if( !dly->lpdelayline || !count )
		return; // inactive

	for( ; count; count--, paint++ )
	{
		int delay = dly->lpdelayline[dly->idelayoutput];

		// don't process if delay line and left/right samples are zero
		if( delay || paint->left || paint->right )
		{
			// calculate delayed value from average
			int val = (( paint->left + paint->right ) >> 1 ) + (( dly->delayfeedback * delay ) >> 8 );
			val = CLIP16( val );

			if( dly->lp ) // lowpass
			{
				val = ( dly->lp0 + dly->lp1 + val ) / 3;
				dly->lp0 = dly->lp1;
				dly->lp1 = val;
			}

			dly->lpdelayline[dly->idelayinput] = val;

			float escale = bound( 0.0f, s_hloe_echo.value, 1.5f );
			val = ( val * (int)( 44.0f * escale )) >> 8;

			if( escale > 0.01f )
			{
				// Clean scaled stereo spread (never mix raw unscaled lp0)
				int val_l = val;
				int val_r = ( val * 3 + hloe_dly_prev_r ) >> 2;
				hloe_dly_prev_r = val;
				paint->left = CLIP16( paint->left + val_l );
				paint->right = CLIP16( paint->right + val_r );
			}
			else
			{
				hloe_dly_prev_r = 0;
				paint->left = CLIP16( paint->left + val );
				paint->right = CLIP16( paint->right + val );
			}
		}
		else
		{
			dly->lpdelayline[dly->idelayinput] = 0;
			dly->lp0 = dly->lp1 = dly->lp2 = 0;
			hloe_dly_prev_r = 0;
		}

		DLY_MovePointer( dly );
	}
}

/*
===========
RVB_SetUpDly

Set up dly for reverb
===========
*/
static void RVB_SetUpDly( dly_t *dly, float delay, int kmod )
{
	int	samples;

	delay = Q_min( delay, MAX_REVERB_DELAY );
	samples = (int)(delay * idsp_dma_speed) << sxhires;
	if( samples <= 0 )
	{
		DLY_Free( dly );
		return;
	}

	if( !dly->lpdelayline )
	{
		dly->delaysamples = samples;
		DLY_Init( dly, MAX_REVERB_DELAY );
		if( !dly->lpdelayline )
			return;
	}

	samples = bound( 1, samples, (int)dly->cdelaysamplesmax - 1 );
	dly->modcur = dly->mod = Q_max( 1, (int)(kmod * idsp_dma_speed / SOUND_11k) << sxhires );

	// set up crossfade, if delay has changed
	if( dly->delaysamples != samples )
	{
		int max_s = (int)dly->cdelaysamplesmax;
		int target = (int)dly->idelayinput - samples;
		while( target < 0 ) target += max_s;
		dly->idelayoutputxf = target % max_s;
		dly->xfade = REVERB_XFADE;
		dly->delaysamples = samples;
	}
}

/*
===========
RVB_CheckNewReverbVal

Update reverb settings if we are in new room
===========
*/
static void RVB_CheckNewReverbVal( void )
{
	dly_t *dly1 = &reverbdly[0];
	dly_t *dly2 = &reverbdly[1];
	float delay = sxrvb_size.value;

	if( FBitSet( sxrvb_size.flags, FCVAR_CHANGED ))
	{
		if( delay == 0.0f )
		{
			DLY_Free( dly1 );
			DLY_Free( dly2 );
		}
		else
		{
			RVB_SetUpDly( dly1, delay, 500 );
			RVB_SetUpDly( dly2, delay * 0.71f, 700 );
		}
	}

	dly1->lp = dly2->lp = sxrvb_lp.value;
	dly1->delayfeedback = dly2->delayfeedback = Q_min( 224, (int)( 255.0f * bound( 0.0f, sxrvb_feedback.value, 0.88f )));
}

/*
===========
RVB_DoReverbForOneDly

Do reverberation for one dly
===========
*/
static int RVB_DoReverbForOneDly( dly_t *dly, const int vlr, const portable_samplepair_t *samplepair )
{
	int	delay;
	int	voutm = 0;

	if( --dly->modcur < 0 )
		dly->modcur = dly->mod;

	delay = dly->lpdelayline[dly->idelayoutput];

	if( dly->xfade || delay || samplepair->left || samplepair->right )
	{
		int	val, valt;

		// modulate delay rate safely (signed wrap prevents negative heap reads)
		if( !dly->xfade && dly->mod > 0 && !dly->modcur )
		{
			int max_s = (int)dly->cdelaysamplesmax;
			int offset = ( COM_RandomLong( 0, 63 ) * ( delay >> 8 )) >> 4;
			int xf = ((int)dly->idelayoutput + offset ) % max_s;
			if( xf < 0 ) xf += max_s;
			dly->idelayoutputxf = xf;
			dly->xfade = REVERB_XFADE;
		}

		if( dly->xfade )
		{
			int max_s = (int)dly->cdelaysamplesmax;
			if( dly->idelayoutputxf < 0 || dly->idelayoutputxf >= max_s )
			{
				int xf = dly->idelayoutputxf % max_s;
				if( xf < 0 ) xf += max_s;
				dly->idelayoutputxf = xf;
			}
			int samplexf = (dly->lpdelayline[dly->idelayoutputxf] * (REVERB_XFADE - dly->xfade)) / REVERB_XFADE;
			delay = ((delay * dly->xfade) / REVERB_XFADE) + samplexf;
			if( ++dly->idelayoutputxf >= dly->cdelaysamplesmax )
				dly->idelayoutputxf = 0;
			if( --dly->xfade == 0 )
				dly->idelayoutput = dly->idelayoutputxf;
		}

		if( delay )
		{
			val = vlr + ( ( dly->delayfeedback * delay ) >> 8 );
			val = CLIP16( val );
		}
		else
			val = vlr;

		if( dly->lp )
		{
			valt = (dly->lp0 + val) >> 1;
			dly->lp0 = val;
		}
		else
			valt = val;

		voutm = dly->lpdelayline[dly->idelayinput] = valt;
	}
	else
	{
		voutm = dly->lpdelayline[dly->idelayinput] = 0;
		dly->lp0 = 0;
	}

	DLY_MovePointer( dly );
	return voutm;
}

/*
===========
RVB_DoReverb

Do reverberation processing
===========
*/
static void RVB_DoReverb( portable_samplepair_t *paint, int count )
{
	dly_t *dly1 = &reverbdly[0];
	dly_t *dly2 = &reverbdly[1];

	if( !dly1->lpdelayline || !dly2->lpdelayline || !count )
		return;

	float escale = bound( 0.0f, s_hloe_echo.value, 1.5f );

	for( ; count; count--, paint++ )
	{
		int vlr = ( paint->left + paint->right ) >> 1;
		int v1 = RVB_DoReverbForOneDly( dly1, vlr, paint );
		int v2 = RVB_DoReverbForOneDly( dly2, vlr, paint );

		if( escale > 0.01f )
		{
			int out_l = ( v1 * 11 + v2 * 5 ) >> 4;
			int out_r = ( v2 * 11 + v1 * 5 ) >> 4;
			int mul = (int)( ( dsp_coeff_table.value == 1.0f ? 42.0f : 44.0f ) * escale );
			out_l = ( out_l * mul ) >> 8;
			out_r = ( out_r * mul ) >> 8;
			paint->left = CLIP16( paint->left + out_l );
			paint->right = CLIP16( paint->right + out_r );
		}
		else
		{
			int voutm = v1 + v2;

			if( dsp_coeff_table.value == 1.0f )
				voutm /= 6; // alpha
			else voutm = (11 * voutm) >> 6;

			paint->left = CLIP16( paint->left + voutm );
			paint->right = CLIP16( paint->right + voutm );
		}
	}
}

/*
===========
RVB_DoAMod

Do amplification modulation processing
===========
*/
static void RVB_DoAMod( portable_samplepair_t *paint, int count )
{
	if( !sxmod_lowpass.value && !sxmod_mod.value )
		return;

	for( ; count; count--, paint++ )
	{
		portable_samplepair_t res = *paint;

		if( sxmod_lowpass.value )
		{
			res.left  = ( rgsxlp[0] + rgsxlp[1] + rgsxlp[2] + res.left ) >> 2;
			res.right = ( rgsxlp[5] + rgsxlp[6] + rgsxlp[7] + res.right ) >> 2;

			rgsxlp[0] = rgsxlp[1];
			rgsxlp[1] = rgsxlp[2];
			rgsxlp[2] = paint->left;
			rgsxlp[5] = rgsxlp[6];
			rgsxlp[6] = rgsxlp[7];
			rgsxlp[7] = paint->right;
		}

		if( sxmod_mod.value )
		{
			if( --sxmod1cur < 0 )
				sxmod1cur = sxmod1;

			if( !sxmod1cur )
				sxamodlt = COM_RandomLong( 32, 255 );

			if( --sxmod2cur < 0 )
				sxmod2cur = sxmod2;

			if( !sxmod2cur )
				sxamodrt = COM_RandomLong( 32, 255 );

			res.left = (sxamodl * res.left) >> 8;
			res.right = (sxamodr * res.right) >> 8;

			if( sxamodl < sxamodlt )
				sxamodl++;
			else if( sxamodl > sxamodlt )
				sxamodl--;

			if( sxamodr < sxamodrt )
				sxamodr++;
			else if( sxamodr > sxamodrt )
				sxamodr--;
		}

		paint->left = CLIP16( res.left );
		paint->right = CLIP16( res.right );
	}
}

static void SX_CheckPresets( void )
{
	if( FBitSet( dsp_coeff_table.flags, FCVAR_CHANGED ))
	{
		switch( (int)dsp_coeff_table.value )
		{
		case 0: // release
			ptable = rgsxpre;
			break;
		case 1: // alpha
			ptable = rgsxpre_hlalpha052;
			break;
		default:
			ptable = rgsxpre;
			break;
		}

		SX_ReloadRoomFX();
		room_typeprev = -1;
		ClearBits( dsp_coeff_table.flags, FCVAR_CHANGED );
	}

	if( cl.local.waterlevel > 2 )
		idsp_room = roomwater_type.value;
	else if( s_hloe_sound_physics.value > 0.01f )
		idsp_room = hloe_sp_room;
	else
		idsp_room = room_type.value;

	// don't pass invalid presets
	idsp_room = bound( 0, idsp_room, (int)MAX_ROOM_TYPES - 1 );

	if( FBitSet( hisound.flags, FCVAR_CHANGED ))
	{
		int new_hires = bound( 0, (int)hisound.value, 3 );
		if( new_hires != sxhires )
		{
			sxhires = new_hires;
			DLY_Free( &monodly );
			DLY_Free( &reverbdly[0] );
			DLY_Free( &reverbdly[1] );
			DLY_Free( &stereodly );
			SX_ReloadRoomFX();
			room_typeprev = -1;
		}
		ClearBits( hisound.flags, FCVAR_CHANGED );
	}

	if( idsp_room == room_typeprev && idsp_room == 0 )
		return;

	if( idsp_room != room_typeprev )
	{
		const sx_preset_t *cur = &ptable[idsp_room];

		Cvar_DirectSetValue( &sxmod_lowpass, cur->room_lp );
		Cvar_DirectSetValue( &sxmod_mod, cur->room_mod );
		Cvar_DirectSetValue( &sxrvb_size, cur->room_size );
		Cvar_DirectSetValue( &sxrvb_feedback, cur->room_refl );
		Cvar_DirectSetValue( &sxrvb_lp, cur->room_rvblp );
		Cvar_DirectSetValue( &sxdly_delay, cur->room_delay );
		Cvar_DirectSetValue( &sxdly_feedback, cur->room_feedback );
		Cvar_DirectSetValue( &sxdly_lp, cur->room_dlylp );
		Cvar_DirectSetValue( &sxste_delay, cur->room_left );
	}

	room_typeprev = idsp_room;

	RVB_CheckNewReverbVal( );
	DLY_CheckNewDelayVal( );
	DLY_CheckNewStereoDelayVal();

	ClearBits( sxrvb_size.flags, FCVAR_CHANGED );
	ClearBits( sxdly_delay.flags, FCVAR_CHANGED );
	ClearBits( sxste_delay.flags, FCVAR_CHANGED );
}

/*
===========
SX_RoomFX

(xash dsp interface)
===========
*/
static void SX_HloeWaterFX( portable_samplepair_t *paint, int count )
{
	static float lp_l = 0.0f, lp_r = 0.0f;
	static float sub_l = 0.0f, sub_r = 0.0f;
	static float cur_phase = 0.0f;

	if( count <= 0 || s_hloe_water_fx.value <= 0.01f || cl.local.waterlevel < 3 )
	{
		lp_l = lp_r = sub_l = sub_r = 0.0f;
		cur_phase = 0.0f;
		return;
	}

	float depth = bound( 0.0f, S_GetUnderwaterDepth(), 1.0f );
	float strength = bound( 0.0f, s_hloe_water_fx.value, 2.0f );
	float wet = bound( 0.0f, strength * 0.85f, 1.0f );
	float alpha = 0.135f - depth * 0.075f;
	alpha = bound( 0.045f, alpha, 0.16f );

	float rate = (float)( snd.format.speed > 0 ? snd.format.speed : SOUND_DMA_SPEED );
	float dphase = 2.0f * M_PI_F * 0.85f / rate;

	for( int i = 0; i < count; i++ )
	{
		float l = (float)paint[i].left;
		float r = (float)paint[i].right;

		lp_l += alpha * ( l - lp_l );
		lp_r += alpha * ( r - lp_r );
		sub_l += 0.018f * ( lp_l - sub_l );
		sub_r += 0.018f * ( lp_r - sub_r );

		float sway = sinf( cur_phase ) * 0.10f * Q_min( strength, 1.5f );
		float wl = ( lp_l + sub_l * 0.35f * strength ) * ( 1.0f + sway );
		float wr = ( lp_r + sub_r * 0.35f * strength ) * ( 1.0f - sway );

		cur_phase += dphase;
		if( cur_phase > 6.2831853f ) cur_phase -= 6.2831853f;

		paint[i].left = CLIP16( (int)( l * ( 1.0f - wet ) + wl * wet ));
		paint[i].right = CLIP16( (int)( r * ( 1.0f - wet ) + wr * wet ));
	}
}

static qboolean SX_HloeRayHitsSky( const vec3_t end, const vec3_t dir )
{
	if( !cl.worldmodel )
		return false;

	vec3_t probe;
	VectorMA( end, 4.0f, dir, probe );
	mleaf_t *leaf = Mod_PointInLeaf( probe, cl.worldmodel->nodes, cl.worldmodel );
	return ( leaf && leaf->contents == CONTENTS_SKY );
}

static qboolean SX_HloeIsMetalTex( const char *name )
{
	static const char *const metal_keys[] = {
		"duct", "vent", "grate", "metal", "steel", "iron", "pipe",
		"alum", "shaft", "chrome", "sil", "mach", "panel", "met", NULL
	};

	if( !name || !name[0] )
		return false;

	for( int i = 0; metal_keys[i]; i++ )
		if( Q_stristr( name, metal_keys[i] ))
			return true;

	return false;
}

void S_HLOE_UpdateSoundPhysics( void )
{
	if( s_hloe_sound_physics.value <= 0.01f || !cl.worldmodel || cls.state != ca_active || cl.local.waterlevel > 2 )
	{
		hloe_sp_room = 0;
		hloe_sp_pending_room = 0;
		hloe_sp_pending_hits = 0;
		hloe_sp_muffle = 0.0f;
		return;
	}

	if( host.realtime < hloe_sp_next_check && hloe_sp_next_check - host.realtime < 1.0f )
		return;

	hloe_sp_next_check = host.realtime + 0.15f;

	// 13 rays: 8 horizontal (every 45 deg to catch angled doorways), up, down, and 3 upper diagonals
	static const vec3_t dirs[13] =
	{
		{  1.0f,    0.0f,    0.0f   },
		{ -1.0f,    0.0f,    0.0f   },
		{  0.0f,    1.0f,    0.0f   },
		{  0.0f,   -1.0f,    0.0f   },
		{  0.707f,  0.707f,  0.0f   },
		{ -0.707f,  0.707f,  0.0f   },
		{  0.707f, -0.707f,  0.0f   },
		{ -0.707f, -0.707f,  0.0f   },
		{  0.0f,    0.0f,    1.0f   },
		{  0.0f,    0.0f,   -1.0f   },
		{  0.707f,  0.707f,  0.707f },
		{ -0.707f,  0.707f,  0.707f },
		{  0.0f,   -0.707f,  0.707f },
	};

	const float max_dist = 640.0f;
	float horiz_sum = 0.0f;
	float up_dist = max_dist;
	int sky_hits = 0;
	int open_exits = 0;
	int metal_hits = 0;
	int close_walls = 0;

	for( int i = 0; i < 13; i++ )
	{
		vec3_t end;
		VectorMA( snd.origin, max_dist, dirs[i], end );
		pmtrace_t tr = CL_TraceLine( snd.origin, end, PM_STUDIO_IGNORE );
		float d = tr.fraction * max_dist;
		qboolean hit_sky = ( tr.fraction < 0.99f && SX_HloeRayHitsSky( tr.endpos, dirs[i] ));

		if( i < 8 )
		{
			horiz_sum += d;
			if( hit_sky || tr.fraction >= 0.92f )
				open_exits++;
			if( d < 120.0f && !hit_sky )
				close_walls++;
		}
		else if( i == 8 )
		{
			up_dist = d;
		}

		if( i >= 8 && i != 9 && ( tr.fraction >= 0.99f || hit_sky ))
			sky_hits++;

		// Check metal surfaces on cardinal walls, ceiling, and floor (for ducts/vents/grates)
		if(( i < 4 || i == 8 || i == 9 ) && tr.fraction < 0.99f && !hit_sky && tr.ent >= 0 )
		{
			const char *tex = PM_CL_TraceTexture( tr.ent, snd.origin, end );
			if( SX_HloeIsMetalTex( tex ))
				metal_hits++;
		}
	}

	float avg_h = horiz_sum * 0.125f;
	float avg_space = ( avg_h * 4.0f + up_dist ) * 0.2f;
	int new_room = 0;
	float new_muffle = 0.0f;
	qboolean instant_open = false;

	if( sky_hits >= 2 || open_exits >= 2 || ( up_dist > 520.0f && avg_h > 340.0f ))
	{
		// Open exterior or wide outdoor opening: clean sound immediately
		new_room = 0;
		new_muffle = 0.0f;
		instant_open = true;
	}
	else if( open_exits == 1 || sky_hits == 1 )
	{
		// Interior room with a doorway/window leading outside
		if( metal_hits >= 3 && avg_space < 145.0f )
			new_room = 2;
		else if( avg_h < 280.0f && up_dist < 240.0f )
			new_room = 8;
		else
			new_room = 0;
	}
	else if( avg_space < 130.0f && up_dist < 115.0f )
	{
		if( metal_hits >= 2 )
			new_room = 2;
		else if( close_walls >= 6 )
		{
			new_room = 0;
			new_muffle = bound( 0.0f, ( 130.0f - avg_space ) / 100.0f * 0.45f, 0.45f );
		}
		else
			new_room = 5;
	}
	else if( avg_space < 225.0f && up_dist < 195.0f )
	{
		new_room = ( metal_hits >= 3 ) ? 3 : 5;
	}
	else if( avg_space < 335.0f )
	{
		new_room = 17;
	}
	else if( avg_space < 460.0f )
	{
		new_room = 18;
	}
	else
	{
		new_room = 23;
	}

	if( instant_open || new_room == hloe_sp_room )
	{
		hloe_sp_room = new_room;
		hloe_sp_pending_room = new_room;
		hloe_sp_pending_hits = 0;
	}
	else if( new_room == hloe_sp_pending_room )
	{
		if( ++hloe_sp_pending_hits >= 2 )
		{
			hloe_sp_room = new_room;
			hloe_sp_pending_hits = 0;
		}
	}
	else
	{
		hloe_sp_pending_room = new_room;
		hloe_sp_pending_hits = 1;
	}

	hloe_sp_muffle = new_muffle;
}

static void SX_HloeTightSpaceMuffle( portable_samplepair_t *paint, int count )
{
	static float lp_l = 0.0f, lp_r = 0.0f;
	static float smooth_m = 0.0f;

	if( count <= 0 || cl.local.waterlevel > 2 )
	{
		smooth_m = 0.0f;
		lp_l = lp_r = 0.0f;
		return;
	}

	float target = ( s_hloe_sound_physics.value > 0.01f ) ? hloe_sp_muffle : 0.0f;
	if( target <= 0.001f && smooth_m <= 0.002f )
	{
		smooth_m = 0.0f;
		lp_l = lp_r = 0.0f;
		return;
	}

	float rate = (float)( snd.format.speed > 0 ? snd.format.speed : SOUND_DMA_SPEED );
	float step = 1.0f / ( rate * 0.08f );

	for( int i = 0; i < count; i++ )
	{
		smooth_m += ( target - smooth_m ) * step;
		if( smooth_m <= 0.001f )
			continue;

		float l = (float)paint[i].left;
		float r = (float)paint[i].right;
		float alpha = bound( 0.14f, 0.42f - smooth_m * 0.45f, 0.42f );

		lp_l += alpha * ( l - lp_l );
		lp_r += alpha * ( r - lp_r );

		paint[i].left = CLIP16( (int)( l * ( 1.0f - smooth_m ) + lp_l * smooth_m ));
		paint[i].right = CLIP16( (int)( r * ( 1.0f - smooth_m ) + lp_r * smooth_m ));
	}
}

void SX_RoomFX( portable_samplepair_t *paint, int num_samples )
{
	if( !num_samples )
		return;

	SX_HloeWaterFX( paint, num_samples );

	if( room_off.value )
		return;

	SX_CheckPresets();

	RVB_DoAMod( paint, num_samples );
	RVB_DoReverb( paint, num_samples );
	DLY_DoDelay( paint, num_samples );
	DLY_DoStereoDelay( paint, num_samples );
	SX_HloeTightSpaceMuffle( paint, num_samples );
}

/*
===========
SX_ClearState

(xash dsp interface)
===========
*/
void SX_ClearState( void )
{
	Cvar_DirectSet( &room_type, "0" );
	hloe_sp_room = 0;
	hloe_sp_pending_room = 0;
	hloe_sp_pending_hits = 0;
	hloe_sp_muffle = 0.0f;
	hloe_sp_next_check = 0.0f;
	hloe_dly_prev_r = 0;
	room_typeprev = -1;
	memset( rgsxlp, 0, sizeof( rgsxlp ));
	SX_ReloadRoomFX();
}

static void SX_Profiling_f( void )
{
	portable_samplepair_t	testbuffer[512];
	float			oldroom = room_type.value;
	double			start, end;

	for( int i = 0; i < ARRAYSIZE( testbuffer ); i++ )
	{
		testbuffer[i].left = COM_RandomLong( 0, 3000 );
		testbuffer[i].right = COM_RandomLong( 0, 3000 );
	}

	if( Cmd_Argc() > 1 )
	{
		Cvar_DirectSetValue( &room_type, Q_atof( Cmd_Argv( 1 )));
		SX_ReloadRoomFX();
		SX_CheckPresets(); // we just need idsp_room immediately, for message below
	}

	Con_Printf( "Profiling 10000 calls to DSP. Sample count is 512, room_type is %i\n", idsp_room );

	start = Platform_DoubleTime();
	for( int calls = 10000; calls; calls-- )
	{
		SX_RoomFX( testbuffer, 512 );
	}
	end = Platform_DoubleTime();

	Con_Printf( "----------\nTook %g seconds.\n", end - start );

	if( Cmd_Argc() > 1 )
	{
		Cvar_DirectSetValue( &room_type, oldroom );
		SX_ReloadRoomFX();
		SX_CheckPresets();
	}
}