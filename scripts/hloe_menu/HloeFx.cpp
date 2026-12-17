#include "Framework.h"
#include "Slider.h"
#include "Bitmap.h"
#include "PicButton.h"
#include "CheckBox.h"

#define ART_BANNER "gfx/shell/head_hloefx"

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
	CMenuSlider   skyBloom;
	CMenuSlider   bloomThreshold;
	CMenuSlider   tonemap;
	CMenuSlider   contrast;
	CMenuSlider   saturation;
	CMenuSlider   dlightBoost;
	CMenuSlider   motionBlur;
	CMenuSlider   expBlur;
	CMenuSlider   aimBlur;

	CMenuCheckBox hloeFx;
	CMenuCheckBox bloomEnable;
	CMenuCheckBox blurEnable;
	CMenuCheckBox tonemapEnable;
	CMenuCheckBox waterEnable;
	CMenuCheckBox vmLight;
	CMenuCheckBox muzzleLight;
	CMenuCheckBox flashlight;
	CMenuCheckBox dynamicLights;
	CMenuCheckBox shadows;
	CMenuCheckBox potatoMode;

	CMenuSlider   waterFx;
	CMenuSlider   lightingAmbient;
	CMenuSlider   sceneScale;
	CMenuSlider   decals;
};

void CMenuHloeFx::GetConfig( void )
{
	bloomIntensity.LinkCvar( "r_hloe_bloom" );
	skyBloom.LinkCvar( "r_hloe_sky_bloom" );
	bloomThreshold.LinkCvar( "r_hloe_bloom_threshold" );
	tonemap.LinkCvar( "r_hloe_tonemap" );
	contrast.LinkCvar( "r_hloe_contrast" );
	saturation.LinkCvar( "r_hloe_saturation" );
	dlightBoost.LinkCvar( "r_hloe_dlight_boost" );
	motionBlur.LinkCvar( "r_hloe_blur" );
	expBlur.LinkCvar( "r_hloe_exp_blur" );
	aimBlur.LinkCvar( "r_hloe_aim_blur" );

	waterFx.LinkCvar( "r_hloe_water" );
	lightingAmbient.LinkCvar( "r_lighting_ambient" );
	sceneScale.LinkCvar( "r_scene_scale" );
	decals.LinkCvar( "r_decals" );

	hloeFx.LinkCvar( "r_hloe_fx" );
	bloomEnable.LinkCvar( "r_hloe_bloom_enable" );
	blurEnable.LinkCvar( "r_hloe_blur_enable" );
	tonemapEnable.LinkCvar( "r_hloe_tonemap_enable" );
	waterEnable.LinkCvar( "r_hloe_water_enable" );
	vmLight.LinkCvar( "r_hloe_vm_light" );
	muzzleLight.LinkCvar( "cl_hloe_muzzle_light" );
	flashlight.LinkCvar( "r_hloe_flashlight" );
	dynamicLights.LinkCvar( "r_dynamic" );
	shadows.LinkCvar( "r_shadows" );
	potatoMode.LinkCvar( "r_potato" );
}

void CMenuHloeFx::OnPotatoChanged( void )
{
	potatoMode.WriteCvar();
	EngFuncs::CvarSetValue( "r_hloe_fx", potatoMode.bChecked ? 0.0f : 1.0f );
	EngFuncs::CvarSetValue( "r_dynamic", potatoMode.bChecked ? 0.0f : 1.0f );
	if( potatoMode.bChecked )
		EngFuncs::CvarSetValue( "r_shadows", 0.0f );
	EngFuncs::CvarSetValue( "r_decals", potatoMode.bChecked ? 32.0f : 4096.0f );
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
	EngFuncs::CvarSetValue( "r_hloe_bloom_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_blur_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_tonemap_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_water_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_vm_light", 1.0f );
	EngFuncs::CvarSetValue( "cl_hloe_muzzle_light", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_flashlight", 1.0f );
	EngFuncs::CvarSetValue( "r_dynamic", 1.0f );
	EngFuncs::CvarSetValue( "r_shadows", 1.0f );
	EngFuncs::CvarSetValue( "r_scene_scale", 1.0f );
	EngFuncs::CvarSetValue( "r_decals", 4096.0f );
	EngFuncs::CvarSetValue( "r_lighting_ambient", 0.3f );
	EngFuncs::CvarSetValue( "r_hloe_bloom", 0.75f );
	EngFuncs::CvarSetValue( "r_hloe_sky_bloom", 0.85f );
	EngFuncs::CvarSetValue( "r_hloe_bloom_threshold", 0.72f );
	EngFuncs::CvarSetValue( "r_hloe_tonemap", 0.85f );
	EngFuncs::CvarSetValue( "r_hloe_dlight_boost", 1.35f );
	EngFuncs::CvarSetValue( "r_hloe_blur", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_exp_blur", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_aim_blur", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_water", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_contrast", 1.08f );
	EngFuncs::CvarSetValue( "r_hloe_saturation", 1.12f );
	GetConfig();
}

void CMenuHloeFx::SaveAndPopMenu( void )
{
	bloomIntensity.WriteCvar();
	skyBloom.WriteCvar();
	bloomThreshold.WriteCvar();
	tonemap.WriteCvar();
	contrast.WriteCvar();
	saturation.WriteCvar();
	dlightBoost.WriteCvar();
	motionBlur.WriteCvar();
	expBlur.WriteCvar();
	aimBlur.WriteCvar();
	waterFx.WriteCvar();
	lightingAmbient.WriteCvar();
	sceneScale.WriteCvar();
	decals.WriteCvar();
	hloeFx.WriteCvar();
	bloomEnable.WriteCvar();
	blurEnable.WriteCvar();
	tonemapEnable.WriteCvar();
	waterEnable.WriteCvar();
	vmLight.WriteCvar();
	muzzleLight.WriteCvar();
	flashlight.WriteCvar();
	dynamicLights.WriteCvar();
	shadows.WriteCvar();
	potatoMode.WriteCvar();

	CMenuFramework::SaveAndPopMenu();
}

void CMenuHloeFx::_Init( void )
{
	banner.SetPicture( ART_BANNER );

	// Left column (Visual PostFX sliders)
	bloomIntensity.szName = "Bloom (resplandor)";
	bloomIntensity.Setup( 0.0f, 2.5f, 0.05f );
	bloomIntensity.onChanged = CMenuEditable::WriteCvarCb;
	bloomIntensity.SetCoord( 310, 215 );
	bloomIntensity.size.w = 295;

	skyBloom.szName = "Bloom del cielo";
	skyBloom.Setup( 0.0f, 2.0f, 0.05f );
	skyBloom.onChanged = CMenuEditable::WriteCvarCb;
	skyBloom.SetCoord( 310, 267 );
	skyBloom.size.w = 295;

	bloomThreshold.szName = "Umbral Bloom";
	bloomThreshold.Setup( 0.10f, 0.95f, 0.05f );
	bloomThreshold.onChanged = CMenuEditable::WriteCvarCb;
	bloomThreshold.SetCoord( 310, 319 );
	bloomThreshold.size.w = 295;

	tonemap.szName = "Oscuros estilo GTA";
	tonemap.Setup( 0.0f, 1.8f, 0.05f );
	tonemap.onChanged = CMenuEditable::WriteCvarCb;
	tonemap.SetCoord( 310, 371 );
	tonemap.size.w = 295;

	contrast.szName = "Contraste";
	contrast.Setup( 0.60f, 1.50f, 0.05f );
	contrast.onChanged = CMenuEditable::WriteCvarCb;
	contrast.SetCoord( 310, 423 );
	contrast.size.w = 295;

	saturation.szName = "Saturacion (color)";
	saturation.Setup( 0.0f, 1.80f, 0.05f );
	saturation.onChanged = CMenuEditable::WriteCvarCb;
	saturation.SetCoord( 310, 475 );
	saturation.size.w = 295;

	dlightBoost.szName = "Brillo luces dinamicas";
	dlightBoost.Setup( 0.50f, 3.00f, 0.05f );
	dlightBoost.onChanged = CMenuEditable::WriteCvarCb;
	dlightBoost.SetCoord( 310, 527 );
	dlightBoost.size.w = 295;

	motionBlur.szName = "Movimiento camara";
	motionBlur.Setup( 0.0f, 3.0f, 0.1f );
	motionBlur.onChanged = CMenuEditable::WriteCvarCb;
	motionBlur.SetCoord( 310, 579 );
	motionBlur.size.w = 295;

	expBlur.szName = "Blur de explosion";
	expBlur.Setup( 0.0f, 2.0f, 0.05f );
	expBlur.onChanged = CMenuEditable::WriteCvarCb;
	expBlur.SetCoord( 310, 631 );
	expBlur.size.w = 295;

	aimBlur.szName = "Blur recarga/apuntar";
	aimBlur.Setup( 0.0f, 2.0f, 0.05f );
	aimBlur.onChanged = CMenuEditable::WriteCvarCb;
	aimBlur.SetCoord( 310, 683 );
	aimBlur.size.w = 295;

	// Right column (Quick checkboxes + World/Water/Performance sliders)
	hloeFx.szName = "Activar HLOE FX";
	hloeFx.onChanged = VoidCb( &CMenuHloeFx::OnHloeFxChanged );
	hloeFx.SetCoord( 655, 185 );

	bloomEnable.szName = "Bloom (consume FPS)";
	bloomEnable.onChanged = CMenuEditable::WriteCvarCb;
	bloomEnable.SetCoord( 655, 214 );

	blurEnable.szName = "Blur camara/exp";
	blurEnable.onChanged = CMenuEditable::WriteCvarCb;
	blurEnable.SetCoord( 655, 243 );

	tonemapEnable.szName = "Oscuros estilo GTA";
	tonemapEnable.onChanged = CMenuEditable::WriteCvarCb;
	tonemapEnable.SetCoord( 655, 272 );

	waterEnable.szName = "Efectos en el mar";
	waterEnable.onChanged = CMenuEditable::WriteCvarCb;
	waterEnable.SetCoord( 655, 301 );

	vmLight.szName = "Luz brazos y arma";
	vmLight.onChanged = CMenuEditable::WriteCvarCb;
	vmLight.SetCoord( 655, 330 );

	muzzleLight.szName = "Luz al disparar";
	muzzleLight.onChanged = CMenuEditable::WriteCvarCb;
	muzzleLight.SetCoord( 655, 359 );

	flashlight.szName = "Linterna HL2";
	flashlight.onChanged = CMenuEditable::WriteCvarCb;
	flashlight.SetCoord( 655, 388 );

	dynamicLights.szName = "Luces dinamicas";
	dynamicLights.onChanged = CMenuEditable::WriteCvarCb;
	dynamicLights.SetCoord( 655, 417 );

	shadows.szName = "Sombras suelo";
	shadows.onChanged = CMenuEditable::WriteCvarCb;
	shadows.SetCoord( 655, 446 );

	potatoMode.szName = "Modo Papa (Max FPS)";
	potatoMode.onChanged = VoidCb( &CMenuHloeFx::OnPotatoChanged );
	potatoMode.SetCoord( 655, 475 );

	waterFx.szName = "Fuerza efectos mar";
	waterFx.Setup( 0.0f, 2.0f, 0.05f );
	waterFx.onChanged = CMenuEditable::WriteCvarCb;
	waterFx.SetCoord( 655, 520 );
	waterFx.size.w = 295;

	lightingAmbient.szName = "Luz ambiente mapa";
	lightingAmbient.Setup( 0.0f, 0.60f, 0.05f );
	lightingAmbient.onChanged = CMenuEditable::WriteCvarCb;
	lightingAmbient.SetCoord( 655, 575 );
	lightingAmbient.size.w = 295;

	sceneScale.szName = "Resolucion 3D (FPS)";
	sceneScale.Setup( 0.25f, 1.50f, 0.05f );
	sceneScale.onChanged = CMenuEditable::WriteCvarCb;
	sceneScale.SetCoord( 655, 630 );
	sceneScale.size.w = 295;

	decals.szName = "Marcas (Decals)";
	decals.Setup( 0.0f, 4096.0f, 64.0f );
	decals.onChanged = CMenuEditable::WriteCvarCb;
	decals.SetCoord( 655, 685 );
	decals.size.w = 295;

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuHloeFx::SaveAndPopMenu ));
	AddButton( "Restaurar", "Volver a los valores recomendados de HLOE FX.", PC_USE_DEFAULTS, VoidCb( &CMenuHloeFx::ResetDefaults ));
	AddItem( bloomIntensity );
	AddItem( skyBloom );
	AddItem( bloomThreshold );
	AddItem( tonemap );
	AddItem( contrast );
	AddItem( saturation );
	AddItem( dlightBoost );
	AddItem( motionBlur );
	AddItem( expBlur );
	AddItem( aimBlur );
	AddItem( hloeFx );
	AddItem( bloomEnable );
	AddItem( blurEnable );
	AddItem( tonemapEnable );
	AddItem( waterEnable );
	AddItem( vmLight );
	AddItem( muzzleLight );
	AddItem( flashlight );
	AddItem( dynamicLights );
	AddItem( shadows );
	AddItem( potatoMode );
	AddItem( waterFx );
	AddItem( lightingAmbient );
	AddItem( sceneScale );
	AddItem( decals );
}

void CMenuHloeFx::_VidInit( void )
{
	GetConfig();
}

ADD_MENU( menu_hloefx, CMenuHloeFx, UI_HloeFx_Menu );