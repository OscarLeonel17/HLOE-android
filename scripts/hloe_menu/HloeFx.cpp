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
	void OnBloom18Changed();
	void OnBloom116Changed();
	void ResetDefaults();
	void SaveAndPopMenu() override;

	CMenuSlider   bloomIntensity;
	CMenuSlider   skyBloom;
	CMenuSlider   bloomThreshold;
	CMenuSlider   tonemap;
	CMenuSlider   contrast;
	CMenuSlider   saturation;
	CMenuSlider   motionBlur;
	CMenuSlider   expBlur;
	CMenuSlider   aimBlur;

	CMenuCheckBox hloeFx;
	CMenuCheckBox bloomEnable;
	CMenuCheckBox bloomLow;
	CMenuCheckBox blurEnable;
	CMenuCheckBox tonemapEnable;
	CMenuCheckBox colorEnable;
	CMenuCheckBox waterEnable;
	CMenuCheckBox reflections;
	CMenuCheckBox waterReflect;
	CMenuCheckBox vignette;
	CMenuCheckBox fisheye;
	CMenuCheckBox vmLight;
	CMenuSlider   muzzleLight;
	CMenuCheckBox flashlight;
	CMenuCheckBox dynamicLights;
	CMenuCheckBox shadows;
	CMenuCheckBox potatoMode;

	CMenuSlider   waterFx;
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
	motionBlur.LinkCvar( "r_hloe_blur" );
	expBlur.LinkCvar( "r_hloe_exp_blur" );
	aimBlur.LinkCvar( "r_hloe_aim_blur" );
	waterFx.LinkCvar( "r_hloe_water" );
	sceneScale.LinkCvar( "r_scene_scale" );
	decals.LinkCvar( "r_decals" );

	hloeFx.LinkCvar( "r_hloe_fx" );
	bloomEnable.LinkCvar( "r_hloe_bloom_enable" );
	bloomLow.LinkCvar( "r_hloe_bloom_low" );
	blurEnable.LinkCvar( "r_hloe_blur_enable" );
	tonemapEnable.LinkCvar( "r_hloe_tonemap_enable" );
	colorEnable.LinkCvar( "r_hloe_color_enable" );
	waterEnable.LinkCvar( "r_hloe_water_enable" );
	reflections.LinkCvar( "r_hloe_reflections" );
	waterReflect.LinkCvar( "r_hloe_water_reflect" );
	vignette.LinkCvar( "r_hloe_vignette" );
	fisheye.LinkCvar( "r_hloe_fisheye" );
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
	{
		EngFuncs::CvarSetValue( "r_shadows", 0.0f );
		EngFuncs::CvarSetValue( "r_hloe_contrast", 1.0f );
		EngFuncs::CvarSetValue( "r_hloe_saturation", 1.0f );
	}
	else
	{
		EngFuncs::CvarSetValue( "r_hloe_contrast", 1.08f );
		EngFuncs::CvarSetValue( "r_hloe_saturation", 1.12f );
	}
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

void CMenuHloeFx::OnBloom18Changed( void )
{
	bloomEnable.WriteCvar();
	if( bloomEnable.bChecked )
	{
		EngFuncs::CvarSetValue( "r_hloe_bloom_low", 0.0f );
		GetConfig();
	}
}

void CMenuHloeFx::OnBloom116Changed( void )
{
	bloomLow.WriteCvar();
	if( bloomLow.bChecked )
	{
		EngFuncs::CvarSetValue( "r_hloe_bloom_enable", 0.0f );
		GetConfig();
	}
}

void CMenuHloeFx::ResetDefaults( void )
{
	EngFuncs::CvarSetValue( "r_potato", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_fx", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_bloom_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_bloom_low", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_blur_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_tonemap_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_color_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_water_enable", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_reflections", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_water_reflect", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_vignette", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_fisheye", 0.0f );
	EngFuncs::CvarSetValue( "r_hloe_vm_light", 1.0f );
	EngFuncs::CvarSetValue( "cl_hloe_muzzle_light", 1.0f );
	EngFuncs::CvarSetValue( "r_hloe_flashlight", 1.0f );
	EngFuncs::CvarSetValue( "r_dynamic", 1.0f );
	EngFuncs::CvarSetValue( "r_shadows", 1.0f );
	EngFuncs::CvarSetValue( "r_scene_scale", 1.0f );
	EngFuncs::CvarSetValue( "r_decals", 4096.0f );
	EngFuncs::CvarSetValue( "r_hloe_bloom", 0.75f );
	EngFuncs::CvarSetValue( "r_hloe_sky_bloom", 0.85f );
	EngFuncs::CvarSetValue( "r_hloe_bloom_threshold", 0.72f );
	EngFuncs::CvarSetValue( "r_hloe_tonemap", 0.85f );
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
	motionBlur.WriteCvar();
	expBlur.WriteCvar();
	aimBlur.WriteCvar();
	waterFx.WriteCvar();
	sceneScale.WriteCvar();
	decals.WriteCvar();

	hloeFx.WriteCvar();
	bloomEnable.WriteCvar();
	bloomLow.WriteCvar();
	blurEnable.WriteCvar();
	tonemapEnable.WriteCvar();
	colorEnable.WriteCvar();
	waterEnable.WriteCvar();
	reflections.WriteCvar();
	waterReflect.WriteCvar();
	vignette.WriteCvar();
	fisheye.WriteCvar();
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

	// Left column (8 sliders, safely below header line)
	bloomIntensity.szName = "Bloom (resplandor)";
	bloomIntensity.Setup( 0.0f, 2.5f, 0.05f );
	bloomIntensity.onChanged = CMenuEditable::WriteCvarCb;
	bloomIntensity.SetCoord( 290, 235 );
	bloomIntensity.size.w = 275;

	skyBloom.szName = "Bloom del cielo";
	skyBloom.Setup( 0.0f, 2.0f, 0.05f );
	skyBloom.onChanged = CMenuEditable::WriteCvarCb;
	skyBloom.SetCoord( 290, 289 );
	skyBloom.size.w = 275;

	bloomThreshold.szName = "Umbral Bloom";
	bloomThreshold.Setup( 0.10f, 0.95f, 0.05f );
	bloomThreshold.onChanged = CMenuEditable::WriteCvarCb;
	bloomThreshold.SetCoord( 290, 343 );
	bloomThreshold.size.w = 275;

	tonemap.szName = "Oscuros estilo GTA";
	tonemap.Setup( 0.0f, 1.8f, 0.05f );
	tonemap.onChanged = CMenuEditable::WriteCvarCb;
	tonemap.SetCoord( 290, 397 );
	tonemap.size.w = 275;

	contrast.szName = "Contraste";
	contrast.Setup( 0.60f, 1.50f, 0.05f );
	contrast.onChanged = CMenuEditable::WriteCvarCb;
	contrast.SetCoord( 290, 451 );
	contrast.size.w = 275;

	saturation.szName = "Saturacion (color)";
	saturation.Setup( 0.0f, 1.80f, 0.05f );
	saturation.onChanged = CMenuEditable::WriteCvarCb;
	saturation.SetCoord( 290, 505 );
	saturation.size.w = 275;

	motionBlur.szName = "Movimiento camara";
	motionBlur.Setup( 0.0f, 3.0f, 0.1f );
	motionBlur.onChanged = CMenuEditable::WriteCvarCb;
	motionBlur.SetCoord( 290, 559 );
	motionBlur.size.w = 275;

	expBlur.szName = "Blur de explosion";
	expBlur.Setup( 0.0f, 2.0f, 0.05f );
	expBlur.onChanged = CMenuEditable::WriteCvarCb;
	expBlur.SetCoord( 290, 613 );
	expBlur.size.w = 275;

	// Right top: 15 checkboxes in 2 clean columns (step 26px, max bottom 358, clear gap before y=397)
	hloeFx.szName = "HLOE FX";
	hloeFx.onChanged = VoidCb( &CMenuHloeFx::OnHloeFxChanged );
	hloeFx.SetSize( 24, 24 );
	hloeFx.SetCoord( 595, 152 );

	bloomEnable.szName = "Bloom (1/8)";
	bloomEnable.onChanged = VoidCb( &CMenuHloeFx::OnBloom18Changed );
	bloomEnable.SetSize( 24, 24 );
	bloomEnable.SetCoord( 595, 178 );

	bloomLow.szName = "Bloom 1/16 (FPS)";
	bloomLow.onChanged = VoidCb( &CMenuHloeFx::OnBloom116Changed );
	bloomLow.SetSize( 24, 24 );
	bloomLow.SetCoord( 595, 204 );

	blurEnable.szName = "Blur cam/exp";
	blurEnable.onChanged = CMenuEditable::WriteCvarCb;
	blurEnable.SetSize( 24, 24 );
	blurEnable.SetCoord( 595, 230 );

	tonemapEnable.szName = "Oscuros GTA";
	tonemapEnable.onChanged = CMenuEditable::WriteCvarCb;
	tonemapEnable.SetSize( 24, 24 );
	tonemapEnable.SetCoord( 595, 256 );

	waterEnable.szName = "Efectos mar";
	waterEnable.onChanged = CMenuEditable::WriteCvarCb;
	waterEnable.SetSize( 24, 24 );
	waterEnable.SetCoord( 595, 282 );

	reflections.szName = "Reflejos pisos";
	reflections.onChanged = CMenuEditable::WriteCvarCb;
	reflections.SetSize( 24, 24 );
	reflections.SetCoord( 595, 308 );

	vmLight.szName = "Luz armas";
	vmLight.onChanged = CMenuEditable::WriteCvarCb;
	vmLight.SetSize( 24, 24 );
	vmLight.SetCoord( 805, 152 );

	flashlight.szName = "Linterna HL2";
	flashlight.onChanged = CMenuEditable::WriteCvarCb;
	flashlight.SetSize( 24, 24 );
	flashlight.SetCoord( 805, 178 );

	dynamicLights.szName = "Luces dinam.";
	dynamicLights.onChanged = CMenuEditable::WriteCvarCb;
	dynamicLights.SetSize( 24, 24 );
	dynamicLights.SetCoord( 805, 204 );

	shadows.szName = "Sombras r_shadow";
	shadows.onChanged = CMenuEditable::WriteCvarCb;
	shadows.SetSize( 24, 24 );
	shadows.SetCoord( 805, 230 );

	potatoMode.szName = "Modo Papa";
	potatoMode.onChanged = VoidCb( &CMenuHloeFx::OnPotatoChanged );
	potatoMode.SetSize( 24, 24 );
	potatoMode.SetCoord( 805, 256 );

	waterReflect.szName = "Agua HL:S";
	waterReflect.onChanged = CMenuEditable::WriteCvarCb;
	waterReflect.SetSize( 24, 24 );
	waterReflect.SetCoord( 805, 282 );

	vignette.szName = "Vineta";
	vignette.onChanged = CMenuEditable::WriteCvarCb;
	vignette.SetSize( 24, 24 );
	vignette.SetCoord( 595, 334 );

	fisheye.szName = "Ojo de pez";
	fisheye.onChanged = CMenuEditable::WriteCvarCb;
	fisheye.SetSize( 24, 24 );
	fisheye.SetCoord( 805, 308 );

	colorEnable.szName = "Color (C/S)";
	colorEnable.onChanged = CMenuEditable::WriteCvarCb;
	colorEnable.SetSize( 24, 24 );
	colorEnable.SetCoord( 805, 334 );

	// Right bottom: 5 sliders aligned row-for-row with left column (clear gap below checkboxes)
	muzzleLight.szName = "Luz al disparar";
	muzzleLight.Setup( 0.0f, 4.0f, 0.1f );
	muzzleLight.onChanged = CMenuEditable::WriteCvarCb;
	muzzleLight.SetCoord( 595, 397 );
	muzzleLight.size.w = 320;

	aimBlur.szName = "Blur recarga/apuntar";
	aimBlur.Setup( 0.0f, 2.0f, 0.05f );
	aimBlur.onChanged = CMenuEditable::WriteCvarCb;
	aimBlur.SetCoord( 595, 451 );
	aimBlur.size.w = 320;

	waterFx.szName = "Fuerza efectos mar";
	waterFx.Setup( 0.0f, 2.0f, 0.05f );
	waterFx.onChanged = CMenuEditable::WriteCvarCb;
	waterFx.SetCoord( 595, 505 );
	waterFx.size.w = 320;

	sceneScale.szName = "Resolucion 3D (FPS)";
	sceneScale.Setup( 0.25f, 1.50f, 0.05f );
	sceneScale.onChanged = CMenuEditable::WriteCvarCb;
	sceneScale.SetCoord( 595, 559 );
	sceneScale.size.w = 320;

	decals.szName = "Marcas (Decals)";
	decals.Setup( 0.0f, 4096.0f, 64.0f );
	decals.onChanged = CMenuEditable::WriteCvarCb;
	decals.SetCoord( 595, 613 );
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
	AddItem( motionBlur );
	AddItem( expBlur );
	AddItem( aimBlur );
	AddItem( hloeFx );
	AddItem( bloomEnable );
	AddItem( bloomLow );
	AddItem( blurEnable );
	AddItem( tonemapEnable );
	AddItem( colorEnable );
	AddItem( waterEnable );
	AddItem( reflections );
	AddItem( waterReflect );
	AddItem( vignette );
	AddItem( fisheye );
	AddItem( vmLight );
	AddItem( muzzleLight );
	AddItem( flashlight );
	AddItem( dynamicLights );
	AddItem( shadows );
	AddItem( potatoMode );
	AddItem( waterFx );
	AddItem( sceneScale );
	AddItem( decals );
}

void CMenuHloeFx::_VidInit( void )
{
	GetConfig();
}

ADD_MENU( menu_hloefx, CMenuHloeFx, UI_HloeFx_Menu );