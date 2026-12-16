#include "Framework.h"
#include "Slider.h"
#include "Bitmap.h"
#include "PicButton.h"
#include "CheckBox.h"

#define ART_BANNER "gfx/shell/head_vidoptions"

class CMenuHloeFx : public CMenuFramework
{
public:
	typedef CMenuFramework BaseClass;
	CMenuHloeFx() : CMenuFramework( "CMenuHloeFx" ) { }

private:
	void _Init() override;
	void _VidInit() override;
	void GetConfig();
	void OnPotatoChanged();
	void OnHloeFxChanged();
	void ResetDefaults();
	void SaveAndPopMenu() override;

	CMenuSlider   bloomIntensity;
	CMenuSlider   bloomThreshold;
	CMenuSlider   dlightBoost;
	CMenuSlider   motionBlur;
	CMenuSlider   contrast;
	CMenuSlider   saturation;

	CMenuCheckBox hloeFx;
	CMenuCheckBox flashlight;
	CMenuCheckBox potatoMode;
};

void CMenuHloeFx::GetConfig( void )
{
	bloomIntensity.LinkCvar( "r_hloe_bloom" );
	bloomThreshold.LinkCvar( "r_hloe_bloom_threshold" );
	dlightBoost.LinkCvar( "r_hloe_dlight_boost" );
	motionBlur.LinkCvar( "r_hloe_blur" );
	contrast.LinkCvar( "r_hloe_contrast" );
	saturation.LinkCvar( "r_hloe_saturation" );

	hloeFx.LinkCvar( "r_hloe_fx" );
	flashlight.LinkCvar( "r_hloe_flashlight" );
	potatoMode.LinkCvar( "r_potato" );
}

void CMenuHloeFx::OnPotatoChanged( void )
{
	potatoMode.WriteCvar();
	EngFuncs::CvarSetValue( "r_hloe_fx", potatoMode.bChecked ? 0.0f : 1.0f );
	GetConfig();
}

void CMenuHloeFx::OnHloeFxChanged( void )
{
	hloeFx.WriteCvar();
	if( hloeFx.bChecked && potatoMode.bChecked )
	{
		EngFuncs::CvarSetValue( "r_potato", 0.0f );
		GetConfig();
	}
}

void CMenuHloeFx::ResetDefaults( void )
{
	EngFuncs::CvarSetValue( "r_potato", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_fx", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_flashlight", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_bloom", 0.75f );
	EngFuncs::CvarSetValue( "r_hloe_bloom_threshold", 0.72f );
	EngFuncs::CvarSetValue( "r_hloe_dlight_boost", 1.35f );
	EngFuncs::CvarSetValue( "r_hloe_blur", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_contrast", 1.08f );
	EngFuncs::CvarSetValue( "r_hloe_saturation", 1.12f );
	GetConfig();
}

void CMenuHloeFx::SaveAndPopMenu( void )
{
	bloomIntensity.WriteCvar();
	bloomThreshold.WriteCvar();
	dlightBoost.WriteCvar();
	motionBlur.WriteCvar();
	contrast.WriteCvar();
	saturation.WriteCvar();
	hloeFx.WriteCvar();
	flashlight.WriteCvar();
	potatoMode.WriteCvar();

	CMenuFramework::SaveAndPopMenu();
}

void CMenuHloeFx::_Init( void )
{
	banner.SetPicture( ART_BANNER );

	bloomIntensity.szName = "Bloom (resplandor)";
	bloomIntensity.Setup( 0.0f, 2.5f, 0.05f );
	bloomIntensity.onChanged = CMenuEditable::WriteCvarCb;
	bloomIntensity.SetCoord( 320, 270 );
	bloomIntensity.size.w = 300;

	bloomThreshold.szName = "Umbral Bloom";
	bloomThreshold.Setup( 0.1f, 0.95f, 0.02f );
	bloomThreshold.onChanged = CMenuEditable::WriteCvarCb;
	bloomThreshold.SetCoord( 320, 335 );
	bloomThreshold.size.w = 300;

	dlightBoost.szName = "Brillo luces dinamicas";
	dlightBoost.Setup( 0.5f, 3.0f, 0.05f );
	dlightBoost.onChanged = CMenuEditable::WriteCvarCb;
	dlightBoost.SetCoord( 320, 400 );
	dlightBoost.size.w = 300;

	motionBlur.szName = "Movimiento camara";
	motionBlur.Setup( 0.0f, 3.0f, 0.1f );
	motionBlur.onChanged = CMenuEditable::WriteCvarCb;
	motionBlur.SetCoord( 320, 465 );
	motionBlur.size.w = 300;

	contrast.szName = "Contraste";
	contrast.Setup( 0.6f, 1.5f, 0.02f );
	contrast.onChanged = CMenuEditable::WriteCvarCb;
	contrast.SetCoord( 320, 530 );
	contrast.size.w = 300;

	saturation.szName = "Saturacion (color)";
	saturation.Setup( 0.0f, 1.8f, 0.02f );
	saturation.onChanged = CMenuEditable::WriteCvarCb;
	saturation.SetCoord( 320, 595 );
	saturation.size.w = 300;

	hloeFx.szName = "Activar HLOE FX";
	hloeFx.onChanged = VoidCb( &CMenuHloeFx::OnHloeFxChanged );
	hloeFx.SetCoord( 680, 280 );

	flashlight.szName = "Linterna HL2";
	flashlight.onChanged = CMenuEditable::WriteCvarCb;
	flashlight.SetCoord( 680, 340 );

	potatoMode.szName = "Modo Papa (Max FPS)";
	potatoMode.onChanged = VoidCb( &CMenuHloeFx::OnPotatoChanged );
	potatoMode.SetCoord( 680, 400 );

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuHloeFx::SaveAndPopMenu ));
	AddButton( "Restaurar", "Volver a los valores recomendados de HLOE FX.", PC_USE_DEFAULTS, VoidCb( &CMenuHloeFx::ResetDefaults ));
	AddItem( bloomIntensity );
	AddItem( bloomThreshold );
	AddItem( dlightBoost );
	AddItem( motionBlur );
	AddItem( contrast );
	AddItem( saturation );
	AddItem( hloeFx );
	AddItem( flashlight );
	AddItem( potatoMode );
}

void CMenuHloeFx::_VidInit( void )
{
	GetConfig();
}

ADD_MENU( menu_hloefx, CMenuHloeFx, UI_HloeFx_Menu );
