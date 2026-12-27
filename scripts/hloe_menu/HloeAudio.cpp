#include "Framework.h"
#include "Slider.h"
#include "Bitmap.h"
#include "PicButton.h"
#include "CheckBox.h"

#define ART_BANNER "gfx/shell/head_hloeaudio"

class CMenuHloeAudio : public CMenuFramework
{
public:
	typedef CMenuFramework BaseClass;
	CMenuHloeAudio() : CMenuFramework( "CMenuHloeAudio" ) { }

private:
	void _Init() override;
	void _VidInit() override;
	void GetConfig();
	void ResetDefaults();
	void SaveAndPopMenu() override;

	CMenuSlider   bassBoost;
	CMenuSlider   clarity;
	CMenuSlider   stereoWidth;
	CMenuSlider   echoFx;
	CMenuSlider   waterAudio;
	CMenuSlider   tinnitus;
	CMenuSlider   ambientVol;
	CMenuSlider   stepsVol;
	CMenuSlider   weaponsVol;
	CMenuSlider   screamsVol;
	CMenuSlider   npcVol;
	CMenuSlider   voiceVol;
	CMenuSlider   sfxVol;
	CMenuCheckBox lerping;
	CMenuCheckBox soundPhysics;
};

void CMenuHloeAudio::GetConfig( void )
{
	bassBoost.LinkCvar( "s_hloe_bass" );
	clarity.LinkCvar( "s_hloe_clarity" );
	stereoWidth.LinkCvar( "s_hloe_stereo" );
	echoFx.LinkCvar( "s_hloe_echo" );
	waterAudio.LinkCvar( "s_hloe_water_fx" );
	tinnitus.LinkCvar( "s_hloe_tinnitus" );
	ambientVol.LinkCvar( "s_ambient_vol" );
	stepsVol.LinkCvar( "s_steps_vol" );
	weaponsVol.LinkCvar( "s_weapons_vol" );
	screamsVol.LinkCvar( "s_screams_vol" );
	npcVol.LinkCvar( "s_npc_vol" );
	voiceVol.LinkCvar( "s_voice_vol" );
	sfxVol.LinkCvar( "s_sfx_vol" );
	lerping.LinkCvar( "s_lerping" );
	soundPhysics.LinkCvar( "s_hloe_sound_physics" );
}

void CMenuHloeAudio::ResetDefaults( void )
{
	EngFuncs::CvarSetValue( "s_hloe_bass", 0.65f );
	EngFuncs::CvarSetValue( "s_hloe_clarity", 0.35f );
	EngFuncs::CvarSetValue( "s_hloe_stereo", 0.65f );
	EngFuncs::CvarSetValue( "s_hloe_echo", 1.0f );
	EngFuncs::CvarSetValue( "s_hloe_water_fx", 1.0f );
	EngFuncs::CvarSetValue( "s_hloe_tinnitus", 1.0f );
	EngFuncs::CvarSetValue( "s_ambient_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_steps_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_weapons_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_screams_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_npc_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_voice_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_sfx_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_lerping", 1.0f );
	EngFuncs::CvarSetValue( "s_hloe_sound_physics", 1.0f );
	GetConfig();
}

void CMenuHloeAudio::SaveAndPopMenu( void )
{
	bassBoost.WriteCvar();
	clarity.WriteCvar();
	stereoWidth.WriteCvar();
	echoFx.WriteCvar();
	waterAudio.WriteCvar();
	tinnitus.WriteCvar();
	ambientVol.WriteCvar();
	stepsVol.WriteCvar();
	weaponsVol.WriteCvar();
	screamsVol.WriteCvar();
	npcVol.WriteCvar();
	voiceVol.WriteCvar();
	sfxVol.WriteCvar();
	lerping.WriteCvar();
	soundPhysics.WriteCvar();

	CMenuFramework::SaveAndPopMenu();
}

void CMenuHloeAudio::_Init( void )
{
	banner.SetPicture( ART_BANNER );

	// Left column: Master EQ, Stereo, Echo, Water & Concussion
	bassBoost.szName = "Graves (Bom Bom)";
	bassBoost.Setup( 0.0f, 1.5f, 0.05f );
	bassBoost.onChanged = CMenuEditable::WriteCvarCb;
	bassBoost.SetCoord( 310, 225 );
	bassBoost.size.w = 295;

	clarity.szName = "Nitidez / Agudos";
	clarity.Setup( 0.0f, 1.5f, 0.05f );
	clarity.onChanged = CMenuEditable::WriteCvarCb;
	clarity.SetCoord( 310, 290 );
	clarity.size.w = 295;

	stereoWidth.szName = "Amplitud Estereo";
	stereoWidth.Setup( 0.0f, 1.5f, 0.05f );
	stereoWidth.onChanged = CMenuEditable::WriteCvarCb;
	stereoWidth.SetCoord( 310, 355 );
	stereoWidth.size.w = 295;

	echoFx.szName = "Eco / Reverb Estereo";
	echoFx.Setup( 0.0f, 2.0f, 0.05f );
	echoFx.onChanged = CMenuEditable::WriteCvarCb;
	echoFx.SetCoord( 310, 420 );
	echoFx.size.w = 295;

	waterAudio.szName = "Audio en el mar";
	waterAudio.Setup( 0.0f, 2.0f, 0.05f );
	waterAudio.onChanged = CMenuEditable::WriteCvarCb;
	waterAudio.SetCoord( 310, 485 );
	waterAudio.size.w = 295;

	tinnitus.szName = "Pitido Explosiones (HL2)";
	tinnitus.Setup( 0.0f, 2.0f, 0.05f );
	tinnitus.onChanged = CMenuEditable::WriteCvarCb;
	tinnitus.SetCoord( 310, 550 );
	tinnitus.size.w = 295;

	lerping.szName = "Nitidez WAV (Interpolacion)";
	lerping.onChanged = CMenuEditable::WriteCvarCb;
	lerping.SetSize( 28, 28 );
	lerping.SetCoord( 310, 602 );

	soundPhysics.szName = "Sound Physics (Experimental)";
	soundPhysics.onChanged = CMenuEditable::WriteCvarCb;
	soundPhysics.SetSize( 28, 28 );
	soundPhysics.SetCoord( 310, 640 );

	// Right column: Independent Sound Category Volumes
	ambientVol.szName = "Vol. Ambiente";
	ambientVol.Setup( 0.0f, 2.0f, 0.05f );
	ambientVol.onChanged = CMenuEditable::WriteCvarCb;
	ambientVol.SetCoord( 655, 220 );
	ambientVol.size.w = 295;

	stepsVol.szName = "Vol. Pasos";
	stepsVol.Setup( 0.0f, 2.0f, 0.05f );
	stepsVol.onChanged = CMenuEditable::WriteCvarCb;
	stepsVol.SetCoord( 655, 285 );
	stepsVol.size.w = 295;

	weaponsVol.szName = "Vol. Disparos / Armas";
	weaponsVol.Setup( 0.0f, 2.0f, 0.05f );
	weaponsVol.onChanged = CMenuEditable::WriteCvarCb;
	weaponsVol.SetCoord( 655, 350 );
	weaponsVol.size.w = 295;

	screamsVol.szName = "Vol. Gritos / Dolor";
	screamsVol.Setup( 0.0f, 2.0f, 0.05f );
	screamsVol.onChanged = CMenuEditable::WriteCvarCb;
	screamsVol.SetCoord( 655, 415 );
	screamsVol.size.w = 295;

	npcVol.szName = "Vol. NPC / Monstruos";
	npcVol.Setup( 0.0f, 2.0f, 0.05f );
	npcVol.onChanged = CMenuEditable::WriteCvarCb;
	npcVol.SetCoord( 655, 480 );
	npcVol.size.w = 295;

	voiceVol.szName = "Vol. Voces / Dialogos";
	voiceVol.Setup( 0.0f, 2.0f, 0.05f );
	voiceVol.onChanged = CMenuEditable::WriteCvarCb;
	voiceVol.SetCoord( 655, 545 );
	voiceVol.size.w = 295;

	sfxVol.szName = "Vol. Otros SFX";
	sfxVol.Setup( 0.0f, 2.0f, 0.05f );
	sfxVol.onChanged = CMenuEditable::WriteCvarCb;
	sfxVol.SetCoord( 655, 610 );
	sfxVol.size.w = 295;

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuHloeAudio::SaveAndPopMenu ));
	AddButton( "Restaurar", "Volver a los valores recomendados de Audio HLOE.", PC_USE_DEFAULTS, VoidCb( &CMenuHloeAudio::ResetDefaults ));
	AddItem( bassBoost );
	AddItem( clarity );
	AddItem( stereoWidth );
	AddItem( echoFx );
	AddItem( waterAudio );
	AddItem( tinnitus );
	AddItem( lerping );
	AddItem( soundPhysics );
	AddItem( ambientVol );
	AddItem( stepsVol );
	AddItem( weaponsVol );
	AddItem( screamsVol );
	AddItem( npcVol );
	AddItem( voiceVol );
	AddItem( sfxVol );
}

void CMenuHloeAudio::_VidInit( void )
{
	GetConfig();
}

ADD_MENU( menu_hloeaudio, CMenuHloeAudio, UI_HloeAudio_Menu );