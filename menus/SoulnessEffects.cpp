/*
 * Soulness renderer settings page.
 * Copyright (C) 2026 bisuta8-arch
 *
 * Based on the FWGS mainui_cpp menu framework.
 */

#include "Framework.h"
#include "PicButton.h"
#include "CheckBox.h"
#include "Slider.h"

class CMenuSoulnessEffects : public CMenuFramework
{
public:
	CMenuSoulnessEffects() : CMenuFramework( "CMenuSoulnessEffects" ) { }
	void SaveAndPopMenu() override;

private:
	void _Init() override;

	CMenuCheckBox renderer, master, pbr, glossiness, reflection, studioSun;
	CMenuCheckBox sun, bumpReflection;
#if defined(_WIN32)
	CMenuCheckBox godrays, sunAmbient, daytime;
#endif
	CMenuSlider bloom, ssr, sunshafts, gi;
	CMenuSlider reflectionIntensity;
#if defined(_WIN32)
	CMenuSlider godraysIntensity, daytimeSpeed, daytimeTime;
#endif
	CMenuPicButton done;
};

void CMenuSoulnessEffects::SaveAndPopMenu( void )
{
	renderer.WriteCvar();
	master.WriteCvar();
	pbr.WriteCvar();
	glossiness.WriteCvar();
	reflection.WriteCvar();
	studioSun.WriteCvar();
	sun.WriteCvar();
	bumpReflection.WriteCvar();

	bloom.WriteCvar();
	ssr.WriteCvar();
	sunshafts.WriteCvar();
	gi.WriteCvar();
	reflectionIntensity.WriteCvar();
#if defined(_WIN32)
	godrays.WriteCvar();
	sunAmbient.WriteCvar();
	daytime.WriteCvar();
	godraysIntensity.WriteCvar();
	daytimeSpeed.WriteCvar();
	daytimeTime.WriteCvar();
#endif

	CMenuFramework::SaveAndPopMenu();
}

void CMenuSoulnessEffects::_Init( void )
{
	banner.SetPicture( "gfx/shell/head_vidoptions" );

	done.szName = L( "GameUI_OK" );
	done.SetCoord( 72, 735 );
	done.SetPicture( PC_DONE );
	done.onReleased = VoidCb( &CMenuSoulnessEffects::SaveAndPopMenu );

#define SOULNESS_CHECKBOX(item, label, cvar, x, y) \
	item.szName = L( label ); \
	item.SetCoord( x, y ); \
	item.LinkCvar( cvar ); \
	AddItem( item )

	SOULNESS_CHECKBOX( renderer, "Enable Soulness Renderer", "gl_renderer", 72, 205 );
	SOULNESS_CHECKBOX( master, "Soulness Post-processing", "r_soulness", 72, 250 );
	SOULNESS_CHECKBOX( pbr, "Studio PBR Materials", "r_soulness_pbr", 72, 292 );
	SOULNESS_CHECKBOX( glossiness, "Glossiness Maps", "r_soulness_glossiness", 72, 334 );
	SOULNESS_CHECKBOX( reflection, "Studio Reflections", "r_soulness_reflection", 72, 376 );
	SOULNESS_CHECKBOX( studioSun, "Studio Sun Lighting", "r_studio_sun", 72, 418 );

	SOULNESS_CHECKBOX( sun, "BSP Sun Lighting", "r_sun_allowed", 360, 250 );
	SOULNESS_CHECKBOX( bumpReflection, "Bump Reflections", "r_studio_bump_reflection", 360, 292 );
#if defined(_WIN32)
	SOULNESS_CHECKBOX( godrays, "God Rays", "r_soulness_godrays", 360, 334 );
	SOULNESS_CHECKBOX( sunAmbient, "Sun Ambient Fill", "r_sun_ambient", 360, 376 );
	SOULNESS_CHECKBOX( daytime, "Dynamic Day / Night", "r_sun_daytime", 360, 418 );
#endif
#undef SOULNESS_CHECKBOX

#define SOULNESS_SLIDER(item, label, cvar, minval, maxval, step, x, y) \
	item.szName = L( label ); \
	item.SetCoord( x, y ); \
	item.Setup( minval, maxval, step ); \
	item.LinkCvar( cvar ); \
	AddItem( item )

	SOULNESS_SLIDER( bloom, "Bloom Strength", "r_soulness_bloom", 0.0f, 1.5f, 0.05f, 72, 535 );
	SOULNESS_SLIDER( ssr, "Screen Space Reflections", "r_soulness_ssr", 0.0f, 1.0f, 0.05f, 72, 580 );
	SOULNESS_SLIDER( sunshafts, "Sun Shafts", "r_soulness_sunshafts", 0.0f, 1.5f, 0.05f, 72, 625 );
	SOULNESS_SLIDER( gi, "Indirect Lighting", "r_soulness_gi", 0.0f, 1.5f, 0.05f, 72, 670 );

	SOULNESS_SLIDER( reflectionIntensity, "Reflection Intensity", "r_soulness_reflection_intensity", 0.0f, 3.0f, 0.05f, 360, 535 );
#if defined(_WIN32)
	SOULNESS_SLIDER( godraysIntensity, "God Rays Intensity", "r_soulness_godrays_intensity", 0.0f, 2.0f, 0.05f, 360, 580 );
	SOULNESS_SLIDER( daytimeSpeed, "Day / Night Speed", "r_sun_daytime_speed", 0.0f, 4.0f, 0.1f, 360, 625 );
	SOULNESS_SLIDER( daytimeTime, "Starting Time (Hours)", "r_sun_daytime_time", 0.0f, 24.0f, 0.25f, 360, 670 );
#endif
#undef SOULNESS_SLIDER

	AddItem( banner );
	AddItem( done );
}

ADD_MENU( menu_soulness, CMenuSoulnessEffects, UI_SoulnessEffects_Menu );
