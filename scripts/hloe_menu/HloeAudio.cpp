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
	CMenuSlider   voiceVol;
	CMenuSlider   sfxVol;
	CMenuCheckBox lerping;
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
	voiceVol.LinkCvar( "s_voice_vol" );
	sfxVol.LinkCvar( "s_sfx_vol" );
	lerping.LinkCvar( "s_lerping" );
}

void CMenuHloeAudio::ResetDefaults( void )
{
	EngFuncs::CvarSetValue( "s_hloe_bass", 0.35f );
	EngFuncs::CvarSetValue( "s_hloe_clarity", 0.30f );
	EngFuncs::CvarSetValue( "s_hloe_stereo", 0.35f );
	EngFuncs::CvarSetValue( "s_hloe_echo", 1.0f );
	EngFuncs::CvarSetValue( "s_hloe_water_fx", 1.0f );
	EngFuncs::CvarSetValue( "s_hloe_tinnitus", 1.0f );
	EngFuncs::CvarSetValue( "s_ambient_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_voice_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_sfx_vol", 1.0f );
	EngFuncs::CvarSetValue( "s_lerping", 1.0f );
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
	voiceVol.WriteCvar();
	sfxVol.WriteCvar();
	lerping.WriteCvar();

	CMenuFramework::SaveAndPopMenu();
}

void CMenuHloeAudio::_Init( void )
{
	banner.SetPicture( ART_BANNER );

	bassBoost.szName = "Graves (Bom bom)";
	bassBoost.Setup( 0.0f, 2.0f, 0.05f );
	bassBoost.onChanged = CMenuEditable::WriteCvarCb;
	bassBoost.SetCoord( 320, 240 );
	bassBoost.size.w = 295;

	clarity.szName = "Nitidez (Agudos)";
	clarity.Setup( 0.0f, 2.0f, 0.05f );
	clarity.onChanged = CMenuEditable::WriteCvarCb;
	clarity.SetCoord( 320, 310 );
	clarity.size.w = 295;

	stereoWidth.szName = "Estereo amplio";
	stereoWidth.Setup( 0.0f, 2.0f, 0.05f );
	stereoWidth.onChanged = CMenuEditable::WriteCvarCb;
	stereoWidth.SetCoord( 320, 380 );
	stereoWidth.size.w = 295;

	echoFx.szName = "Eco mejorado";
	echoFx.Setup( 0.0f, 2.0f, 0.05f );
	echoFx.onChanged = CMenuEditable::WriteCvarCb;
	echoFx.SetCoord( 320, 450 );
	echoFx.size.w = 295;

	waterAudio.szName = "Audio bajo el mar";
	waterAudio.Setup( 0.0f, 2.0f, 0.05f );
	waterAudio.onChanged = CMenuEditable::WriteCvarCb;
	waterAudio.SetCoord( 320, 520 );
	waterAudio.size.w = 295;

	tinnitus.szName = "Pitido explosion HL2";
	tinnitus.Setup( 0.0f, 2.0f, 0.05f );
	tinnitus.onChanged = CMenuEditable::WriteCvarCb;
	tinnitus.SetCoord( 320, 590 );
	tinnitus.size.w = 295;

	ambientVol.szName = "Vol. Ambiente";
	ambientVol.Setup( 0.0f, 2.0f, 0.05f );
	ambientVol.onChanged = CMenuEditable::WriteCvarCb;
	ambientVol.SetCoord( 670, 240 );
	ambientVol.size.w = 295;

	voiceVol.szName = "Vol. Voces";
	voiceVol.Setup( 0.0f, 2.0f, 0.05f );
	voiceVol.onChanged = CMenuEditable::WriteCvarCb;
	voiceVol.SetCoord( 670, 310 );
	voiceVol.size.w = 295;

	sfxVol.szName = "Vol. Efectos (SFX)";
	sfxVol.Setup( 0.0f, 2.0f, 0.05f );
	sfxVol.onChanged = CMenuEditable::WriteCvarCb;
	sfxVol.SetCoord( 670, 380 );
	sfxVol.size.w = 295;

	lerping.szName = "Nitidez WAV (Interpolacion)";
	lerping.onChanged = CMenuEditable::WriteCvarCb;
	lerping.SetCoord( 670, 455 );

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuHloeAudio::SaveAndPopMenu ));
	AddButton( "Restaurar", "Volver a los valores recomendados de Audio HLOE.", PC_USE_DEFAULTS, VoidCb( &CMenuHloeAudio::ResetDefaults ));
	AddItem( bassBoost );
	AddItem( clarity );
	AddItem( stereoWidth );
	AddItem( echoFx );
	AddItem( waterAudio );
	AddItem( tinnitus );
	AddItem( ambientVol );
	AddItem( voiceVol );
	AddItem( sfxVol );
	AddItem( lerping );
}

void CMenuHloeAudio::_VidInit( void )
{
	GetConfig();
}

ADD_MENU( menu_hloeaudio, CMenuHloeAudio, UI_HloeAudio_Menu );
