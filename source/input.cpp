/****************************************************************************
 * Visual Boy Advance GX
 *
 * Daryl Borth 2008-2026
 *
 * input.cpp
 *
 * Controller management
 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "vbagx.h"
#include "button_mapping.h"
#include "video.h"
#include "input.h"
#include "gameinput.h"
#include "libgui/Gui.h"
#include "vbasupport.h"
#include "vba/gba/GBA.h"
#include "vba/gba/bios.h"
#include "vba/gba/GBAinline.h"
#include "gcmenucombo.h"
#include "wfctl_tantric.h"

#define ANALOG_SENSITIVITY 30

int playerMapping[4] = {0,1,2,3};

static unsigned int vbapadmap[MAXJP]; // VBA controller buttons
uint32_t btnmap[INPUT_HW_MAX][MAXJP]; // button mapping

void ResetControls(int wiiCtrl)
{
	int i;

	// VBA controller buttons
	i=0;
	vbapadmap[i++] = VBA_BUTTON_B;
	vbapadmap[i++] = VBA_BUTTON_A;
	vbapadmap[i++] = VBA_BUTTON_SELECT;
	vbapadmap[i++] = VBA_BUTTON_START;
	vbapadmap[i++] = VBA_UP;
	vbapadmap[i++] = VBA_DOWN;
	vbapadmap[i++] = VBA_LEFT;
	vbapadmap[i++] = VBA_RIGHT;
	vbapadmap[i++] = VBA_BUTTON_L;
	vbapadmap[i++] = VBA_BUTTON_R;

	/*** Gamecube controller Padmap ***/
	if(wiiCtrl == INPUT_HW_GAMECUBE || wiiCtrl == -1)
	{
		i=0;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_A;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_TRIGGER_ZR; // GC Z button
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_PLUS;   // GC Start
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_TRIGGER_L;
		btnmap[INPUT_HW_GAMECUBE][i++] = INPUT_TRIGGER_R;
	}

	/*** Wiimote Padmap (Sideways) ***/
	if(wiiCtrl == INPUT_HW_WIIMOTE || wiiCtrl == -1)
	{
		i=0;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_1;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_2;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_MINUS;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_PLUS;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_WIIMOTE][i++] = INPUT_BTN_A;
	}

	/*** Classic Controller Padmap ***/
	// B / A on b / a, where Nintendo's own Classic Controller games put them (a DS4: cross / circle)
	if(wiiCtrl == INPUT_HW_CLASSIC || wiiCtrl == -1)
	{
		i=0;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_A;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_MINUS;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_PLUS;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_TRIGGER_L;
		btnmap[INPUT_HW_CLASSIC][i++] = INPUT_TRIGGER_R;
	}

	/*** Nunchuk + Wiimote Padmap ***/
	if(wiiCtrl == INPUT_HW_NUNCHUK || wiiCtrl == -1)
	{
		// B / A on the Remote's B / A, L / R on Z / C
		i=0;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_A;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_MINUS;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_PLUS;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_TRIGGER_ZL; // Nunchuk Z
		btnmap[INPUT_HW_NUNCHUK][i++] = INPUT_TRIGGER_L;  // Nunchuk C
	}
	
	/*** Wii U Pro Controller Padmap ***/
	if(wiiCtrl == INPUT_HW_WUPC || wiiCtrl == -1)
	{
		i=0;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_Y;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_MINUS;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_PLUS;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_TRIGGER_L;
		btnmap[INPUT_HW_WUPC][i++] = INPUT_TRIGGER_R;
	}
	
	/*** Wii U Gamepad (DRC) Padmap ***/
	if(wiiCtrl == INPUT_HW_DRC || wiiCtrl == -1)
	{
		i=0;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_Y;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_B;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_MINUS;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_PLUS;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_UP;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_DOWN;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_LEFT;
		btnmap[INPUT_HW_DRC][i++] = INPUT_BTN_RIGHT;
		btnmap[INPUT_HW_DRC][i++] = INPUT_TRIGGER_L;
		btnmap[INPUT_HW_DRC][i++] = INPUT_TRIGGER_R;
	}
}

void systemPossibleCartridgeRumble(bool rumbleOn) {
	if (controller[0]) controller[0]->setContinuousRumble(rumbleOn);
}

void systemCartridgeRumble(bool rumbleOn) {
	if (controller[0]) controller[0]->setContinuousRumble(rumbleOn);
}

void systemGameRumble(int rumbleForFrames) {
	if (controller[0]) controller[0]->ensureGameRumble(rumbleForFrames);
}

void systemGameRumbleOnlyFor(int onlyRumbleForFrames) {
	if (controller[0]) controller[0]->setGameRumble(onlyRumbleForFrames);
}

// the GBA's buttons, in vbapadmap's order, by WiiFlow's names (its controls_maps.cpp; a Game Boy
// game's mappings leave out L and R)
static const char *const vbaInputs[MAXJP] = {
	"b", "a", "select", "start", "up", "down", "left", "right", "l", "r" };

bool LoadGameControls(int argc, char *argv[])
{
	return GameControlsLoad(argc, argv, vbaInputs, MAXJP);
}

// (WiiFlow's mapping for this game, if it gave one for the hardware)
uint32_t MappedButtons(int hw, uint32_t held)
{
	uint32_t J = 0;
	for (int i = 0; i < MAXJP; ++i)
		if (GameControlHeld(held, hw, i, btnmap[hw][i]))
			J |= vbapadmap[i];
	return J;
}

uint32_t ClassicStyleHeld(const InputPadData& data)
{
	uint32_t held = 0;
	if (data.hw_connected[INPUT_HW_CLASSIC]) held |= data.hw_buttons_h[INPUT_HW_CLASSIC];
	if (data.hw_connected[INPUT_HW_WUPC]) held |= data.hw_buttons_h[INPUT_HW_WUPC];
	if (data.hw_connected[INPUT_HW_DRC]) held |= data.hw_buttons_h[INPUT_HW_DRC];
	return held;
}

uint32_t StandardMovement(unsigned short chan)
{
	if (!controller[chan]) return 0;
	const InputPadData& pad = controller[chan]->getPadData();
	uint32_t J = 0;
	
	float sensitivity = (float)ANALOG_SENSITIVITY / 128.0f;
	if (pad.stickY > sensitivity) J |= VBA_UP;
	else if (pad.stickY < -sensitivity) J |= VBA_DOWN;
	if (pad.stickX < -sensitivity) J |= VBA_LEFT;
	else if (pad.stickX > sensitivity) J |= VBA_RIGHT;

	return J;
}

uint32_t StandardDPad(unsigned short pad)
{
	if (!controller[pad]) return 0;
	const InputPadData& data = controller[pad]->getPadData();
	uint32_t J = 0;
	if (data.buttons_h & INPUT_BTN_UP) J |= VBA_UP;
	if (data.buttons_h & INPUT_BTN_DOWN) J |= VBA_DOWN;
	if (data.buttons_h & INPUT_BTN_LEFT) J |= VBA_LEFT;
	if (data.buttons_h & INPUT_BTN_RIGHT) J |= VBA_RIGHT;
	return J;
}

//! The D-pad of every connected piece of hardware as directions - each in its own orientation, so a
//! Wiimote held sideways has its D-pad turned a quarter (as StandardSideways does)
static uint32_t HardwareDPad(unsigned short pad)
{
	if (!controller[pad]) return 0;
	const InputPadData& data = controller[pad]->getPadData();
	const bool sideways = controller[pad]->isSideways();
	uint32_t J = 0;

	for (uint32_t hw = 0; hw < INPUT_HW_MAX; hw++)
	{
		if (!data.hw_connected[hw]) continue;
		const uint32_t held = data.hw_buttons_h[hw];

		if (hw == INPUT_HW_WIIMOTE && sideways)
		{
			if (held & INPUT_BTN_RIGHT) J |= VBA_UP;
			if (held & INPUT_BTN_LEFT) J |= VBA_DOWN;
			if (held & INPUT_BTN_UP) J |= VBA_LEFT;
			if (held & INPUT_BTN_DOWN) J |= VBA_RIGHT;
		}
		else
		{
			if (held & INPUT_BTN_UP) J |= VBA_UP;
			if (held & INPUT_BTN_DOWN) J |= VBA_DOWN;
			if (held & INPUT_BTN_LEFT) J |= VBA_LEFT;
			if (held & INPUT_BTN_RIGHT) J |= VBA_RIGHT;
		}
	}
	return J;
}

//! The sticks and the D-pads: every way a controller can say "left"
uint32_t StandardDirections(unsigned short pad)
{
	return StandardMovement(pad) | HardwareDPad(pad);
}

//! Held buttons for the per-game "Match Wii Controls" handlers, which are written for the Wii layout:
//! A is the main action and B the secondary one (as on the Wiimote, whose B is the trigger). On the Classic
//! Controller, Pro Controller and GamePad the main action is the bottom button, B, as it was for the Classic
//! Controller in those handlers before the input refactor - so there A and B change places.
uint32_t GameButtonsHeld(const InputPadData& data)
{
	uint32_t held = 0;

	for (uint32_t hw = 0; hw < INPUT_HW_MAX; hw++)
	{
		if (!data.hw_connected[hw]) continue;
		uint32_t buttons = data.hw_buttons_h[hw];

		if (hw == INPUT_HW_CLASSIC || hw == INPUT_HW_WUPC || hw == INPUT_HW_DRC)
		{
			const uint32_t a = buttons & INPUT_BTN_A;
			const uint32_t b = buttons & INPUT_BTN_B;
			buttons &= ~(INPUT_BTN_A | INPUT_BTN_B);
			if (a) buttons |= INPUT_BTN_B;
			if (b) buttons |= INPUT_BTN_A;
		}
		held |= buttons;
	}
	return held;
}

uint32_t StandardSideways(unsigned short pad)
{
	if (!controller[pad]) return 0;
	const InputPadData& data = controller[pad]->getPadData();
	uint32_t J = 0;

	// A Wii Remote with a Nunchuk is not held sideways
	if (data.hw_connected[INPUT_HW_NUNCHUK]) return 0;

	// Read directly from isolated Wiimote state
	uint32_t wp = data.hw_buttons_h[INPUT_HW_WIIMOTE];

	if (wp & INPUT_BTN_RIGHT) J |= VBA_UP;
	else if (wp & INPUT_BTN_LEFT) J |= VBA_DOWN;
	if (wp & INPUT_BTN_UP) J |= VBA_LEFT;
	else if (wp & INPUT_BTN_DOWN) J |= VBA_RIGHT;

	if (wp & INPUT_BTN_PLUS) J |= VBA_BUTTON_START;
	if (wp & INPUT_BTN_MINUS) J |= VBA_BUTTON_SELECT;
	if (wp & INPUT_BTN_1) J |= VBA_BUTTON_B;
	if (wp & INPUT_BTN_2) J |= VBA_BUTTON_A;

	if (cartridgeType == CARTRIDGE_GBA) {
		if (wp & INPUT_BTN_A) J |= VBA_BUTTON_R;
		if (wp & INPUT_BTN_B) J |= VBA_BUTTON_L;
	}
	return J;
}

uint32_t StandardClassic(unsigned short pad)
{
	if (!controller[pad]) return 0;
	const InputPadData& data = controller[pad]->getPadData();
	uint32_t J = 0;

	// Read the Classic Controller, Pro Controller and GamePad as one
	uint32_t wp = ClassicStyleHeld(data);

	if (wp & INPUT_BTN_RIGHT) J |= VBA_RIGHT;
	else if (wp & INPUT_BTN_LEFT) J |= VBA_LEFT;
	if (wp & INPUT_BTN_UP) J |= VBA_UP;
	else if (wp & INPUT_BTN_DOWN) J |= VBA_DOWN;

	if (wp & INPUT_BTN_PLUS) J |= VBA_BUTTON_START;
	if (wp & INPUT_BTN_MINUS) J |= VBA_BUTTON_SELECT;
	if ((wp & INPUT_TRIGGER_L) || (wp & INPUT_TRIGGER_ZL)) J |= VBA_BUTTON_L;
	if ((wp & INPUT_TRIGGER_R) || (wp & INPUT_TRIGGER_ZR)) J |= VBA_BUTTON_R;

	if (wp & INPUT_BTN_A) J |= VBA_BUTTON_A;
	if (wp & INPUT_BTN_B) J |= VBA_BUTTON_B;

	return J;
}

GameInputFn CurrentGameInput()
{
	switch (RomIdCode & 0xFFFFFF) {
		// Zelda
		case ZELDA1:
			return Zelda1Input;
		case ZELDA2:
			return Zelda2Input;
		case ALINKTOTHEPAST:
			return ALinkToThePastInput;
		case LINKSAWAKENING:
			return LinksAwakeningInput;
		case ORACLEOFAGES:
			return OracleOfAgesInput;
		case ORACLEOFSEASONS:
			return OracleOfSeasonsInput;
		case MINISHCAP:
			return MinishCapInput;

		// Metroid
		case METROID0:
			return MetroidZeroInput;
		case METROID1:
			return Metroid1Input;
		case METROID2:
			return Metroid2Input;
		case METROID4:
			return MetroidFusionInput;

		// TMNT
		case TMNT1:
			return TMNT1Input;
		case TMNT2:
			return TMNT2Input;
		case TMNT3:
			return TMNT3Input;
		case TMNTGBA:
			return TMNTGBAInput;
		case TMNTGBA2:
			return TMNTGBA2Input;
		case TMNT:
			return TMNTInput;

		// Medal Of Honor
		case MOHUNDERGROUND:
			return MohUndergroundInput;
		case MOHINFILTRATOR:
			return MohInfiltratorInput;

		// Harry Potter
		case HARRYPOTTER1GBC:
			return HarryPotter1GBCInput;
		case HARRYPOTTER2GBC:
			return HarryPotter2GBCInput;
		case HARRYPOTTER1:
			return HarryPotter1Input;
		case HARRYPOTTER2:
			return HarryPotter2Input;
		case HARRYPOTTER3:
			return HarryPotter3Input;
		case HARRYPOTTER4:
			return HarryPotter4Input;
		case HARRYPOTTER5:
			return HarryPotter5Input;

		// Mario
		case MARIO1CLASSIC:
		case MARIO2CLASSIC:
			return Mario1ClassicInput;
		case MARIO1DX:
			return Mario1DXInput;
		case MARIO2ADV:
			return Mario2Input;
		case MARIO3ADV:
			return Mario3Input;
		case MARIOWORLD:
			return MarioWorldInput;
		case YOSHIISLAND:
			return YoshiIslandInput;
		case MARIOLAND1:
			return MarioLand1Input;
		case MARIOLAND2:
			return MarioLand2Input;
		case YOSHIUG:
			return UniversalGravitationInput;

		// Mario Kart
		case MARIOKART:
			return MarioKartInput;

		// Lego Star Wars
		case LSW1:
			return LegoStarWars1Input;
		case LSW2:
			return LegoStarWars2Input;

		// Star Wars
		case SWOBIWAN:
			return SWObiWanInput;
		case SWJPB:
			return SWJediPowerBattlesInput;
		case SWEP2:
			return SWEpisode2Input;
		case SWEP3:
			return SWEpisode3Input;
		case SWEP4:
			return SWEpisode4Input;
		case SWEP5:
			return SWEpisode5Input;
		case SWEP6:
			return SWEpisode6Input;
		case SWTRILOGY:
			return SWTrilogyInput;
		case SWNDA:
			return SWNDAInput;
		case SWYODA:
			return SWYodaStoriesInput;

		// Mortal Kombat
		case MK1:
			return MK1Input;
		case MK12:
			return MK12Input;
		case MK2:
			return MK2Input;
		case MK3:
			return MK3Input;
		case MK4:
			return MK4Input;
		case MKA:
			return MKAInput;
		case MKDA:
			return MKDAInput;
		case MKTE:
			return MKTEInput;

		// WarioWare
		case TWISTED:
			return TwistedInput;

		// Kirby
		case KIRBYTNT:
		case KIRBYTNTJ:
			return KirbyTntInput;

		// Boktai
		case BOKTAI1:
			return BoktaiInput;
		case BOKTAI2:
		case BOKTAI3:
			return Boktai2Input;

		// One Piece
		case ONEPIECE:
			return OnePieceInput;

		// Lord of the Rings
		case HOBBIT:
			return HobbitInput;
		case LOTR1:
			return FellowshipOfTheRingInput;
		case LOTR2:
		case LOTR3:
			return ReturnOfTheKingInput;

		// Castlevania
		case CVADVENTURE:
			return CastlevaniaAdventureInput;
		case CVBELMONT:
			return CastlevaniaBelmontInput;
		case CVLEGENDS:
			return CastlevaniaLegendsInput;
		case CVCIRCLEMOON:
		case CVHARMONY:
		case CVARIA:
			return CastlevaniaCircleMoonInput;

		case KIDDRACULA:
			return KidDraculaInput;
	}
	return nullptr;
}

bool GameHasWiiControls()
{
	return CurrentGameInput() != nullptr;
}

bool WiiControlsOverrideActive()
{
	return EmuSettings.wiiControls && GameHasWiiControls();
}

/****************************************************************************
 * DecodeJoy
 *
 * Reads the STATE (not changes) from a controller and reports
 * this STATE (not changes) to VBA
 ****************************************************************************/
// hold Start + Z on a GameCube pad for the menu; what the game sees of the pad's buttons this frame
static GcMenuCombo gcMenuCombo[4];
static uint32_t gcHeld[4];

static uint32_t DecodeJoy(unsigned short pad)
{
	if (!controller[pad]) return 0;
	const InputPadData& data = controller[pad]->getPadData();

	CursorX = data.cursor_x;
	CursorY = data.cursor_y;
	CursorValid = data.validPointer;

	// check for games that should have special Wii controls
	if (EmuSettings.wiiControls) {
		const GameInputFn gameInput = CurrentGameInput();
		if (gameInput)
			return gameInput(pad);
	}

	// Get baseline movement (translates unified Analog Sticks to VBA directions)
	uint32_t J = StandardMovement(pad);

	// Evaluate Standard Buttons
	for (int i = 0; i < 10; ++i)
	{
		bool button_pressed = false;

		// Check if ANY connected hardware matches the mapping (WiiFlow's mapping for this game,
		// if it gave one for the hardware)
		for (uint32_t hw = 0; hw < INPUT_HW_MAX; hw++)
		{
			if (!data.hw_connected[hw] || GameSkipHw(data, hw)) continue;
			uint32_t held = GameHeld(data, hw, hw == INPUT_HW_GAMECUBE ? gcHeld[pad] : data.hw_buttons_h[hw]);

			if (GameControlHeld(held, hw, i, btnmap[hw][i])) {
				button_pressed = true;
				break;
			}
		}

		if (button_pressed) {
			J |= vbapadmap[i];
		}
	}

	return J;
}

// The menu: Home (Wii Remote, Classic Controller; PS on a DS4), or Start + Z held for 1 s on a GameCube
// pad. Nothing else opens it.
bool isMenuRequested()
{
	bool menu = false;
	for(int i=0; i<4; i++) {
		gcHeld[i] = 0;
		if (!controller[i]) continue;
		const InputPadData& pad = controller[i]->getPadData();

		if (pad.buttons_h & INPUT_BTN_HOME)
			menu = true;
		if (pad.hw_connected[INPUT_HW_GAMECUBE])
			gcHeld[i] = gcMenuCombo[i].filter(pad.hw_buttons_h[INPUT_HW_GAMECUBE], INPUT_BTN_PLUS, INPUT_TRIGGER_ZR, &menu);
		else
			gcMenuCombo[i].reset();
	}
	return menu;
}

static int GetPlayerChan(int pad)
{
	for(int i=3; i >= 0; i--) {
		if(playerMapping[i] == pad) {
			return i;
		}
	}
	return pad;
}

uint32_t GetJoy(int pad)
{
	// request to go back to menu
	if (isMenuRequested())
	{
		appRequest = AppRequest::MENU;
		return 0;
	}

	int chan = GetPlayerChan(pad);

	uint32_t J = DecodeJoy(chan);
	// No controller speeds the game up: Turbo Mode is gone, and what the per-game Wii control
	// schemes press as speed-up never reaches the emulator
	J &= ~VBA_SPEED;
	// don't allow up+down or left+right
	if ((J & 48) == 48)
		J &= ~16;
	if ((J & 192) == 192)
		J &= ~128;

	return J;
}
