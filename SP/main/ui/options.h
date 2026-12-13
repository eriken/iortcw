// Game Options panel contents: Performance and View tabs.
//
// Included inside the menuDef of both ui/options.menu (main menu) and
// ui/ingame_options.menu (in game), so the two always match.
//
// Removed from the original Performance tab, with the engine locking the
// value instead: Low Quality Sky (r_fastsky, always off), Draw Portal Skies
// (cg_skybox, always on), Sync Every Frame (r_finish, always off), and the
// Nvidia fog and ATI Truform rows, which never did anything. Removed from
// View: Screen Size (cg_viewsize, always full size).
//
// Adjustments are click-to-cycle rows (left click forward, right click
// back), like Mouse Sensitivity, rather than sliders.

// ---------------------------------------------------------------------------
// Building blocks
// ---------------------------------------------------------------------------

// Rows and tabs are centred on the 443 wide panel (centre 221.5).
#define OPT_ROW_X  76.5
#define OPT_ROW_W  290
#define OPT_ROW_H  12

#define OPT_ROW_COMMON(TAB, Y) \
	name TAB \
	group grpOptions \
	rect OPT_ROW_X Y OPT_ROW_W OPT_ROW_H \
	textalign ITEM_ALIGN_RIGHT \
	textalignx 142 \
	textaligny 10 \
	textscale .23 \
	style WINDOW_STYLE_FILLED \
	backcolor 1 1 1 .07 \
	forecolor 1 1 1 1 \
	visible 0

#define OPT_CYCLE(TAB, Y, LABEL, CVAR, VALUES) \
	itemDef { \
		OPT_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_MULTI \
		text LABEL \
		cvar CVAR \
		cvarFloatList VALUES \
	}

#define OPT_YESNO(TAB, Y, LABEL, CVAR) \
	itemDef { \
		OPT_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_YESNO \
		text LABEL \
		cvar CVAR \
	}

// A tab button along the top of the panel.
#define OPT_TAB(NAME, LABEL, X, TAB) \
	itemDef { \
		name NAME \
		type ITEM_TYPE_BUTTON \
		text LABEL \
		rect X 3.5 100 20 \
		textalign 1 \
		textalignx 50 \
		textaligny 14 \
		textscale .23 \
		forecolor 1 1 1 1 \
		visible 1 \
		action { play "sound/misc/kcaction.wav" ; hide grpOptions ; show TAB } \
	}

// ---------------------------------------------------------------------------
// Panel
// ---------------------------------------------------------------------------

	itemDef {
		name panel
		rect 0 2 443 300
		style WINDOW_STYLE_FILLED
		border 1
		bordercolor .5 .5 .5 .5
		backcolor 0 0 0 .25
		visible 1
		decoration
	}

	itemDef {
		name tabbar
		rect 2 4 439 20
		style WINDOW_STYLE_FILLED
		border 1
		bordercolor .1 .1 .1 .2
		backcolor .3 .5 .2 .25
		visible 1
		decoration
	}

	// Centred at 111.75 and 331.25: the middle of each half of the bar.
	OPT_TAB(tab_performance, "Performance", 61.75,  performance)
	OPT_TAB(tab_view,        "View",        281.25, view)

// ---------------------------------------------------------------------------
// Performance
// ---------------------------------------------------------------------------

	// Bullet holes, scorch marks and blood on walls.
	OPT_CYCLE(performance, 35, "Wall Mark Lifetime:", "cg_markTime",
		{ "Normal" 20000 "Short" 10000 "Off" 0 "Long" 30000 })
	// Spent shell casings on the floor.
	OPT_CYCLE(performance, 50, "Ejecting Brass:", "cg_brassTime",
		{ "High" 2500 "Med" 1250 "Off" 0 })
	// Light from muzzle flashes, explosions and fire.
	OPT_YESNO(performance, 65, "Dynamic Lights:", "r_dynamiclight")
	// How far away light glows (halos on lamps) are still drawn.
	OPT_CYCLE(performance, 80, "Corona Dist:", "cg_coronafardist",
		{ "normal" 1536 "far" 4096 "you crazy" 16000 "off" 0 "near" 800 })
	// Smoke, dust, sparks and debris.
	OPT_YESNO(performance, 95, "Particles:", "cg_wolfparticles")
	// How far away particles are still drawn, in game units.
	OPT_CYCLE(performance, 110, "Particle Dist:", "cg_particleDist",
		{ "normal" 1024 "far" 2048 "very far" 4096 "near" 512 })

// ---------------------------------------------------------------------------
// View
// ---------------------------------------------------------------------------

	OPT_CYCLE(view, 35, "Cursor Hints:", "cg_cursorHints",
		{ "strobe pulse" 2 "alpha pulse" 3 "solid" 4 "off" 0 "size pulse" 1 })
	OPT_CYCLE(view, 50, "Crosshair Size:", "cg_crosshairsize",
		{ "Small" 24 "Medium" 32 "Large" 48 "Huge" 64 "Tiny" 12 })
	OPT_CYCLE(view, 65, "Crosshair Alpha:", "cg_crosshairAlpha",
		{ "0.1" 0.1 "0.2" 0.2 "0.3" 0.3 "0.4" 0.4 "0.5" 0.5 "0.6" 0.6 "0.7" 0.7 "0.8" 0.8
		  "0.9" 0.9 "1.0" 1 })
	OPT_CYCLE(view, 80, "HUD Alpha:", "cg_hudAlpha",
		{ "0.1" 0.1 "0.2" 0.2 "0.3" 0.3 "0.4" 0.4 "0.5" 0.5 "0.6" 0.6 "0.7" 0.7 "0.8" 0.8
		  "0.9" 0.9 "1.0" 1 })

	// With hardware gamma; otherwise Brightness is under System > Graphics.
	itemDef {
		OPT_ROW_COMMON(view, 95)
		type ITEM_TYPE_MULTI
		text "Brightness:"
		cvar "r_gamma"
		cvarFloatList { "0.5" 0.5 "0.6" 0.6 "0.7" 0.7 "0.8" 0.8 "0.9" 0.9 "1.0" 1 "1.1" 1.1 "1.2" 1.2
		  "1.3" 1.3 "1.4" 1.4 "1.5" 1.5 "1.6" 1.6 "1.7" 1.7 "1.8" 1.8 "1.9" 1.9 "2.0" 2
		  "2.1" 2.1 "2.2" 2.2 "2.3" 2.3 "2.4" 2.4 "2.5" 2.5 "2.6" 2.6 "2.7" 2.7 "2.8" 2.8
		  "2.9" 2.9 "3.0" 3 }
		cvarTest "r_ignorehwgamma"
		showCvar { "0" }
	}

	// Crosshair preview: click to cycle through the crosshairs.
	itemDef {
		name view
		group grpOptions
		rect 196.5 125 50 50
		ownerdraw UI_CROSSHAIR
		style WINDOW_STYLE_FILLED
		backcolor 1 1 1 .07
		forecolor 1 1 1 1
		visible 0
	}

	itemDef {
		name view
		group grpOptions
		text "Crosshair"
		rect 191.5 185 60 12
		textalign ITEM_ALIGN_CENTER
		textalignx 30
		textaligny 12
		textscale .23
		forecolor 1 1 1 1
		visible 0
		decoration
	}
