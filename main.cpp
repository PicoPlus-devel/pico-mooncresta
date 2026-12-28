/*
 * picoMoonCresta - Moon Cresta (Nichibutsu, 1980) arcade emulator for RP2350
 * boards.
 *
 * Boots the pico_shared framework, loads the ROM set from the SD card and runs
 * the emulated board (mooncresta/) one frame per display frame. The core is
 * plain C shared with the host harness in hosttest/; this file wires it to the
 * display, audio and controller drivers and to the settings menu.
 *
 * Like picoPhoenix and picoOutRun, and unlike the console emulators, there is
 * no ROM browser:
 *   - the board boots straight into the game; menu() is never called and only
 *     the settings menu (SELECT + START, or SELECT alone without a game) is
 *     used.
 *   - the ROM set is read from ROMDIR: MAME's mooncrst.zip as is, or its files
 *     unzipped. When it is missing or incomplete, an error screen names the
 *     missing files.
 *
 * Moon Cresta is a vertical game. The Tate mode setting chooses between the
 * picture turned upright for a normal monitor (default) and the unrotated
 * raster for a monitor turned on its side; see mooncresta/mooncresta.h. Upright,
 * HSTX shows all 256 rows of the picture, scaled to the screen height by the
 * video driver; PicoDVI leaves rows out to fit its 240 (see "Framebuffer
 * access").
 */

#include <cstdio>
#include <cstring>

#include "pico/stdlib.h"
#include "hardware/vreg.h"
#include "hardware/watchdog.h"

#include "ff.h"
#include "tusb.h"

#include "FrensHelpers.h"
// pico-bootLoader attract mode may start this application when its set is on the card
// (bootloader builds only, see pico_shared/attract.h).
FRENS_ATTRACT_DIRS("/roms/arcade/MOONCRESTA");
#include "FrensFonts.h"
#include "arcade_ui.h"
#include "gamepad.h"
#include "gpio_gamepad.h"
#include "menu.h"
#include "menu_settings.h"
#include "nespad.h"
#include "settings.h"
#include "vumeter.h"
#include "wiipad.h"

#include "mooncresta.h"
#include "romload.h"
#include "dipfile.h"

// The emulated machine is light: a Z80 at 3.07 MHz, a tilemap, eight sprites
// and a few sound circuits. The standard 252 MHz clock (10x the 640x480 pixel
// clock) leaves most of core0 idle.
#define MOONCRESTA_CLOCKFREQ_KHZ 252000

// Must be a power of two (util::RingBuffer asserts it). It holds the audio
// cushion (see pushAudio()) plus a whole frame of 735 samples. The I2S ring of
// pico_shared is given the same size in CMakeLists.txt.
#define AUDIOBUFFERSIZE 2048

#define SAMPLERATE 44100
#define SAMPLES_PER_FRAME (SAMPLERATE / 60) // 735

#define ROMDIR "/roms/arcade/MOONCRESTA"

// Output gains in Q8 (256 = unity). The game's sound peaks at about 2/3 of
// full scale, which is too loud next to the other emulators of this family, so
// HDMI audio (HSTX and PicoDVI) gets half the level. The I2S DAC drives the
// amplifier or headphones directly, with no volume stage after it, and was still
// too loud at half: it gets a quarter (-12 dB), as in pico-galagino.
#ifndef DVI_AUDIO_GAIN_Q8
#define DVI_AUDIO_GAIN_Q8 128
#endif
#ifndef EXT_AUDIO_GAIN_Q8
#define EXT_AUDIO_GAIN_Q8 64
#endif

static uint32_t CPUFreqKHz = MOONCRESTA_CLOCKFREQ_KHZ;

static mcr_roms_t roms;
static mcr_t machine;
static mcr_gfx_t gfx;
static int16_t audioBuf[SAMPLES_PER_FRAME];

static bool haveRoms = false;
static uint32_t romsFound = 0;
static bool showSettings = false;
static uint32_t fps = 0;
static uint64_t lastFrameUs = 0;

// ---------------------------------------------------------------------------
// Settings menu wiring.
//
// Positional, indexed by MenuSettingsIndex - append only, never reorder.
// 1 = shown, 0 = hidden, -1 = never shown. 0 and -1 differ only for Exit, Save/
// Restore state and Reset, which the in-game menu shows unless they are -1.
// C++ designated initializers may not skip members, so every entry up to the
// last one used is listed.
// ---------------------------------------------------------------------------
int8_t g_settings_visibility_mooncresta[MOPT_COUNT] = {
    [MOPT_EXIT_GAME] = -1,                         // nowhere to exit to: there is no ROM browser
    [MOPT_RESET_GAME] = 1,                         // only while the game runs, see processPerFrame()
    [MOPT_REBOOT_TO_LOADER] = BOOTLOADER_BUILD,    // return to the bootloader's picker
    [MOPT_SAVE_RESTORE_STATE] = -1,                // no save states
    [MOPT_SCREENMODE] = HSTX,                      // PicoDVI has only one: no scanlines
    [MOPT_SCANLINES] = 0,                          // covered by the screen modes
    [MOPT_SCANLINE_TYPE] = HSTX,
    [MOPT_FPS_OVERLAY] = 1,
    [MOPT_AUDIO_ENABLE] = 1,
    [MOPT_FRAMESKIP] = 0,
    [MOPT_DISPLAY_MODE] = HSTX && ENABLEDVI,
    [MOPT_EXTERNAL_AUDIO] = EXT_AUDIO_IS_ENABLED,
    [MOPT_FONT_COLOR] = 1,
    [MOPT_FONT_BACK_COLOR] = 1,
    [MOPT_FRUITJAM_VUMETER] = ENABLE_VU_METER,
    [MOPT_VOLUME_CONTROL] = FRENS_VOLUME_CONTROL,
    [MOPT_DMG_PALETTE] = 0,                        // Game Boy
    [MOPT_BORDER_MODE] = 0,                        // Game Boy
    [MOPT_RAPID_FIRE_ON_A] = 1,                    // NES A: fire as well
    [MOPT_RAPID_FIRE_ON_B] = 1,                    // NES B: fire
    [MOPT_AUTO_INSERT_FDS_DISK_A] = 0,             // Famicom Disk System
    [MOPT_AUTO_SWAP_FDS_DISK] = 0,                 // Famicom Disk System
    [MOPT_FDS_DISK_SWAP] = 0,                      // Famicom Disk System
    [MOPT_OVERCLOCK] = 0,                          // ROM browser only, and not needed
    [MOPT_FM_AUDIO] = 0,                           // Master System YM2413
    [MOPT_ENTER_BOOTSEL_MODE] = 1,
    [MOPT_CONTROLLER_TEST] = 1,
    [MOPT_RECENT_GAMES] = 0,                       // ROM browser only
    [MOPT_USB_DRIVE_MODE] = 0,                     // shown regardless: FRENS_FORCE_USB_MSC_IN_SETTINGS
    [MOPT_CASSETTE] = 0,                           // TI-99/4A
    [MOPT_DISK] = 0,                               // TI-99/4A
    [MOPT_SERIAL_KEYBOARD] = 0,                    // TI-99/4A
    [MOPT_SPRITE_LIMIT] = 0,                       // NES
    [MOPT_MENU_OVERSCAN] = 0,                      // shown regardless: listed below the menu colors
    [MOPT_GENESIS_PAD] = 0,                        // Genesis
    [MOPT_NES_PALETTE] = 0,                        // NES
    [MOPT_BUTTON_LAYOUT] = 1,                      // NES or SNES: pads with four face buttons
    [MOPT_TATE_MODE] = 1,                          // Moon Cresta is a vertical game
    [MOPT_DISABLE_PSRAM] = 0,
    [MOPT_DATE_TIME] = 0,                          // ROM browser only
    [MOPT_TEAR_FREE] = 0,
    [MOPT_REBOOT] = 0,                             // shown regardless
    [MOPT_BOX_ART] = 0,                            // ROM browser only
    [MOPT_MENU_TUNE] = 1,                          // no ROM browser that offers it
};

// The 8:7 modes stretch NES pixels; Moon Cresta has square-ish pixels, so only
// the 1:1 modes are offered.
// PicoDVI has no scanlines: on the upright picture (Tate mode off) they do not
// display well.
const uint8_t g_available_screen_modes_mooncresta[] = {
    0, // SCANLINE_8_7
    0, // NOSCANLINE_8_7
    HSTX, // SCANLINE_1_1
    1,    // NOSCANLINE_1_1
};

// ---------------------------------------------------------------------------
// Framebuffer access: the one place the two video back-ends differ.
// Both are a contiguous 16-bit buffer, RGB555 on HSTX and RGB444 on PicoDVI,
// of 320x240 pixels. Except on HSTX with Tate off: there the canvas is as tall
// as the picture, TALL_W x 256, and the driver scales its rows to the 480
// lines of the display (hstx_setFrameSize), so no row is left out. The picture
// sits in the middle, between columns that hold the FPS counter. It fits in
// the same memory.
// ---------------------------------------------------------------------------
#if HSTX
#define TALL_W 256
static_assert(TALL_W * MCR_RAW_WIDTH <= SCREENWIDTH * SCREENHEIGHT, "the tall canvas must fit the framebuffer");
#endif
static int fbWidth = SCREENWIDTH; // the canvas, and its stride

// Switches between the 320x240 canvas and the tall one. Returns true when it
// changed, which leaves the screen black.
static bool setTallCanvas(bool tall)
{
#if HSTX
    const int w = tall ? TALL_W : SCREENWIDTH;
    if (w == fbWidth)
        return false;
    // read with the other stride, the old picture would show as noise
    memset(hstx_getframebuffer(), 0, SCREENWIDTH * SCREENHEIGHT * sizeof(uint16_t));
    if (!(tall ? hstx_setFrameSize(TALL_W, MCR_RAW_WIDTH) : hstx_setFrameSize(SCREENWIDTH, SCREENHEIGHT)))
        panic("hstx_setFrameSize failed\n");
    fbWidth = w;
    return true;
#else
    (void)tall;
    return false;
#endif
}

// The 320x240 canvas for the settings menu, with the picture of the game on it:
// it stays visible behind the menu. Right after the display has shown a whole
// picture: this takes about as long as it is blanked then, a millisecond.
static void menuCanvas()
{
#if HSTX
    if (fbWidth == SCREENWIDTH)
        return;
    Frens::waitForVSync();
    if (!hstx_setFrameSize(SCREENWIDTH, SCREENHEIGHT))
        panic("hstx_setFrameSize failed\n");
    ArcadeUi::toMenuCanvas((uint16_t *)hstx_getframebuffer(), TALL_W, MCR_RAW_WIDTH);
    fbWidth = SCREENWIDTH;
#endif
}

static inline uint16_t *fbLine(int line)
{
#if HSTX
    return hstx_getlineFromFramebuffer(line);
#else
    return &Frens::framebuffer[line * SCREENWIDTH];
#endif
}

static inline uint16_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
    return FRENS_RGB(r, g, b); // RGB555 (HDMI, LCD) or RGB444 (PicoDVI)
}

// ---------------------------------------------------------------------------
// Text on the framebuffer, for the FPS overlay; the page without a game is
// pico_shared's (arcade_ui.h), in the graphical menu's look.
// ---------------------------------------------------------------------------
// col/row in 8x8 cells of the canvas (40x30 on the 320x240 one); col < 0
// centres the text.
static void overlayText(int col, int row, const char *s, uint16_t fg, uint16_t bg)
{
    const int cols = fbWidth / FONT_CHAR_WIDTH;
    const int len = (int)strlen(s);
    if (col < 0)
        col = (len < cols) ? (cols - len) / 2 : 0;
    for (int i = 0; i < len && col + i < cols; i++)
    {
        char c = s[i];
        if (c < FONT_FIRST_ASCII || c >= FONT_FIRST_ASCII + FONT_N_CHARS)
            c = ' ';
        for (int line = 0; line < FONT_CHAR_HEIGHT; line++)
        {
            uint16_t *dst = fbLine(row * FONT_CHAR_HEIGHT + line) + (col + i) * FONT_CHAR_WIDTH;
            // leftmost pixel in the low bit
            char slice = getcharslicefrom8x8font(c, line);
            for (int bit = 0; bit < FONT_CHAR_WIDTH; bit++, slice >>= 1)
                *dst++ = (slice & 1) ? fg : bg;
        }
    }
}

static const char NO_GAME_MORE[] = ", with USB drive mode"; // after "SELECT Settings"

static void drawErrorScreen(bool sdOk)
{
    char buf[48];
    int row = 3;

    setTallCanvas(false); // the page is drawn on the 320x240 canvas
    ArcadeUi::page("picoMoonCresta");
    ArcadeUi::settingsLine(NO_GAME_MORE);
    if (!sdOk)
    {
        ArcadeUi::text(1, row++, "No SD card found.", MenuGfx::WARN);
        row++;
    }
    else
    {
        int missing = 0;
        for (int i = 0; i < MCR_ROMFILE_COUNT; i++)
            missing += !(romsFound & (1u << i));
        if (missing == MCR_ROMFILE_COUNT)
        {
            ArcadeUi::text(1, row++, "No Moon Cresta ROMs found in", MenuGfx::WARN);
            snprintf(buf, sizeof(buf), "  %s", ROMDIR);
            ArcadeUi::text(1, row++, buf, MenuGfx::FOLDER);
        }
        else
        {
            snprintf(buf, sizeof(buf), "Incomplete ROM set: %d of %d missing:", missing, MCR_ROMFILE_COUNT);
            ArcadeUi::text(1, row++, buf, MenuGfx::WARN);
            int shown = 0;
            for (int i = 0; i < MCR_ROMFILE_COUNT && shown < 8; i++)
            {
                if (!(romsFound & (1u << i)))
                {
                    snprintf(buf, sizeof(buf), "  %s", mcr_romfiles[i].name);
                    ArcadeUi::text(1, row++, buf, MenuGfx::FOLDER);
                    shown++;
                }
            }
            if (missing > shown)
            {
                snprintf(buf, sizeof(buf), "  ...and %d more", missing - shown);
                ArcadeUi::text(1, row++, buf, MenuGfx::TEXT);
            }
        }
        row++;
    }

    row = 17;
    ArcadeUi::text(1, row++, "Copy MAME's mooncrst.zip (Nichibutsu", MenuGfx::TEXT);
    ArcadeUi::text(1, row++, "parent set) unchanged, or its files", MenuGfx::TEXT);
    ArcadeUi::text(1, row++, "unzipped, to the SD card folder", MenuGfx::TEXT);
    snprintf(buf, sizeof(buf), "  %s", ROMDIR);
    ArcadeUi::text(1, row++, buf, MenuGfx::FOLDER);
}

// ---------------------------------------------------------------------------
// ROM loading through FatFs
// ---------------------------------------------------------------------------
static int ffListDir(void *ctx, const char *dir, mcr_dir_cb cb, void *arg)
{
    (void)ctx;
    DIR *d = (DIR *)Frens::f_malloc(sizeof(DIR));
    FILINFO *fno = (FILINFO *)Frens::f_malloc(sizeof(FILINFO));
    int ok = 0;
    if (d && fno && f_opendir(d, dir) == FR_OK)
    {
        ok = 1;
        while (f_readdir(d, fno) == FR_OK && fno->fname[0])
            cb(arg, fno->fname, (uint32_t)fno->fsize, (fno->fattrib & AM_DIR) ? 1 : 0);
        f_closedir(d);
    }
    Frens::f_free(fno);
    Frens::f_free(d);
    return ok;
}

static void *ffOpen(void *ctx, const char *path)
{
    (void)ctx;
    FIL *fil = (FIL *)Frens::f_malloc(sizeof(FIL));
    if (fil && f_open(fil, path, FA_READ) == FR_OK)
        return fil;
    Frens::f_free(fil);
    return nullptr;
}

static uint32_t ffSize(void *ctx, void *file)
{
    (void)ctx;
    return (uint32_t)f_size((FIL *)file);
}

static int ffReadAt(void *ctx, void *file, uint32_t ofs, void *buf, uint32_t len)
{
    (void)ctx;
    UINT br = 0;
    if (f_lseek((FIL *)file, ofs) != FR_OK || f_read((FIL *)file, buf, len, &br) != FR_OK)
        return -1;
    return (int)br;
}

static void ffClose(void *ctx, void *file)
{
    (void)ctx;
    f_close((FIL *)file);
    Frens::f_free(file);
}

static bool loadRoms()
{
    const mcr_io_t io = {nullptr, ffListDir, ffOpen, ffSize, ffReadAt, ffClose};
    romsFound = mcr_romload(&roms, &io, ROMDIR, 0);
    if (romsFound != MCR_ROMS_ALL)
        romsFound = mcr_romload(&roms, &io, ROMDIR "/mooncrst", romsFound);
    printf("ROM set: mask %04lx (%s)\n", (unsigned long)romsFound,
           romsFound == MCR_ROMS_ALL ? "complete" : "incomplete");
    return romsFound == MCR_ROMS_ALL;
}

// ---------------------------------------------------------------------------
// Audio: one frame of mono samples to whichever sink is active.
//
// The machine renders a frame's 735 samples in one go, after the frame has
// run. Pushed as a burst into a sink with nothing queued in front of it, the
// sink runs dry just before the next burst arrives and plays a short gap on
// every frame (PicoDVI fills it with silence, the I2S DMA stops): a buzz at
// the frame rate. So the PicoDVI and I2S rings keep a cushion of
// AUDIO_CUSHION samples queued in front of each frame's burst:
//   - when the sink has drained (at start-up, after the settings menu, after a
//     slow frame), the cushion is refilled with silence, once;
//   - when the level has drifted more than AUDIO_TRIM_BAND away from the
//     cushion, the frame pushes one sample less or one more. That matches the
//     sink's clock to the emulated one: one sample per frame is 1360 ppm, far
//     more than the two clocks differ.
// The HSTX data-island queue manages its own level and is fed as it is.
//
// Runs from SRAM (noinline, or it would be folded into the flash-resident
// caller).
// ---------------------------------------------------------------------------
#define AUDIO_CUSHION 512   // ~12 ms
#define AUDIO_TRIM_BAND 192 // drift tolerated before a frame is trimmed

static inline int16_t applyGain(int x, int gainQ8)
{
    int32_t v = (x * gainQ8) >> 8;
    if (v > 32767)
        v = 32767;
    else if (v < -32768)
        v = -32768;
    return (int16_t)v;
}

// The two ring sinks: the I2S DAC (ext) or, on PicoDVI, the HDMI audio ring.
static inline int ringQueued(bool ext)
{
#if EXT_AUDIO_IS_ENABLED
    if (ext)
        return I2S_AUDIO_RING_SIZE - 1 - EXT_AUDIO_GET_FREE();
#endif
#if !HSTX
    return (int)dvi_->getAudioRingBuffer().getFullReadableSize();
#else
    return 0;
#endif
}

static inline void ringPut(bool ext, int16_t s)
{
#if EXT_AUDIO_IS_ENABLED
    if (ext)
    {
        EXT_AUDIO_ENQUEUE_SAMPLE(s, s);
        return;
    }
#endif
#if !HSTX
    auto &ring = dvi_->getAudioRingBuffer();
    if (ring.getWritableSize() == 0)
        return; // full: dropped
    *ring.getWritePointer() = {s, s};
    ring.advanceWritePointer(1);
#endif
}

static void __noinline __not_in_flash_func(pushAudio)(const int16_t *buf, int n)
{
    const bool mute = !settings.flags.audioEnabled;

#if EXT_AUDIO_IS_ENABLED
#if HSTX
    const bool ext = settings.flags.useExtAudio || Frens::isHeadPhoneJackConnected();
#else
    const bool ext = settings.flags.useExtAudio;
#endif
#else
    const bool ext = false;
#endif

#if HSTX
    if (!ext)
    {
        for (int i = 0; i < n; i++)
        {
            int16_t s = mute ? 0 : buf[i];
#if ENABLE_VU_METER
            if (settings.flags.enableVUMeter)
                addSampleToVUMeter(s);
#endif
            int16_t g = applyGain(s, DVI_AUDIO_GAIN_Q8);
            hstx_push_audio_sample(g, g);
        }
        return;
    }
#endif

    // the cushion and the drift trim, see above
    const int queued = ringQueued(ext);
    int repeat = 0;
    if (queued < AUDIO_CUSHION / 4)
    {
        for (int i = queued; i < AUDIO_CUSHION; i++)
            ringPut(ext, 0);
    }
    else if (queued > AUDIO_CUSHION + AUDIO_TRIM_BAND)
    {
        n--;
    }
    else if (queued < AUDIO_CUSHION - AUDIO_TRIM_BAND)
    {
        repeat = 1;
    }

    int16_t s = 0;
    for (int i = 0; i < n; i++)
    {
        s = mute ? 0 : buf[i];
#if ENABLE_VU_METER
        if (settings.flags.enableVUMeter)
            addSampleToVUMeter(s);
#endif
        ringPut(ext, applyGain(s, ext ? EXT_AUDIO_GAIN_Q8 : DVI_AUDIO_GAIN_Q8));
    }
    if (repeat)
        ringPut(ext, applyGain(s, ext ? EXT_AUDIO_GAIN_Q8 : DVI_AUDIO_GAIN_Q8));
}

// ---------------------------------------------------------------------------
// Video: draw the frame the machine finished last, plus the FPS digits. Called
// right after the frame pace returns, i.e. at the start of output VBLANK, so
// the single-buffered framebuffer is rewritten ahead of scan-out.
//
// The borders are painted only when they need it: at the first frame, when the
// orientation changes, after the settings menu has drawn over the screen, and
// when the FPS counter is switched off. The counter lives in the border, so it
// is overwritten in place every frame instead of being cleared and redrawn -
// clearing it with the whole canvas, as a full repaint did, erased it just
// before the display scanned the top rows, and it was rarely seen.
// ---------------------------------------------------------------------------
static bool bordersValid = false;
static int bordersOrient = -1;
static bool fpsShown = false;

static void __noinline __not_in_flash_func(presentFrame)()
{
    mcr_orient_t orient = (mcr_orient_t)settings.flags.tateMode;
    const bool showFps = settings.flags.displayFrameRate;

    // Tate off on HSTX: the tall canvas
    if (setTallCanvas(HSTX && orient == MCR_ORIENT_ROTATED))
        bordersValid = false;
    if (fbWidth != SCREENWIDTH)
        orient = MCR_ORIENT_ROTATED_FULL;

    if (!bordersValid || orient != bordersOrient || (fpsShown && !showFps))
    {
        mcr_render_borders(&gfx, orient, fbLine(0), fbWidth);
        bordersValid = true;
        bordersOrient = orient;
    }
    fpsShown = showFps;

    mcr_render(&gfx, &machine.video, orient, fbLine(0), fbWidth);

    if (showFps)
    {
        char s[3] = {(char)('0' + (fps / 10) % 10), (char)('0' + fps % 10), 0};
        // Cell (1, 1): in every orientation of the 320x240 canvas that is
        // border, not game, and one cell in from the corner a TV that
        // overscans cuts off. Cell (0, 1) on the tall canvas: its left column,
        // 64 px in from the screen edge.
        overlayText(fbWidth != SCREENWIDTH ? 0 : 1, 1, s, rgb(255, 255, 255), rgb(0, 0, 0));
    }
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------

// One GPIO port's pad in io::GamePadState button bits; see pico-outrun's
// nespadGameBits() for why the pad type is read as "SNES or not".
static uint32_t nespadGameBits(uint16_t n, uint8_t type)
{
    typedef io::GamePadState::Button B;
    uint32_t b = 0;
    if (n & (1u << 2)) b |= B::SELECT;
    if (n & (1u << 3)) b |= B::START;
    if (n & (1u << 4)) b |= B::UP;
    if (n & (1u << 5)) b |= B::DOWN;
    if (n & (1u << 6)) b |= B::LEFT;
    if (n & (1u << 7)) b |= B::RIGHT;
    if (type != NESPAD_TYPE_SNES)
    {
        if (n & (1u << 0)) b |= B::A;
        if (n & (1u << 1)) b |= B::B;
    }
    else
    {
        if (n & (1u << 0)) b |= B::B;
        if (n & (1u << 1)) b |= B::Y;
        if (n & (1u << 8)) b |= B::A;
        if (n & (1u << 9)) b |= B::X;
    }
    return b;
}

// A pad's buttons by role, named as a pad with four face buttons has them in
// the SNES button layout: Y, B, A and X all fire (see mapInputs()). As they are
// for a pad with four face buttons in the SNES button layout (snesLayout); else
// B plays Y, A plays B and Y plays A, so that a NES pad or a keyboard fires
// with B as Y and with A as B, each with its own rapid fire setting. X stays X.
static uint32_t padRoles(uint32_t bits, bool snesLayout)
{
    typedef io::GamePadState::Button B;
    if (snesLayout)
        return bits;
    uint32_t r = bits & ~(uint32_t)(B::A | B::B | B::Y);
    if (bits & B::B)
        r |= B::Y;
    if (bits & B::A)
        r |= B::B;
    if (bits & B::Y)
        r |= B::A;
    return r;
}

// Every pad source merged into one: Moon Cresta is played by one player at a time
// (two players take turns on the same controls). Returns the pads' own buttons
// (coin, start, the menu); *roles gets the same by role, which the game plays
// (padRoles(): the Button Layout setting applies to the pads with four face
// buttons). *pad2 is the second USB pad, for its START.
static uint32_t readPads(uint16_t wii, uint32_t *pad2, uint32_t *roles)
{
    typedef io::GamePadState::Button B;
    const bool snesLayout = settings.flags.snesButtonLayout;
    uint32_t b = 0, g = 0;
    // One pad: its buttons, and the same by role.
    auto add = [&b, &g, snesLayout](uint32_t buttons, bool fourFaceButtons) {
        b |= buttons;
        g |= padRoles(buttons, snesLayout && fourFaceButtons);
    };
    auto &gp = io::getCurrentGamePadState(0);
    if (gp.connected)
        add(gp.buttons, gp.snesFaceButtons);
    auto &gp2 = io::getCurrentGamePadState(1);
    *pad2 = gp2.connected ? gp2.buttons : 0;
#if NES_PIN_CLK != -1
    add(nespadGameBits(nespad_states_ext[0], nespad_padtype[0]), nespad_padtype[0] == NESPAD_TYPE_SNES);
#endif
#if NES_PIN_CLK_1 != -1
    add(nespadGameBits(nespad_states_ext[1], nespad_padtype[1]), nespad_padtype[1] == NESPAD_TYPE_SNES);
#endif
    // The handheld's own buttons (HW_CONFIG 20, FRENS_GPIO_GAMEPAD): player 1, with two face
    // buttons, as a NES pad. 0 on a board without them.
    add(io::readGpioGamePad(), false);
    uint32_t w = 0;
    if (wii & (1u << 0)) w |= B::A;
    if (wii & (1u << 1)) w |= B::B;
    if (wii & (1u << 2)) w |= B::SELECT;
    if (wii & (1u << 3)) w |= B::START;
    if (wii & (1u << 4)) w |= B::UP;
    if (wii & (1u << 5)) w |= B::DOWN;
    if (wii & (1u << 6)) w |= B::LEFT;
    if (wii & (1u << 7)) w |= B::RIGHT;
    if (wii & (1u << 8)) w |= B::X;
    if (wii & (1u << 9)) w |= B::Y;
    add(w, true); // the Wii Classic controller has four, as pico-infonesPlus takes it
    *roles = g;
    return b;
}

// Maps the pad onto the cabinet. The cabinet has one fire button. The face
// buttons go by role (padRoles()), named as a pad with four face buttons has
// them in the SNES button layout:
//   left/right  move
//   Y           fire, with the rapid fire setting Rapid Fire on B
//   B           fire, with the rapid fire setting Rapid Fire on A
//   A or X      fire, single shots
// A NES pad or a keyboard plays Y on its B and B on its A; so does a pad with
// four in the NES button layout (the Button Layout setting, NES by default),
// which plays A on its Y. So the NES pad's B and A each keep their own rapid
// fire setting, named for them, and one of them can fire single shots and the
// other automatically.
//
// The rest goes by the pad's own buttons:
//   SELECT      coin            START     1 player   UP        2 players
//   START on a second USB pad also starts a 2 player game.
//
// SELECT doubles as the modifier of SELECT+START (settings menu), so the coin
// is inserted when SELECT is released, and only if no other button was pressed
// while it was held. A coin switch is a pulse; it is held for a few frames.
//
// START + A toggles the frame rate display, as in the sibling emulators. While
// START is held, the face buttons, which may play A on another role, do not
// fire.
static bool selectUsedAsModifier = false;
static uint32_t prevButtons = 0;
static int coinFrames = 0;

// Forget the buttons seen before the settings menu opened: its SELECT+START
// never reaches mapInputs(), so the SELECT release afterwards would otherwise
// insert a coin.
static void resetInputs()
{
    selectUsedAsModifier = true; // a SELECT still held is no coin
    prevButtons = ~0u;         // held buttons count as seen
    coinFrames = 0;
}

static uint8_t mapInputs(uint32_t buttons, uint32_t roles, uint32_t pad2)
{
    typedef io::GamePadState::Button B;
    static uint32_t frame = 0;
    frame++;
    const uint32_t pushed = buttons & ~prevButtons;

    if ((buttons & B::START) && (pushed & B::A))
        settings.flags.displayFrameRate = !settings.flags.displayFrameRate;

    if (buttons & B::SELECT)
    {
        if (buttons & ~(uint32_t)B::SELECT)
            selectUsedAsModifier = true;
    }
    else if (prevButtons & B::SELECT)
    {
        if (!selectUsedAsModifier)
            coinFrames = 6;
        selectUsedAsModifier = false;
    }
    prevButtons = buttons;

    uint8_t in = 0;
    if (coinFrames > 0)
    {
        coinFrames--;
        in |= MCR_IN_COIN;
    }
    if (buttons & B::SELECT)
        return in; // a modifier combination, not game input

    if (buttons & B::START)
        in |= MCR_IN_START1;
    if ((buttons & B::UP) || (pad2 & B::START))
        in |= MCR_IN_START2;
    if (buttons & B::LEFT)
        in |= MCR_IN_LEFT;
    if (buttons & B::RIGHT)
        in |= MCR_IN_RIGHT;
    // The face buttons by role, none while START is held (START + A toggles
    // the frame rate)
    uint32_t g = roles;
    if (buttons & B::START)
        g &= ~(uint32_t)(B::A | B::B | B::X | B::Y);

    // Rapid fire: 4 frames pressed, 4 released.
    const bool rapidPhase = (frame & 4) != 0;
    if (((g & B::Y) && (!settings.flags.rapidFireOnB || rapidPhase)) || (g & (B::A | B::X)))
        in |= MCR_IN_FIRE;
    if ((g & B::B) && (!settings.flags.rapidFireOnA || rapidPhase))
        in |= MCR_IN_FIRE;
    return in;
}

// ---------------------------------------------------------------------------
// Wii Classic controller (I2C).
//
// initAll() tries it once at boot, except on WIIPAD_DELAYED_START boards
// without a TLV320 DAC (Murmulator M2), where pico_shared leaves it to its
// menus, and this game never shows the ROM browser. A pad plugged in after
// boot is not picked up on any board either. So it is started here before the
// game, and retried about once a second while no pad answers. A retry without
// a pad costs about 0.3 ms; finding one stalls once for 200 ms (the pad's own
// init delays).
// ---------------------------------------------------------------------------
#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
static void wiipadPoll()
{
    static int frames = 0;
    if (wiipad_is_connected() || ++frames < 60)
        return;
    frames = 0;
    wiipad_begin();
}
#endif

// ---------------------------------------------------------------------------
// Frame pacing.
//
// On PicoDVI with a framebuffer, pico_shared's PaceFrames60fps() busy-waits
// for core1's vsync flag. Core1 sets it after converting the last line of a
// frame and clears it again a few instructions later, at the top of its loop,
// so core0 misses it about half the time and then waits a whole extra frame:
// the game ran at about 40 fps and the audio starved. The DVI frame counter
// advances at the start of the vertical sync and cannot be missed: a frame
// that ran long simply finds it already advanced. HSTX keeps PaceFrames60fps().
// ---------------------------------------------------------------------------
static void paceFrame(bool init)
{
#if HSTX
    Frens::PaceFrames60fps(init);
#else
    static uint32_t last = 0;
    uint32_t now = dvi_->getFrameCounter();
    if (!init)
    {
        while (now == last)
        {
            __compiler_memory_barrier(); // the counter is advanced by core1
            now = dvi_->getFrameCounter();
        }
    }
    last = now;
#endif
}

// ---------------------------------------------------------------------------
// The DIP switches: rows of the settings menu (menuSetEmulatorOptions in menu.h,
// the table in the core), kept in DIPS_PATH. Saving a change restarts the game,
// which then sees the switches from its start. The menu stops the game while it
// is open, so the rows edit the switches the game reads.
// ---------------------------------------------------------------------------
#define DIPS_DIR GAMESAVEDIR "/MOONCRESTA"
#define DIPS_PATH DIPS_DIR "/MOONCRESTA.DIP"

static int ndips = 0;
static bool dipsChanged = false;
static MenuEmulatorOption dipOptions[MENU_MAX_EMULATOR_OPTIONS];

static void saveDips()
{
    f_mkdir(GAMESAVEDIR);
    f_mkdir(DIPS_DIR);
    FIL *fil = (FIL *)Frens::f_malloc(sizeof(FIL));
    const bool ok = fil && dipFileSave(fil, DIPS_PATH, mcr_dips, ndips, machine.dsw);
    Frens::f_free(fil);
    printf("DIP switches %s %s\n", ok ? "saved to" : "NOT saved to", DIPS_PATH);
}

template <int K>
static int dipGet()
{
    return mcr_dip_choice(&mcr_dips[K], machine.dsw);
}

// Called for every row on SAVE, in order. The file is written at the last row,
// not when the menu returns: a setting that restarts the board does so from
// within the menu, after these calls.
template <int K>
static void dipSet(int choice)
{
    uint8_t *ports = machine.dsw;
    const uint8_t was = ports[mcr_dips[K].port];
    mcr_dip_select(&mcr_dips[K], ports, choice);
    if (ports[mcr_dips[K].port] != was)
        dipsChanged = true;
    if (K == ndips - 1 && dipsChanged)
        saveDips();
}

static int (*const dipGets[MENU_MAX_EMULATOR_OPTIONS])(void) = {
    dipGet<0>, dipGet<1>, dipGet<2>, dipGet<3>, dipGet<4>, dipGet<5>, dipGet<6>, dipGet<7>,
};
static void (*const dipSets[MENU_MAX_EMULATOR_OPTIONS])(int) = {
    dipSet<0>, dipSet<1>, dipSet<2>, dipSet<3>, dipSet<4>, dipSet<5>, dipSet<6>, dipSet<7>,
};

// After mcr_init: the switches hold the game's defaults, for DEFAULT to select,
// until the choices kept on the card are read.
static void startDips()
{
    ndips = mcr_ndips < MENU_MAX_EMULATOR_OPTIONS ? mcr_ndips : MENU_MAX_EMULATOR_OPTIONS;
    uint8_t *ports = machine.dsw;
    for (int k = 0; k < ndips; k++)
        dipOptions[k] = {mcr_dips[k].label, mcr_dips[k].help, mcr_dips[k].count, mcr_dips[k].names,
                         mcr_dip_choice(&mcr_dips[k], ports), dipGets[k], dipSets[k]};
    FIL *fil = (FIL *)Frens::f_malloc(sizeof(FIL));
    if (fil && dipFileLoad(fil, DIPS_PATH, mcr_dips, ndips, ports))
        printf("DIP switches read from %s\n", DIPS_PATH);
    Frens::f_free(fil);
    menuSetEmulatorOptions(dipOptions, ndips);
}

// ---------------------------------------------------------------------------
// Once per frame
// ---------------------------------------------------------------------------
static void processPerFrame()
{
    paceFrame(false);

    if (haveRoms)
        presentFrame();

    Frens::pollHeadPhoneJack();

#if ENABLE_VU_METER
    // Fruit Jam Button 2 toggles the VU meter, as in the sibling emulators.
    if (isVUMeterToggleButtonPressed())
    {
        settings.flags.enableVUMeter = !settings.flags.enableVUMeter;
        FrensSettings::savesettings();
        turnOffAllLeds();
    }
#endif

    nespad_read_start();
    uint32_t count = Frens::Video::frameCount();
    Frens::blinkLed((count >> 5) & 1);
    nespad_read_finish();

    tuh_task();
    uint16_t wii = 0;
#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
    wiipadPoll();
    wii = wiipad_read(); // boards without the Wii port do not link wiipad at all
#endif

    uint32_t pad2 = 0, roles = 0;
    uint32_t buttons = readPads(wii, &pad2, &roles);

    if ((buttons & io::GamePadState::Button::SELECT) && (buttons & io::GamePadState::Button::START))
        showSettings = true;
    if (!haveRoms)
    {
        // no game: SELECT pressed and let go alone, a coin in the game, opens
        // the settings menu too, as in the other emulators' lists
        mapInputs(buttons, roles, pad2);
        showSettings |= coinFrames > 0;
    }

    if (showSettings)
    {
        showSettings = false;
        machine.inputs = 0;
        resetInputs();
        menuCanvas(); // the settings menu draws on the 320x240 canvas
        g_settings_visibility_mooncresta[MOPT_RESET_GAME] = !haveRoms ? -1 : 1;
        int rval = showSettingsMenu(true);

        // menu.cpp saves only down the SAVE path; `settings` only ever holds
        // committed values, so writing again can never persist a cancelled edit.
        FrensSettings::savesettings();
        scaleMode8_7_ = Frens::applyScreenMode(settings.screenMode);
        Frens::setVolume(settings.volumeLevel);

        // Without the ROM set there is nothing to return to. Reboot, so a set
        // just copied onto the card in USB drive mode is picked up.
        if (!haveRoms)
        {
            printf("Rebooting to look for the ROM set again...\n");
            watchdog_reboot(0, 0, 0);
            while (true)
                tight_loop_contents();
        }
        const bool newDips = dipsChanged;
        dipsChanged = false;
        if (rval == 5 || newDips) // Reset Game, or the DIP switches changed
            mcr_reset(&machine);
        bordersValid = false; // the menu drew over the whole screen
        paceFrame(true);
        lastFrameUs = Frens::time_us();
        return;
    }

    if (!haveRoms)
    {
        ArcadeUi::settingsLine(NO_GAME_MORE);
        return;
    }

    machine.inputs = mapInputs(buttons, roles, pad2);
    mcr_run_frame(&machine, audioBuf);
    pushAudio(audioBuf, SAMPLES_PER_FRAME);

    if (settings.flags.displayFrameRate)
    {
        uint64_t now = Frens::time_us();
        uint64_t dt = now - lastFrameUs;
        lastFrameUs = now;
        if (dt > 0)
            fps = (uint32_t)((1000000 + dt / 2) / dt);
    }
}

int main()
{
    Frens::setClocksAndStartStdio(CPUFreqKHz, VREG_VOLTAGE_1_20);

    printf("==========================================================================================\n");
    printf("picoMoonCresta %s\n", SWVERSION);
    printf("Build date: %s %s\n", __DATE__, __TIME__);
    printf("HW_CONFIG=%d  HSTX=%d  CPU freq: %lu kHz\n", HW_CONFIG, HSTX, (unsigned long)(clock_get_hz(clk_sys) / 1000));
    printf("==========================================================================================\n");

    FrensSettings::initSettings(FrensSettings::ARCADE);

    // No ROM is ever selected through the browser; the set is read below.
    char dummyRom[FF_MAX_LFN];
    dummyRom[0] = 0;
    bool sdOk = Frens::initAll(dummyRom, CPUFreqKHz, 0, 0, AUDIOBUFFERSIZE, false, true);

    if (sdOk)
    {
        // loadsettings() inside initAll resets every setting when
        // settings.currentDir does not exist. There is no ROM browser to
        // create it, so make it (FR_EXIST later on is fine) and load again.
        // ROMDIR is made too, so the user sees where the ROM set goes.
        f_mkdir("/roms");
        f_mkdir("/roms/arcade");
        f_mkdir(ROMDIR);
        FrensSettings::loadsettings();
    }
    // All arcade games share /settings_ARC.dat and with it currentDir. Keep it
    // at /roms/arcade, which every arcade game creates: a game's own folder
    // would make the next game reset its settings when that folder is missing.
    strcpy(settings.currentDir, "/roms/arcade");
    g_settings_visibility = g_settings_visibility_mooncresta;
    g_available_screen_modes = g_available_screen_modes_mooncresta;
    if (!g_available_screen_modes[static_cast<int>(settings.screenMode)])
        settings.screenMode = ScreenMode::NOSCANLINE_1_1;
    scaleMode8_7_ = Frens::applyScreenMode(settings.screenMode);
    // The saved volume, on the DAC or the PWM output (initAll() sets it as well).
    Frens::setVolume(settings.volumeLevel);

#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
    // after initAll(), so after the DAC: see wiipadPoll()
    if (!wiipad_is_connected())
        wiipad_begin();
#endif

    ArcadeUi::splash(); // it stays while the game is read
    haveRoms = sdOk && loadRoms();
    if (haveRoms)
    {
        mcr_gfx_init(&gfx, &roms, HSTX ? MCR_FMT_RGB555 : MCR_FMT_RGB444);
        mcr_init(&machine, &roms, SAMPLERATE, SAMPLES_PER_FRAME);
        startDips();
    }
    else
    {
        drawErrorScreen(sdOk);
    }

    paceFrame(true);
    lastFrameUs = Frens::time_us();
    while (true)
        processPerFrame();
}
