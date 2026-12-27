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
	CMenuCheckBox reflections;
	CMenuCheckBox waterReflect;
	CMenuCheckBox weaponRefl;
	CMenuCheckBox vmLight;
	CMenuSlider   muzzleLight;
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
	reflections.LinkCvar( "r_hloe_reflections" );
	waterReflect.LinkCvar( "r_hloe_water_reflect" );
	weaponRefl.LinkCvar( "r_hloe_weapon_refl" );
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
	EngFuncs::CvarSetValue( "r_hloe_reflections", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_water_reflect", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_weapon_refl", 1.0f );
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
	reflections.WriteCvar();
	waterReflect.WriteCvar();
	weaponRefl.WriteCvar();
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

	// Left column (9 sliders, aligned rows with right column)
	bloomIntensity.szName = "Bloom (resplandor)";
	bloomIntensity.Setup( 0.0f, 2.5f, 0.05f );
	bloomIntensity.onChanged = CMenuEditable::WriteCvarCb;
	bloomIntensity.SetCoord( 290, 210 );
	bloomIntensity.size.w = 275;

	skyBloom.szName = "Bloom del cielo";
	skyBloom.Setup( 0.0f, 2.0f, 0.05f );
	skyBloom.onChanged = CMenuEditable::WriteCvarCb;
	skyBloom.SetCoord( 290, 267 );
	skyBloom.size.w = 275;

	bloomThreshold.szName = "Umbral Bloom";
	bloomThreshold.Setup( 0.10f, 0.95f, 0.05f );
	bloomThreshold.onChanged = CMenuEditable::WriteCvarCb;
	bloomThreshold.SetCoord( 290, 324 );
	bloomThreshold.size.w = 275;

	tonemap.szName = "Oscuros estilo GTA";
	tonemap.Setup( 0.0f, 1.8f, 0.05f );
	tonemap.onChanged = CMenuEditable::WriteCvarCb;
	tonemap.SetCoord( 290, 381 );
	tonemap.size.w = 275;

	contrast.szName = "Contraste";
	contrast.Setup( 0.60f, 1.50f, 0.05f );
	contrast.onChanged = CMenuEditable::WriteCvarCb;
	contrast.SetCoord( 290, 438 );
	contrast.size.w = 275;

	saturation.szName = "Saturacion (color)";
	saturation.Setup( 0.0f, 1.80f, 0.05f );
	saturation.onChanged = CMenuEditable::WriteCvarCb;
	saturation.SetCoord( 290, 495 );
	saturation.size.w = 275;

	dlightBoost.szName = "Brillo luces dinamicas";
	dlightBoost.Setup( 0.50f, 3.00f, 0.05f );
	dlightBoost.onChanged = CMenuEditable::WriteCvarCb;
	dlightBoost.SetCoord( 290, 552 );
	dlightBoost.size.w = 275;

	motionBlur.szName = "Movimiento camara";
	motionBlur.Setup( 0.0f, 3.0f, 0.1f );
	motionBlur.onChanged = CMenuEditable::WriteCvarCb;
	motionBlur.SetCoord( 290, 609 );
	motionBlur.size.w = 275;

	expBlur.szName = "Blur de explosion";
	expBlur.Setup( 0.0f, 2.0f, 0.05f );
	expBlur.onChanged = CMenuEditable::WriteCvarCb;
	expBlur.SetCoord( 290, 666 );
	expBlur.size.w = 275;

	// Right top: 10 checkboxes in 2 spacious columns (5 rows)
	hloeFx.szName = "HLOE FX";
	hloeFx.onChanged = VoidCb( &CMenuHloeFx::OnHloeFxChanged );
	hloeFx.SetSize( 24, 24 );
	hloeFx.SetCoord( 595, 158 );

	bloomEnable.szName = "Bloom (FPS)";
	bloomEnable.onChanged = CMenuEditable::WriteCvarCb;
	bloomEnable.SetSize( 24, 24 );
	bloomEnable.SetCoord( 595, 187 );

	blurEnable.szName = "Blur cam/exp";
	blurEnable.onChanged = CMenuEditable::WriteCvarCb;
	blurEnable.SetSize( 24, 24 );
	blurEnable.SetCoord( 595, 216 );

	tonemapEnable.szName = "Oscuros GTA";
	tonemapEnable.onChanged = CMenuEditable::WriteCvarCb;
	tonemapEnable.SetSize( 24, 24 );
	tonemapEnable.SetCoord( 595, 245 );

	waterEnable.szName = "Efectos mar";
	waterEnable.onChanged = CMenuEditable::WriteCvarCb;
	waterEnable.SetSize( 24, 24 );
	waterEnable.SetCoord( 595, 274 );

	reflections.szName = "Reflejos pisos";
	reflections.onChanged = CMenuEditable::WriteCvarCb;
	reflections.SetSize( 24, 24 );
	reflections.SetCoord( 595, 303 );

	waterReflect.szName = "Agua HL:S";
	waterReflect.onChanged = CMenuEditable::WriteCvarCb;
	waterReflect.SetSize( 24, 24 );
	waterReflect.SetCoord( 595, 332 );

	vmLight.szName = "Luz armas";
	vmLight.onChanged = CMenuEditable::WriteCvarCb;
	vmLight.SetSize( 24, 24 );
	vmLight.SetCoord( 805, 158 );

	flashlight.szName = "Linterna HL2";
	flashlight.onChanged = CMenuEditable::WriteCvarCb;
	flashlight.SetSize( 24, 24 );
	flashlight.SetCoord( 805, 187 );

	dynamicLights.szName = "Luces dinam.";
	dynamicLights.onChanged = CMenuEditable::WriteCvarCb;
	dynamicLights.SetSize( 24, 24 );
	dynamicLights.SetCoord( 805, 216 );

	shadows.szName = "Sombras suelo";
	shadows.onChanged = CMenuEditable::WriteCvarCb;
	shadows.SetSize( 24, 24 );
	shadows.SetCoord( 805, 245 );

	potatoMode.szName = "Modo Papa";
	potatoMode.onChanged = VoidCb( &CMenuHloeFx::OnPotatoChanged );
	potatoMode.SetSize( 24, 24 );
	potatoMode.SetCoord( 805, 274 );

	weaponRefl.szName = "Reflejo armas";
	weaponRefl.onChanged = CMenuEditable::WriteCvarCb;
	weaponRefl.SetSize( 24, 24 );
	weaponRefl.SetCoord( 805, 303 );

	// Right bottom: 6 sliders aligned row-for-row with left column
	muzzleLight.szName = "Luz al disparar";
	muzzleLight.Setup( 0.0f, 4.0f, 0.1f );
	muzzleLight.onChanged = CMenuEditable::WriteCvarCb;
	muzzleLight.SetCoord( 595, 381 );
	muzzleLight.size.w = 320;

	aimBlur.szName = "Blur recarga/apuntar";
	aimBlur.Setup( 0.0f, 2.0f, 0.05f );
	aimBlur.onChanged = CMenuEditable::WriteCvarCb;
	aimBlur.SetCoord( 595, 438 );
	aimBlur.size.w = 320;

	waterFx.szName = "Fuerza efectos mar";
	waterFx.Setup( 0.0f, 2.0f, 0.05f );
	waterFx.onChanged = CMenuEditable::WriteCvarCb;
	waterFx.SetCoord( 595, 495 );
	waterFx.size.w = 320;

	lightingAmbient.szName = "Luz ambiente mapa";
	lightingAmbient.Setup( 0.0f, 0.60f, 0.05f );
	lightingAmbient.onChanged = CMenuEditable::WriteCvarCb;
	lightingAmbient.SetCoord( 595, 552 );
	lightingAmbient.size.w = 320;

	sceneScale.szName = "Resolucion 3D (FPS)";
	sceneScale.Setup( 0.25f, 1.50f, 0.05f );
	sceneScale.onChanged = CMenuEditable::WriteCvarCb;
	sceneScale.SetCoord( 595, 609 );
	sceneScale.size.w = 320;

	decals.szName = "Marcas (Decals)";
	decals.Setup( 0.0f, 4096.0f, 64.0f );
	decals.onChanged = CMenuEditable::WriteCvarCb;
	decals.SetCoord( 595, 666 );
	decals.size.w = 320;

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
	AddItem( reflections );
	AddItem( waterReflect );
	AddItem( weaponRefl );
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