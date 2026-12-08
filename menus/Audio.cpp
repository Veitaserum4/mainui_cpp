/*
Copyright (C) 1997-2001 Id Software, Inc.

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

#include "Framework.h"
#include "Slider.h"
#include "Bitmap.h"
#include "PicButton.h"
#include "CheckBox.h"
#include "SpinControl.h"
#include "StringArrayModel.h"
#include "Action.h"

#define ART_BANNER			"gfx/shell/head_audio"

class CMenuAudio : public CMenuFramework
{
public:
	typedef CMenuFramework BaseClass;

	CMenuAudio() : CMenuFramework("CMenuAudio") { }

private:
	void _Init() override;
	void _VidInit() override;
	void GetConfig();
	void VibrateChanged();
	void SaveAndPopMenu() override;

	CMenuSlider	soundVolume;
	CMenuSlider	musicVolume;
	CMenuSlider	suitVolume;
	CMenuSlider	vibration;
	CMenuCheckBox noDSP;
	CMenuCheckBox useAlphaDSP;
	CMenuCheckBox muteFocusLost;
	CMenuCheckBox vibrationEnable;

	// Steam Audio in the engine (s_rt*)
	CMenuAction      rtHeader;
	CMenuCheckBox    rtAudio;
	CMenuCheckBox    rtHrtf;
	CMenuCheckBox    rtReflections;
	CMenuSpinControl rtQuality;

	float oldVibrate;
};

/*
=================
CMenuAudio::GetConfig
=================
*/
void CMenuAudio::GetConfig( void )
{
	soundVolume.LinkCvar( "volume" );
	musicVolume.LinkCvar( "MP3Volume" );
	suitVolume.LinkCvar( "suitvolume" );
	vibration.LinkCvar( "vibration_length" );

	noDSP.LinkCvar( "room_off" );
	useAlphaDSP.LinkCvar( "dsp_coeff_table" );
	muteFocusLost.LinkCvar( "snd_mute_losefocus" );
	vibrationEnable.LinkCvar( "vibration_enable" );

	rtAudio.LinkCvar( "s_rt" );
	rtHrtf.LinkCvar( "s_rt_hrtf" );
	rtReflections.LinkCvar( "s_rt_reflections" );
	rtQuality.LinkCvar( "s_rt_quality", CMenuEditable::CVAR_VALUE );

	// an engine without Steam Audio has none of these
	const bool haveRt = EngFuncs::GetCvarString( "s_rt" )[0] != '\0';
	rtAudio.SetGrayed( !haveRt );
	rtHrtf.SetGrayed( !haveRt );
	rtReflections.SetGrayed( !haveRt );
	rtQuality.SetGrayed( !haveRt );

	if( !vibrationEnable.bChecked )
		vibration.SetGrayed( true );
	oldVibrate = vibration.GetCurrentValue();
}

void CMenuAudio::VibrateChanged()
{
	float newVibrate = vibration.GetCurrentValue();
	if( oldVibrate != newVibrate )
	{
		char cmd[64];
		snprintf( cmd, 64, "vibrate %f", newVibrate );
		EngFuncs::ClientCmd( false, cmd );
		vibration.WriteCvar();
		oldVibrate = newVibrate;
	}
}

/*
=================
CMenuAudio::SetConfig
=================
*/
void CMenuAudio::SaveAndPopMenu()
{
	soundVolume.WriteCvar();
	musicVolume.WriteCvar();
	suitVolume.WriteCvar();
	vibration.WriteCvar();
	noDSP.WriteCvar();
	useAlphaDSP.WriteCvar();
	muteFocusLost.WriteCvar();
	vibrationEnable.WriteCvar();
	rtAudio.WriteCvar();
	rtHrtf.WriteCvar();
	rtReflections.WriteCvar();
	rtQuality.WriteCvar();

	CMenuFramework::SaveAndPopMenu();
}

/*
=================
CMenuAudio::Init
=================
*/
void CMenuAudio::_Init( void )
{
	banner.SetPicture(ART_BANNER);

	soundVolume.szName = L( "GameUI_SoundEffectVolume" );
	soundVolume.Setup( 0.0, 1.0, 0.05f );
	soundVolume.onChanged = CMenuEditable::WriteCvarCb;
	soundVolume.SetCoord( 320, 280 );
	soundVolume.size.w = 300;

	musicVolume.szName = L( "GameUI_MP3Volume" );
	musicVolume.Setup( 0.0, 1.0, 0.05f );
	musicVolume.onChanged = CMenuEditable::WriteCvarCb;
	musicVolume.SetCoord( 320, 340 );
	musicVolume.size.w = 300;

	suitVolume.szName = L( "GameUI_HEVSuitVolume" );
	suitVolume.Setup( 0.0, 1.0, 0.05f );
	suitVolume.onChanged = CMenuEditable::WriteCvarCb;
	suitVolume.SetCoord( 320, 400 );
	suitVolume.size.w = 300;

	noDSP.szName = L( "Disable DSP effects" );
	noDSP.onChanged = CMenuEditable::WriteCvarCb;
	noDSP.SetCoord( 320, 460 );

	useAlphaDSP.szName = L( "Use Alpha DSP effects" );
	useAlphaDSP.onChanged = CMenuEditable::WriteCvarCb;
	useAlphaDSP.SetCoord( 320, 510 );

	muteFocusLost.szName = L( "Mute when inactive" );
	muteFocusLost.onChanged = CMenuEditable::WriteCvarCb;
	muteFocusLost.SetCoord( 320, 560 );

	vibrationEnable.szName = L( "Enable vibration" );
	vibrationEnable.iMask = (QMF_GRAYED|QMF_INACTIVE);
	vibrationEnable.bInvertMask = true;
	vibrationEnable.onChanged = CMenuCheckBox::BitMaskCb;
	vibrationEnable.onChanged.pExtra = &vibration.iFlags;
	vibrationEnable.SetCoord( 700, 460 );

	vibration.szName = L( "Vibration" );
	vibration.Setup( 0.0f, 5.0f, 0.05f );
	vibration.onChanged = VoidCb( &CMenuAudio::VibrateChanged );
	vibration.SetCoord( 700, 560 );

	rtHeader.iFlags = QMF_INACTIVE | QMF_DROPSHADOW;
	rtHeader.szName = L( "Ray-traced audio" );
	rtHeader.colorBase = uiColorHelp;
	rtHeader.SetCharSize( QM_BIGFONT );
	rtHeader.SetRect( 700, 215, 300, 32 );

	rtAudio.SetNameAndStatus( L( "Enable ray-traced audio" ), L( "Steam Audio: walls muffle what is behind them and every room has its own echo" ));
	rtAudio.onChanged = CMenuEditable::WriteCvarCb;
	rtAudio.SetCoord( 700, 255 );

	rtHrtf.SetNameAndStatus( L( "3D audio for headphones (HRTF)" ), L( "Hear sounds above, below and behind you; turn off for speakers" ));
	rtHrtf.onChanged = CMenuEditable::WriteCvarCb;
	rtHrtf.SetCoord( 700, 290 );

	rtReflections.SetNameAndStatus( L( "Ray-traced reverb" ), L( "Reflections traced through the map replace its preset room effects" ));
	rtReflections.onChanged = CMenuEditable::WriteCvarCb;
	rtReflections.SetCoord( 700, 325 );

	static const char *rtQualityItems[] = { L( "Low" ), L( "Medium" ), L( "High" ) };
	static CStringArrayModel rtQualityModel( rtQualityItems, V_ARRAYSIZE( rtQualityItems ));
	rtQuality.Setup( &rtQualityModel );
	rtQuality.SetNameAndStatus( L( "Reverb quality" ), L( "More rays and longer echoes cost more CPU" ));
	rtQuality.onChanged = CMenuEditable::WriteCvarCb;
	rtQuality.SetRect( 700, 400, 240, 32 );

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuAudio::SaveAndPopMenu ));
	AddItem( soundVolume );
	AddItem( musicVolume );
	AddItem( suitVolume );
	AddItem( noDSP );
	AddItem( useAlphaDSP );
	AddItem( muteFocusLost );
	AddItem( vibrationEnable );
	AddItem( vibration );
	AddItem( rtHeader );
	AddItem( rtAudio );
	AddItem( rtHrtf );
	AddItem( rtReflections );
	AddItem( rtQuality );
}

void CMenuAudio::_VidInit( )
{
	GetConfig();
}

ADD_MENU( menu_audio, CMenuAudio, UI_Audio_Menu );
