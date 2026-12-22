// Virtua Tennis (Sega NAOMI, 1999) and Virtua Tennis 2 (2001): what the NAOMI recompilation base
// needs to know about the two games of this program. Each is a title with its own Profile (ROM
// set, ROM board, cheats); the launcher switches between them. Both share the program, the native
// widescreen (16:9 cameras with the HUD and the menus kept 4:3) and the stretched title screen.
#include "vnba/game/vnba_game.h"
#include "types.h"
#include "cfg/option.h"
#include "hw/mem/addrspace.h"
#include "hw/sh4/sh4_mem.h"	// mem_b
#include "hw/maple/maple_devs.h"	// NAOMI_*_KEY
#include "hw/pvr/ta_ctx.h"	// Vertex, PolyParam
#include "hw/pvr/ta_structs.h"	// ListType_*
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>

// the renderer's 2D adjustments for a stretched 4:3 frame
extern float vnba_sprite_squeeze, vnba_sprite_keep_z;
extern bool vnba_sprite_fill_edges, vnba_sprite_keep_fullscreen;
extern void (*vnba_poly_hook)(Vertex *v, u32 count, u32 listType, PolyParam *pp);
extern bool (*vnba_sprite_hook)(const Vertex *quad, u32 listType);
extern void (*vnba_ta_frame_hook)(bool end);

namespace {

using namespace vnba::game;

// ---- Virtua Tennis / Power Smash: M2 ROM board with the 315-5881 decryption chip
const RomFile k_vtennis[] = {
	{ "epr-22927.ic22", 0x0000000, 0x0400000, 0x89781723 },
	{ "mpr-22916.ic1",  0x0800000, 0x0800000, 0x903873e5 },
	{ "mpr-22917.ic2",  0x1000000, 0x0800000, 0x5f020fa6 },
	{ "mpr-22918.ic3",  0x1800000, 0x0800000, 0x3c3bf533 },
	{ "mpr-22919.ic4",  0x2000000, 0x0800000, 0x3d8dd003 },
	{ "mpr-22920.ic5",  0x2800000, 0x0800000, 0xefd781d4 },
	{ "mpr-22921.ic6",  0x3000000, 0x0800000, 0x79e75be1 },
	{ "mpr-22922.ic7",  0x3800000, 0x0800000, 0x44bd3883 },
	{ "mpr-22923.ic8",  0x4000000, 0x0800000, 0x9ebdf0f8 },
	{ "mpr-22924.ic9",  0x4800000, 0x0800000, 0xecde9d57 },
	{ "mpr-22925.ic10", 0x5000000, 0x0800000, 0x81057e42 },
	{ "mpr-22926.ic11", 0x5800000, 0x0800000, 0x57eec89d },
};
const RomSet kSetsVt1[] = {
	{ "vtennis", "Virtua Tennis / Power Smash", k_vtennis, (int)std::size(k_vtennis) },
};

// ---- Virtua Tennis 2 / Power Smash 2 (cartridge): M1 ROM board, mask ROMs in word pairs
constexpr RomLoad IW = RomLoad::InterleavedWord;
const RomFile k_vtenis2c[] = {
	{ "epr-22327a.ic11", 0x0000000, 0x400000, 0xe949004c },
	{ "mpr-22307.ic17s", 0x1000000, 0x800000, 0x57fbe9b6, IW },
	{ "mpr-22308.ic18",  0x1000002, 0x800000, 0xb4ef74cc, IW },
	{ "mpr-22309.ic19s", 0x2000000, 0x800000, 0x383f6f3f, IW },
	{ "mpr-22310.ic20",  0x2000002, 0x800000, 0xc04acbf7, IW },
	{ "mpr-22311.ic21s", 0x3000000, 0x800000, 0xe57476cd, IW },
	{ "mpr-22312.ic22",  0x3000002, 0x800000, 0x51891cac, IW },
	{ "mpr-22313.ic23s", 0x4000000, 0x800000, 0x76270364, IW },
	{ "mpr-22314.ic24",  0x4000002, 0x800000, 0x0195d6ac, IW },
	{ "mpr-22315.ic25s", 0x5000000, 0x800000, 0x445b25f1, IW },
	{ "mpr-22316.ic26",  0x5000002, 0x800000, 0xb1a8bbc0, IW },
	{ "mpr-22317.ic27s", 0x6000000, 0x800000, 0xaf91a715, IW },
	{ "mpr-22318.ic28",  0x6000002, 0x800000, 0xe0bf8af7, IW },
	{ "mpr-22319.ic29",  0x7000000, 0x800000, 0x74e84e25, IW },
	{ "mpr-22320.ic30s", 0x7000002, 0x800000, 0xa72476ea, IW },
	{ "mpr-22321.ic31",  0x8000000, 0x800000, 0x1fb0e68f, IW },
	{ "mpr-22322.ic32s", 0x8000002, 0x800000, 0xe17c37b9, IW },
	{ "mpr-22323.ic33",  0x9000000, 0x800000, 0xd65e804a, IW },
	{ "mpr-22324.ic34s", 0x9000002, 0x800000, 0xd3acb944, IW },
	{ "copy",            0x0400000, 0xc00000, 0, RomLoad::Copy, 0x1000000 },	// the program EPROM's window
};
const RomSet kSetsVt2[] = {
	{ "vtenis2c", "Virtua Tennis 2 / Power Smash 2", k_vtenis2c, (int)std::size(k_vtenis2c) },
};

// the whole BIOS image is kept in the boot snapshot (2 MB compress well)
const BiosWindow kBiosWindows[] = { { 0x000000, 0x200000 } };

// two buttons (shot, lob), the joystick, start and the cabinet switches
const Button kButtons[] = {
	{ NAOMI_BTN0_KEY, "SHOT" }, { NAOMI_BTN1_KEY, "LOB" },
	{ NAOMI_UP_KEY, "" }, { NAOMI_DOWN_KEY, "" }, { NAOMI_LEFT_KEY, "" }, { NAOMI_RIGHT_KEY, "" },
	{ NAOMI_START_KEY, "" },
	{ NAOMI_COIN_KEY, "" }, { NAOMI_TEST_KEY, "" }, { NAOMI_SERVICE_KEY, "" },
};

// Score struct: points index (0 = 0, 1 = 15, 2 = 30, 3 = 40) of the player and of the rival. The
// secret rivals (Master in VT1, King in VT2) need an Arcade run on Normal without losing a game
// and without continues: keeping the rival at 0 makes that easy.
const Cheat kCheatsVt1[] = {
	{ "El rival no puede puntuar (desbloquea a Master)", "Rival can't score (unlocks Master)", 0x00305E20, 0, 4, false },
	{ "Empieza cada juego con 40", "Start every game at 40", 0x00305E1C, 3, 4, false },
};
const Cheat kCheatsVt2[] = {
	{ "El rival no puede puntuar (desbloquea a King)", "Rival can't score (unlocks King)", 0x0023D25C, 0, 4, false },
	{ "Empieza cada juego con 40", "Start every game at 40", 0x0023D258, 3, 4, false },
};

// ---- native widescreen -----------------------------------------------------------------------
// Every 3D camera of both games is set up from a literal pool holding the far plane (3000, or 300
// for the player-select cameras), the near plane (0.3) and the aspect ratio 4/3, in various orders
// (the VT2 match camera at 0x0C026ED8, plus replay, attract, close-up and menu cameras). With 16/9
// there the game projects and culls a Hor+ 16:9 view itself (net, crowd and players stay visible
// at the sides); the 4:3 frame is stretched to 16:9 and the 2D (HUD, menus) squeezed back to 4:3.
// The program area is scanned every other frame: pools (re)written later are patched too.
constexpr u32 PROG_START = 0x0C020000, PROG_END = 0x0C420000;
bool wide;

void patchCameras()
{
	constexpr u32 FAR_3000 = 0x453B8000, FAR_300 = 0x43960000;
	const float w = 16.f / 9.f;
	u32 wideBits;
	memcpy(&wideBits, &w, 4);
	for (u32 a = PROG_START + 8; a + 12 < PROG_END; a += 4) {
		u32 aspect;
		memcpy(&aspect, &mem_b[a & 0x01FFFFFF], 4);
		if ((aspect & 0xFFFFFFF0) != 0x3FAAAAA0)	// ~4/3
			continue;
		bool camera = false;
		for (int j = -1; j <= 5 && !camera; j++) {
			if (j == 2)
				continue;
			u32 v;
			memcpy(&v, &mem_b[(a - 8 + j * 4) & 0x01FFFFFF], 4);
			camera = v == FAR_3000 || v == FAR_300;
		}
		if (camera)
			addrspace::write32(a, wideBits);	// through the bus: write protection re-checks the page
	}
}

unsigned frames;
void frameTick()
{
	if (wide && (frames++ & 1) == 0)
		patchCameras();
}

// The title screen (VT1) is a 2D picture made of tiles that must simply be stretched to 16:9:
// opaque background tiles at depth 2.2222 (translucent while it fades in). They are sent after the
// logo, so the decision of the previous frame is used (one frame late rather than a squeezed logo).
// An opaque full-screen layer in front of the title (the parental notice is drawn over a black
// layer while the title is still being sent) makes it a 4:3 screen again.
bool stretchFrame, titleSeen, titleHidden, titlePrev;

void frameHook(bool end)
{
	if (!end) {
		stretchFrame = titlePrev;
		titleSeen = titleHidden = false;
	}
	else
		titlePrev = titleSeen && !titleHidden;
}

bool spriteHook(const Vertex *cv, u32 listType)
{
	if ((listType == ListType_Opaque || listType == ListType_Translucent) && std::fabs(cv[0].z - 2.22222f) < 0.0005f
			&& std::fabs(cv[2].x - cv[0].x) + std::fabs(cv[1].x - cv[0].x) >= 200.f) {
		stretchFrame = true;	// title background tiles
		titleSeen = true;
	}
	else if (stretchFrame && listType == ListType_Opaque && cv[0].z > 2.3f) {
		float minx = cv[0].x, maxx = cv[0].x, miny = cv[0].y, maxy = cv[0].y;
		for (int i = 1; i < 4; i++) {
			minx = std::min(minx, cv[i].x); maxx = std::max(maxx, cv[i].x);
			miny = std::min(miny, cv[i].y); maxy = std::max(maxy, cv[i].y);
		}
		if (minx <= 1.f && maxx >= 639.f && miny <= 1.f && maxy >= 479.f) {
			stretchFrame = false;
			titleSeen = false;
			titleHidden = true;
		}
	}
	return stretchFrame;	// leave the picture as the game drew it
}

// The HUD and the menus of both games also use ordinary polygons (score panels, speed meter,
// player-select frames) drawn at a constant depth: squeezed like the sprites so the whole 2D
// layer keeps its 4:3 proportions.
void wsPolyHook(Vertex *v, u32 count, u32 listType, PolyParam *pp)
{
	if (stretchFrame)
		return;
	const float z = v[0].z;
	float minx = v[0].x, maxx = v[0].x, miny = v[0].y, maxy = v[0].y;
	for (u32 i = 1; i < count; i++) {
		if (std::fabs(v[i].z - z) > z * 1e-4f)
			return;		// not flat: 3D
		minx = std::min(minx, v[i].x); maxx = std::max(maxx, v[i].x);
		miny = std::min(miny, v[i].y); maxy = std::max(maxy, v[i].y);
	}
	// full-screen layers drawn through the 3D camera (VT1 attract blur / grey fade: flat quads
	// sized for the 4:3 view) cover only the middle 3/4 with the 16:9 camera: widened back
	if (miny <= 1.f && maxy >= 479.f && std::fabs((minx + maxx) * 0.5f - 320.f) < 2.f
			&& minx > 1.f && maxx - minx >= 640.f * vnba_sprite_squeeze - 8.f) {
		for (u32 i = 0; i < count; i++)
			v[i].x = 320.f + (v[i].x - 320.f) / vnba_sprite_squeeze;
		return;
	}
	// flat polygons are 2D: the HUD (constant depth >= 1) and the menus (player select: frames,
	// boxes and panels at ~0.0025); the 3D scene never produces polygons of constant depth
	if (minx <= 1.f && maxx >= 639.f)
		return;		// full-screen 2D layer (fade)
	for (u32 i = 0; i < count; i++)
		v[i].x = 320.f + (v[i].x - 320.f) * vnba_sprite_squeeze;
}

void applyPatches(Widescreen mode)
{
	wide = mode != Widescreen::Off;
	stretchFrame = titleSeen = titleHidden = titlePrev = false;
	if (!wide) {
		vnba_poly_hook = nullptr;
		vnba_sprite_hook = nullptr;
		vnba_ta_frame_hook = nullptr;
		vnba_sprite_keep_fullscreen = false;
		vnba_sprite_squeeze = 1.f;
		vnba_sprite_fill_edges = false;
		config::Widescreen.override(false);
		config::ScreenStretching.override(100);
		return;
	}
	config::Widescreen.override(false);	// the game renders the wide view itself
	config::ScreenStretching.override(133);	// 4:3 frame -> 16:9 display
	vnba_sprite_squeeze = 0.75f;
	vnba_sprite_fill_edges = true;
	vnba_sprite_keep_z = 0.f;
	vnba_sprite_keep_fullscreen = true;
	vnba_poly_hook = wsPolyHook;
	vnba_sprite_hook = spriteHook;
	vnba_ta_frame_hook = frameHook;
	patchCameras();
}

extern const Profile kVt1, kVt2;
const Profile *const kTitles[] = { &kVt1, &kVt2 };

// names from vt/game.env (NAOMI_GAME_*); the program, the releases and the builder are shared
#define VT_COMMON_PROGRAM \
	PROG_START + 0x1000, PROG_START, PROG_END, kBiosWindows, (int)std::size(kBiosWindows), \
	kButtons, (int)std::size(kButtons), 0, \
	NAOMI_GAME_REPO, NAOMI_GAME_PKG "-win64.zip", NAOMI_GAME_PKG "-linux-x64.tar.gz", \
	"CONSTRUIR_JUEGO.bat", "build_game.sh"

const Profile kVt1 = {
	"vtennis", NAOMI_GAME_TITLE, "Virtua Tennis Recomp", { "VIRTUA", "TENNIS" }, 0,
	{ 0xF7E04A, 0x2E9E4F }, 0, NAOMI_GAME_EXE,
	"vtennis.zip", kSetsVt1, (int)std::size(kSetsVt1), 0x06000000,
	NAOMI_GAME_BIOS_ZIP, kNaomiBios, kNaomiBiosCount, kNaomiBiosSize,
	// the program image: 4 MB from 0x0C020000 (the same in both cartridges), entry 0x0C021000
	VT_COMMON_PROGRAM,
	kCheatsVt1, (int)std::size(kCheatsVt1), true, applyPatches, nullptr, frameTick, nullptr,
	nullptr, 0,
	kTitles, (int)std::size(kTitles), "Sega / Hitmaker, 1999",
	Board::M2Crypt, 0x2803eb15,
	true,	// the attract blur draws its render to texture: with threaded rendering it is only right when read back from VRAM
};
const Profile kVt2 = {
	"vtenis2c", NAOMI_GAME_TITLE, "Virtua Tennis Recomp", { "VIRTUA", "TENNIS 2" }, 0,
	{ 0xF7E04A, 0x2E9E4F }, 0, NAOMI_GAME_EXE,
	"vtenis2c.zip", kSetsVt2, (int)std::size(kSetsVt2), 0x0a000000,
	NAOMI_GAME_BIOS_ZIP, kNaomiBios, kNaomiBiosCount, kNaomiBiosSize,
	VT_COMMON_PROGRAM,
	kCheatsVt2, (int)std::size(kCheatsVt2), true, applyPatches, nullptr, frameTick, nullptr,
	nullptr, 0,
	kTitles, (int)std::size(kTitles), "Sega / Hitmaker, 2001",
	Board::M1, 0x2d2d4743,
	false,
};

} // namespace

namespace vnba::game {

const Profile& profile()
{
	return *kTitles[std::clamp(titleIndex(), 0, (int)std::size(kTitles) - 1)];
}

} // namespace vnba::game
