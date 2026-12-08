/*
Physics.cpp -- Box3D physics options: debris, gibs and ragdolls
Copyright (C) 2026

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/

#include "Framework.h"
#include "keydefs.h"
#include "Bitmap.h"
#include "PicButton.h"
#include "Slider.h"
#include "Action.h"
#include "CheckBox.h"

#define ART_BANNER "gfx/shell/head_vidoptions"

// Settings owned by the engine's Box3D physics (cl_physics.c, cl_ragdoll.c, sv_physics.c)
class CMenuPhysics : public CMenuFramework
{
public:
	CMenuPhysics() : CMenuFramework( "CMenuPhysics" ) { }

	bool KeyDown( int key ) override;

private:
	void _Init() override;
	void Reload() override;
	void SaveCb();
	void RestoreCb();
	void Restore();

	CMenuAction   debrisHeader;
	CMenuCheckBox debris;
	CMenuCheckBox shells;
	CMenuCheckBox gibs;
	CMenuSlider   lifetime;
	CMenuSlider   maxPieces;

	CMenuAction   ragdollHeader;
	CMenuCheckBox ragdolls;
	CMenuSlider   maxRagdolls;
	CMenuSlider   ragdollDelay;
	CMenuSlider   ragdollStiffness;

	CMenuAction   unavailable;
};

bool CMenuPhysics::KeyDown( int key )
{
	if( UI::Key::IsEscape( key ))
		Restore();
	return CMenuFramework::KeyDown( key );
}

void CMenuPhysics::SaveCb()
{
	debris.WriteCvar();
	shells.WriteCvar();
	gibs.WriteCvar();
	lifetime.WriteCvar();
	maxPieces.WriteCvar();
	ragdolls.WriteCvar();
	maxRagdolls.WriteCvar();
	ragdollDelay.WriteCvar();
	ragdollStiffness.WriteCvar();

	SaveAndPopMenu();
}

void CMenuPhysics::Restore()
{
	debris.DiscardChanges();
	shells.DiscardChanges();
	gibs.DiscardChanges();
	lifetime.DiscardChanges();
	maxPieces.DiscardChanges();
	ragdolls.DiscardChanges();
	maxRagdolls.DiscardChanges();
	ragdollDelay.DiscardChanges();
	ragdollStiffness.DiscardChanges();
}

void CMenuPhysics::RestoreCb()
{
	Restore();
	Hide();
}

static void SetupHeader( CMenuAction &item, const char *name, int x, int y )
{
	item.iFlags = QMF_INACTIVE | QMF_DROPSHADOW;
	item.szName = name;
	item.colorBase = uiColorHelp;
	item.SetCharSize( QM_BIGFONT );
	item.SetRect( x, y, 300, 32 );
}

void CMenuPhysics::_Init( void )
{
	const int left = 360, right = 680;

	banner.SetPicture( ART_BANNER );

	// Debris and gibs
	SetupHeader( debrisHeader, L( "Debris and gibs" ), left, 230 );

	debris.SetNameAndStatus( L( "Physics debris" ), L( "Pieces of broken crates, glass and walls tumble, roll and settle" ));
	debris.LinkCvar( "cl_phys_debris" );
	debris.SetCoord( left, 290 );

	shells.SetNameAndStatus( L( "Physics shell casings" ), L( "Spent casings bounce, roll and pile up" ));
	shells.LinkCvar( "cl_phys_shells" );
	shells.SetCoord( left, 340 );

	gibs.SetNameAndStatus( L( "Physics gibs" ), L( "Gibs tumble and settle (single player and your own server)" ));
	gibs.LinkCvar( "sv_phys_gibs" );
	gibs.SetCoord( left, 390 );

	lifetime.SetNameAndStatus( L( "Debris lifetime" ), L( "Seconds debris and casings stay before fading; 0 keeps them until the limit below is reached" ));
	lifetime.Setup( 0, 120, 5 );
	lifetime.LinkCvar( "cl_phys_lifetime" );
	lifetime.SetCoord( left, 470 );

	maxPieces.SetNameAndStatus( L( "Debris limit" ), L( "Most debris pieces and casings at once; past it the oldest fade out" ));
	maxPieces.Setup( 32, 256, 16 );
	maxPieces.LinkCvar( "cl_phys_max" );
	maxPieces.SetCoord( left, 540 );

	// Ragdolls
	SetupHeader( ragdollHeader, L( "Ragdolls" ), right, 230 );

	ragdolls.SetNameAndStatus( L( "Ragdolls" ), L( "Characters go limp when they die and fall where physics takes them" ));
	ragdolls.LinkCvar( "cl_ragdolls" );
	ragdolls.SetCoord( right, 290 );

	maxRagdolls.SetNameAndStatus( L( "Ragdoll limit" ), L( "Most ragdolls moving at once; past it the oldest resting one freezes where it lies" ));
	maxRagdolls.Setup( 1, 64, 1 );
	maxRagdolls.LinkCvar( "cl_ragdoll_max" );
	maxRagdolls.SetCoord( right, 370 );

	ragdollDelay.SetNameAndStatus( L( "Limp delay" ), L( "Seconds of the death animation played before the ragdoll takes over" ));
	ragdollDelay.Setup( 0.0f, 1.0f, 0.05f );
	ragdollDelay.LinkCvar( "cl_ragdoll_delay" );
	ragdollDelay.SetCoord( right, 440 );

	ragdollStiffness.SetNameAndStatus( L( "Ragdoll stiffness" ), L( "How stiffly the joints bend: 0 is limp, 1 the default, higher stiffer" ));
	ragdollStiffness.Setup( 0.0f, 3.0f, 0.1f );
	ragdollStiffness.LinkCvar( "cl_ragdoll_stiffness" );
	ragdollStiffness.SetCoord( right, 510 );

	unavailable.iFlags = QMF_INACTIVE | QMF_DROPSHADOW;
	unavailable.szName = L( "This engine has no Box3D physics" );
	unavailable.colorBase = uiColorHelp;
	unavailable.SetRect( right, 580, 400, 24 );

	AddItem( banner );
	AddButton( L( "Done" ), nullptr, PC_DONE, VoidCb( &CMenuPhysics::SaveCb ));
	AddButton( L( "GameUI_Cancel" ), nullptr, PC_CANCEL, VoidCb( &CMenuPhysics::RestoreCb ));

	AddItem( debrisHeader );
	AddItem( debris );
	AddItem( shells );
	AddItem( gibs );
	AddItem( lifetime );
	AddItem( maxPieces );
	AddItem( ragdollHeader );
	AddItem( ragdolls );
	AddItem( maxRagdolls );
	AddItem( ragdollDelay );
	AddItem( ragdollStiffness );
	AddItem( unavailable );
}

void CMenuPhysics::Reload()
{
	// an engine without Box3D has none of these
	const bool active = EngFuncs::GetCvarString( "cl_phys_debris" )[0] != '\0';

	CMenuBaseItem *items[] = { &debris, &shells, &gibs, &lifetime, &maxPieces, &ragdolls, &maxRagdolls, &ragdollDelay, &ragdollStiffness };
	for( CMenuBaseItem *item : items )
	{
		item->SetGrayed( !active );
		item->SetInactive( !active );
	}

	if( active )
		unavailable.Hide();
	else
		unavailable.Show();

	CMenuFramework::Reload();
}

ADD_MENU( menu_physics, CMenuPhysics, UI_Physics_Menu );
