// Controls screen contents: tab buttons, key bind rows and help lines.
//
// Included inside the menuDef of both ui/controls.menu (main menu) and
// ui/ingame_controls.menu (in game), so the two always show the same
// controls. The including menu defines:
//   CTRL_PANEL_H  height of the background panel
//   CTRL_HELP_Y   y position of the help line under the rows

// ---------------------------------------------------------------------------
// Building blocks
// ---------------------------------------------------------------------------

#define CTRL_ROW_X       76.5	// centred: ( 443 - CTRL_ROW_W ) / 2
#define CTRL_ROW_W       290
#define CTRL_ROW_H       12

#define CTRL_ROW_COMMON(TAB, Y) \
	name TAB \
	group grpControls \
	rect CTRL_ROW_X Y CTRL_ROW_W CTRL_ROW_H \
	textalign ITEM_ALIGN_RIGHT \
	textalignx 142 \
	textaligny 10 \
	textscale .23 \
	style WINDOW_STYLE_FILLED \
	backcolor 1 1 1 .07 \
	forecolor 1 1 1 1 \
	visible 0

// A key binding row: click, then press a key (BACKSPACE clears).
#define CTRL_BIND(TAB, Y, LABEL, COMMAND) \
	itemDef { \
		CTRL_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_BIND \
		text LABEL \
		cvar COMMAND \
		mouseenter { show keyBindStatus } \
		mouseexit { hide keyBindStatus } \
	}

// A yes/no cvar row.
#define CTRL_YESNO(TAB, Y, LABEL, CVAR) \
	itemDef { \
		CTRL_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_YESNO \
		text LABEL \
		cvar CVAR \
		mouseenter { show help_yesno } \
		mouseexit { hide help_yesno } \
	}

// A row that cycles through a list of values: click for the next value,
// right-click for the previous one, wrapping at both ends.
#define CTRL_CYCLE(TAB, Y, LABEL, CVAR, VALUES) \
	itemDef { \
		CTRL_ROW_COMMON(TAB, Y) \
		type ITEM_TYPE_MULTI \
		text LABEL \
		cvar CVAR \
		cvarFloatList VALUES \
		mouseenter { show help_cycle } \
		mouseexit { hide help_cycle } \
	}

// A tab button along the top of the panel.
#define CTRL_TAB(NAME, LABEL, X, TAB) \
	itemDef { \
		name NAME \
		group grpControlbutton \
		type ITEM_TYPE_BUTTON \
		text LABEL \
		rect X 3.5 45 20 \
		textalign 1 \
		textalignx 22 \
		textaligny 14 \
		textscale .23 \
		forecolor 1 1 1 1 \
		visible 1 \
		action { play "sound/misc/kcaction.wav" ; hide grpControls ; show TAB } \
	}

// A help line shown under the rows while hovering an item.
#define CTRL_HELP(NAME, TEXT) \
	itemDef { \
		name NAME \
		rect 0 CTRL_HELP_Y 443 20 \
		text TEXT \
		forecolor 1 .75 0 1 \
		textscale .23 \
		textalign 1 \
		textalignx 221 \
		textaligny 14 \
		visible 0 \
		decoration \
	}

// ---------------------------------------------------------------------------
// Panel
// ---------------------------------------------------------------------------

	itemDef {
		name panel
		rect 0 2 443 CTRL_PANEL_H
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

	CTRL_TAB(tab_look,  "Look",  30,  look)
	CTRL_TAB(tab_move,  "Move",  146, move)
	CTRL_TAB(tab_shoot, "Shoot", 260, shoot)
	CTRL_TAB(tab_misc,  "Misc",  372, misc)

// ---------------------------------------------------------------------------
// Look
// ---------------------------------------------------------------------------

	CTRL_BIND(look,  30, "Binoculars:",          "+zoom")
	CTRL_BIND(look,  45, "Zoom In:",             "zoomin")
	CTRL_BIND(look,  60, "Zoom Out:",            "zoomout")

// ---------------------------------------------------------------------------
// Move
// ---------------------------------------------------------------------------

	CTRL_BIND(move,  30, "Sprint:",              "+sprint")
	CTRL_BIND(move,  45, "Forward:",             "+forward")
	CTRL_BIND(move,  60, "Backpedal:",           "+back")
	CTRL_BIND(move,  75, "Move Left:",           "+moveleft")
	CTRL_BIND(move,  90, "Move Right:",          "+moveright")
	CTRL_BIND(move, 105, "Jump:",                "+moveup")
	CTRL_BIND(move, 120, "Crouch:",              "+movedown")

// ---------------------------------------------------------------------------
// Shoot
// ---------------------------------------------------------------------------

	CTRL_BIND(shoot,  30, "Attack:",             "+attack")
	CTRL_BIND(shoot,  45, "Reload Weapon:",      "+reload")
	CTRL_BIND(shoot,  60, "Next Weapon:",        "weapnext")
	CTRL_BIND(shoot,  75, "Previous Weapon:",    "weapprev")
	CTRL_BIND(shoot,  90, "Switch to Alternate:", "weapalt")
	CTRL_CYCLE(shoot, 105, "Autoswitch:", "cg_autoswitch",
		{ "Off" 0 "Always Switch" 1 "If New" 2 "If Better" 3 "New or Better" 4 "New and Better" 5 })
	CTRL_BIND(shoot, 120, "Knife:",              "weaponbank 1")
	CTRL_BIND(shoot, 135, "Pistols:",            "weaponbank 2")
	CTRL_BIND(shoot, 150, "Machineguns:",        "weaponbank 3")
	CTRL_BIND(shoot, 165, "Rifles:",             "weaponbank 4")
	CTRL_BIND(shoot, 180, "Assault Rifles:",     "weaponbank 5")
	CTRL_BIND(shoot, 195, "Grenades:",           "weaponbank 6")
	CTRL_BIND(shoot, 210, "Rockets:",            "weaponbank 7")
	CTRL_BIND(shoot, 225, "Venom:",              "weaponbank 8")
	CTRL_BIND(shoot, 240, "Flamethrower:",       "weaponbank 9")
	CTRL_BIND(shoot, 255, "Tesla:",              "weaponbank 10")

// ---------------------------------------------------------------------------
// Misc
// ---------------------------------------------------------------------------

	CTRL_BIND(misc,   30, "Kick:",               "+kick")
	CTRL_BIND(misc,   45, "Toggle Notebook:",    "notebook")
	CTRL_YESNO(misc,  60, "Auto Item Pickup:",   "cg_autoactivate")
	CTRL_BIND(misc,   75, "Activate:",           "+activate")
	CTRL_BIND(misc,   90, "Use Item:",           "+useitem")
	CTRL_BIND(misc,  105, "Next Item:",          "itemnext")
	CTRL_BIND(misc,  120, "Previous Item:",      "itemprev")

	// ui_mousePitch mirrors the sign of m_pitch; "update" applies it.
	itemDef {
		CTRL_ROW_COMMON(misc, 135)
		type ITEM_TYPE_YESNO
		text "Invert Mouse:"
		cvar "ui_mousePitch"
		action { uiScript update ui_mousePitch }
		mouseenter { show help_yesno }
		mouseexit { hide help_yesno }
	}

	CTRL_BIND(misc,  150, "Quicksave:",          "savegame quicksave")
	CTRL_BIND(misc,  165, "Quickload:",          "loadgame quicksave")
	CTRL_CYCLE(misc, 180, "Mouse Sensitivity:", "sensitivity",
		{ "0.5" 0.5 "1.0" 1 "1.5" 1.5 "2.0" 2 "2.5" 2.5 "3.0" 3 "3.5" 3.5 "4.0" 4
		  "4.5" 4.5 "5.0" 5 "5.5" 5.5 "6.0" 6 "6.5" 6.5 "7.0" 7 "7.5" 7.5 "8.0" 8
		  "8.5" 8.5 "9.0" 9 "9.5" 9.5 "10.0" 10 })

// ---------------------------------------------------------------------------
// Help lines
// ---------------------------------------------------------------------------

	// Text is filled in by the engine (press a key / BACKSPACE to clear ...)
	itemDef {
		name keyBindStatus
		rect 0 CTRL_HELP_Y 443 20
		ownerdraw UI_KEYBINDSTATUS
		text " "
		forecolor 1 .75 0 1
		textscale .23
		textalign 1
		textalignx 221
		textaligny 14
		visible 0
		decoration
	}

	CTRL_HELP(help_yesno, "Click to Toggle Between Yes and No")
	CTRL_HELP(help_cycle, "Click for the Next Value, Right-Click for the Previous")
