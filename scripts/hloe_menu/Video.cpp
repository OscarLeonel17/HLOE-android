#include "Framework.h"
#include "Bitmap.h"
#include "PicButton.h"

#define ART_BANNER "gfx/shell/head_video"

void UI_HloeFx_Menu( void );

class CMenuVideo : public CMenuFramework
{
public:
	CMenuVideo() : CMenuFramework( "CMenuVideo" ) { }
};

ADD_MENU3( menu_video, CMenuVideo, UI_Video_Menu );

/*
=================
UI_Video_Menu
=================
*/
void UI_Video_Menu( void )
{
	if( !menu_video->WasInit() )
	{
		menu_video->banner.SetPicture( ART_BANNER );

		menu_video->AddItem( menu_video->banner );

		menu_video->AddButton( L( "Video options" ), L( "Set video options such as screen size, gamma and image quality." ), PC_VID_OPT, UI_VidOptions_Menu, QMF_NOTIFY );
		menu_video->AddButton( L( "Video modes" ), L( "Set video modes and configure 3D accelerators." ), PC_VID_MODES, UI_VidModes_Menu, QMF_NOTIFY );
		menu_video->AddButton( "Mas opciones HLOE", "Configura Bloom, Cielo, Mar, Sombras, Blur, Linterna HL2 y Modo Papa.", "gfx/shell/btn_hloefx", UI_HloeFx_Menu, QMF_NOTIFY );
		menu_video->AddButton( L( "Done" ), L( "Go back to the previous menu" ), PC_DONE, VoidCb( &CMenuFramework::Hide ), QMF_NOTIFY );
	}

	menu_video->Show();
}
