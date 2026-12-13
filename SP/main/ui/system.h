// System panel contents: Graphics, Driver Info and Sound tabs.
//
// Included inside the menuDef of both ui/system.menu (main menu) and
// ui/ingame_system.menu (in game). The including menu defines the popups
// that confirms a restart:
//   SYS_VID_POPUP  graphics Apply (restart video)

// ---------------------------------------------------------------------------
// Building blocks
// ---------------------------------------------------------------------------

// Rows, Apply and tabs are centred on the 443 wide panel (centre 221.5).
#define SYS_ROW_X  76.5
#define SYS_ROW_W  290
#define SYS_ROW_H  12

#define SYS_ROW_COMMON(TAB, Y) \
	name TAB \
	group grpSystem \
	rect SYS_ROW_X Y SYS_ROW_W SYS_ROW_H \
	textalign ITEM_ALIGN_RIGHT \
	textalignx 142 \
	textaligny 10 \
	textscale .23 \
	style WINDOW_STYLE_FILLED \
	backcolor 1 1 1 .07 \
	forecolor 1 1 1 1 \
	visible 0

#define SYS_CYCLE(TAB, Y, LABEL, CVAR, VALUES) \
	itemDef { \
		SYS_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_MULTI \
		text LABEL \
		cvar CVAR \
		cvarFloatList VALUES \
	}

#define SYS_YESNO(TAB, Y, LABEL, CVAR) \
	itemDef { \
		SYS_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_YESNO \
		text LABEL \
		cvar CVAR \
	}

#define SYS_SLIDER(TAB, Y, LABEL, CVAR, DEF, MIN, MAX) \
	itemDef { \
		SYS_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_SLIDER \
		text LABEL \
		cvarfloat CVAR DEF MIN MAX \
	}

// A tab button along the top of the panel. SHOW and SHOW2 are the item
// names it reveals (the tab's rows and, if any, its Apply button).
#define SYS_TAB(NAME, LABEL, X, SHOW, SHOW2) \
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
		action { play "sound/misc/kcaction.wav" ; hide grpSystem ; show SHOW ; show SHOW2 } \
	}

// A framed button such as Apply.
#define SYS_BUTTON(NAME, LABEL, Y, POPUP) \
	itemDef { \
		name NAME \
		group grpSystem \
		type ITEM_TYPE_BUTTON \
		text LABEL \
		rect 171.5 Y 100 20 \
		style WINDOW_STYLE_FILLED \
		border 1 \
		bordercolor .5 .5 .5 .5 \
		backcolor .1 .1 .1 .1 \
		forecolor 1 1 1 1 \
		textscale .25 \
		textalign 1 \
		textalignx 50 \
		textaligny 15 \
		visible 0 \
		action { play "sound/misc/kcaction.wav" ; open POPUP ; hide grpSystem } \
		mouseEnter { setitemcolor NAME backcolor .3 .5 .2 .25 } \
		mouseExit { setitemcolor NAME backcolor .1 .1 .1 .1 } \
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

	// Centred at 75, 221.5 and 368: the middle of each third of the bar.
	SYS_TAB(tab_graphics, "Graphics",    25,    graphics, graphics_apply)
	SYS_TAB(tab_driver,   "Driver Info", 171.5, driver,   driver)
	SYS_TAB(tab_sound,    "Sound",       318,   sound,    sound)

// ---------------------------------------------------------------------------
// Graphics
// ---------------------------------------------------------------------------

	// The list is replaced by the engine's video mode table (ui_shared.c).
	SYS_CYCLE(graphics,  35, "Video Mode:", "r_mode", { "Automatic (Native)" -2 })
	SYS_YESNO(graphics,  50, "Fullscreen:", "r_fullscreen")
	SYS_CYCLE(graphics,  65, "Lighting:", "r_vertexlight",
		{ "Light Map (high)" 0 "Vertex (low)" 1 })

	// Also sets the matching curve detail (r_subdivisions).
	itemDef {
		SYS_ROW_COMMON(graphics, 80)
		type ITEM_TYPE_MULTI
		text "Geometric Detail:"
		cvar "r_lodbias"
		cvarFloatList { "High" 0 "Medium" 1 "Low" 2 }
		action { uiScript update "r_lodbias" }
	}

	SYS_CYCLE(graphics,  95, "Character Textures:", "r_picmip2",
		{ "Low" 3 "Normal" 2 "High" 1 "Extra" 0 })
	SYS_CYCLE(graphics, 110, "General Textures:", "r_picmip",
		{ "Low" 2 "Normal" 1 "High" 0 })

	itemDef {
		SYS_ROW_COMMON(graphics, 125)
		type ITEM_TYPE_MULTI
		text "Texture Filter:"
		cvar "r_texturemode"
		cvarStrList { "Bilinear", "GL_LINEAR_MIPMAP_NEAREST", "Trilinear", "GL_LINEAR_MIPMAP_LINEAR" }
	}
	// Keeps floors and walls sharp at shallow angles.
	SYS_CYCLE(graphics, 140, "Anisotropic Filter:", "r_ext_max_anisotropy",
		{ "Off" 1 "2x" 2 "4x" 4 "8x" 8 "16x" 16 })
	// Smooths jagged edges (MSAA; 4x is the most Apple Silicon supports).
	SYS_CYCLE(graphics, 155, "Anti-Aliasing:", "r_ext_framebuffer_multisample",
		{ "Off" 0 "2x" 2 "4x" 4 })

	// Only when hardware gamma is off; otherwise it's under Game Options > View.
	itemDef {
		SYS_ROW_COMMON(graphics, 170)
		type ITEM_TYPE_MULTI
		text "Brightness:"
		cvar "r_gamma"
		cvarFloatList { "0.5" 0.5 "0.6" 0.6 "0.7" 0.7 "0.8" 0.8 "0.9" 0.9 "1.0" 1 "1.1" 1.1 "1.2" 1.2
		  "1.3" 1.3 "1.4" 1.4 "1.5" 1.5 "1.6" 1.6 "1.7" 1.7 "1.8" 1.8 "1.9" 1.9 "2.0" 2
		  "2.1" 2.1 "2.2" 2.2 "2.3" 2.3 "2.4" 2.4 "2.5" 2.5 "2.6" 2.6 "2.7" 2.7 "2.8" 2.8
		  "2.9" 2.9 "3.0" 3 }
		cvarTest "r_ignorehwgamma"
		showCvar { "1" }
	}

	SYS_BUTTON(graphics_apply, "Apply", 280, SYS_VID_POPUP)

// ---------------------------------------------------------------------------
// Driver Info
// ---------------------------------------------------------------------------

	// Text is drawn by the engine (OpenGL vendor, renderer, extensions ...).
	itemDef {
		name driver
		group grpSystem
		rect 10 30 400 300
		ownerdraw UI_GLINFO
		textalign 0
		textalignx 0
		textaligny 23
		textscale .15
		style 1
		visible 0
		decoration
	}

// ---------------------------------------------------------------------------
// Sound
// ---------------------------------------------------------------------------

	SYS_SLIDER(sound, 35, "Effects Volume:", "s_volume", 0.7, 0, 1)
	SYS_SLIDER(sound, 50, "Music Volume:", "s_musicvolume", 0.25, 0, 1)
