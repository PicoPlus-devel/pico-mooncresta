# pico-mooncresta

**pico-mooncresta** is an emulator of the arcade game **Moon Cresta** (Nichibutsu, 1980) for RP2350-based microcontroller boards, with video and audio over DVI/HDMI. Besides HDMI, LCD screens are supported, starting with the [Fruit Jam Touch Deck](#fruit-jam-touch-deck) and the [PicoPocket handhelds](#picopocket-and-picopocket-royale). It emulates the original board, which is built on Galaxian hardware: the Zilog Z80 CPU, the scrolling tile layer, the sprites, shells and missiles, the starfield, the colour PROM and the discrete sound circuits. The emulation is a port of the Galaxian driver and the Z80 core of [MAME](https://www.mamedev.org/).

It uses the same menu, display, audio and controller framework as this family of emulators:

- NES: [pico-infonesPlus](https://github.com/PicoPlus-devel/pico-infonesPlus)
- Super Nintendo: [pico-snesPlus](https://github.com/PicoPlus-devel/pico-snesPlus)
- Sega Master System / Game Gear: [pico-smsplus](https://github.com/PicoPlus-devel/pico-smsplus)
- Game Boy / Game Boy Color: [pico-peanutGB](https://github.com/PicoPlus-devel/pico-peanutGB)
- Sega Mega Drive / Genesis: [pico-genesisPlus](https://github.com/PicoPlus-devel/pico-genesisPlus)
- OutRun: [pico-outrun](https://github.com/PicoPlus-devel/pico-outrun)
- Phoenix: [pico-phoenix](https://github.com/PicoPlus-devel/pico-phoenix)

pico-mooncresta runs standalone, or as an application of [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), where it appears in the **Arcade** category.

**The Moon Cresta ROM set is not included and must be supplied by the user.** It is copyright Nichibutsu and is not distributed with this project. See [Game data](#game-data).

***

## Getting started

1. **Flash the emulator.** Download the `.uf2` for your board from the [Releases](https://github.com/PicoPlus-devel/pico-mooncresta/releases) page; the possible configurations are listed under [Supported hardware](#supported-hardware), with the file name for each board and a link to the wiring instructions. Hold BOOTSEL, connect the board over USB, and copy the `.uf2` onto the `RP2350` drive that appears.
2. **Prepare the SD card.** Format a microSD card as FAT32 (recommended) or exFAT. The board creates the folder `/roms/arcade/MOONCRESTA` the first time it starts with the card inserted, and shows which files are missing.
3. **Copy the ROM set.** Copy MAME's `mooncrst.zip` into `/roms/arcade/MOONCRESTA`, with a card reader, or through *USB drive mode* in the settings menu, which **SELECT** opens from the screen that reports the missing files. The ROM set is not part of this project, and holding the rights to it is the user's responsibility; [Game data](#game-data) describes which versions are accepted and how the files are recognised, and how `updateAll`, included in every release, installs the set from a Windows computer.
4. **Play.** Insert the card and power on the board; the game starts after the splash screen. Press **SELECT** to insert a coin and **START** to play.

***

## Screenshots

The [graphical menu](#graphical-menu) of the program:

<table>
  <tr>
    <td><img width="250" alt="The splash screen, with an arcade cabinet and the credits" src="docs/screenshots/menu-splash.png" /></td>
    <td><img width="250" alt="The settings menu over a running game" src="docs/screenshots/menu-settings.png" /></td>
    <td><img width="250" alt="The DIP switches of the game in the settings menu" src="docs/screenshots/menu-dips.png" /></td>
  </tr>
  <tr>
    <td align="center">Splash screen</td>
    <td align="center">Settings over the running game</td>
    <td align="center">DIP switches</td>
  </tr>
</table>

The game as the emulator draws it, at twice the original size, with *Tate mode* off. For the two tate orientations, see [Display and tate mode](#display-and-tate-mode).

<table>
  <tr>
    <td><img width="320" alt="Title screen: Trip to the space war, Moon Cresta, and the copyright notice" src="docs/screenshots/title.png" /></td>
    <td><img width="320" alt="Four eye-shaped aliens above the player's rocket" src="docs/screenshots/eyes.png" /></td>
  </tr>
  <tr>
    <td align="center">Title screen</td>
    <td align="center">Waves 1 and 2: the eyes, which split in two when hit</td>
  </tr>
  <tr>
    <td><img width="320" alt="Docking: the upper stage descends towards the lower stage, with the docking time counting down" src="docs/screenshots/docking.png" /></td>
    <td><img width="320" alt="Insect-like aliens attacking in a V formation" src="docs/screenshots/flies.png" /></td>
  </tr>
  <tr>
    <td align="center">Docking with the next stage of the rocket</td>
    <td align="center">The flies attack in formation</td>
  </tr>
</table>

***

## Game data

Required is the MAME **`mooncrst`** set: Moon Cresta (Nichibutsu). It consists of 13 files, about 24 KB in total. The program ROMs of this set are encrypted; they are decrypted when loaded.

Copy it to the folder **`/roms/arcade/MOONCRESTA`** on the SD card, in either form:

- **`mooncrst.zip` as it is.** Merged, split and non-merged sets all work: in a merged set the clone sets in the subfolders of the archive are ignored.
- **The files, unzipped.** A subfolder `/roms/arcade/MOONCRESTA/mooncrst`, which unzipping commonly produces, is searched as well.

Files are recognised by their size and CRC32, so their names do not matter, and a corrupt or different file is never loaded. The board creates the folder `/roms/arcade/MOONCRESTA` on first start.

**updateAll installs the set.** `updateAll.exe`, a program for Windows 10 and 11, is included in every release of pico-mooncresta, among the files at the end of the release page. It runs on a computer with the SD card inserted: it takes `mooncrst.zip` from a folder of your choice, or downloads it when it is not there, and writes the set, unzipped, into `/roms/arcade/MOONCRESTA`. It is a single file and needs no installation. The program is not signed, so Windows may show "Windows protected your PC" the first time it is started; select **More info**, then **Run anyway**.

1. Start `updateAll.exe`. It selects a removable drive by itself; under **SD card**, check that it is the card, or choose another.
2. Under **Zip folder**, choose the folder with the MAME zips you already have, if any.
3. Untick the sets that are not wanted. updateAll also installs the sets of other applications of this family, such as pico-galagino and pico-outrun; pico-mooncresta needs only the set **Moon Cresta**. The **Status** column shows which sets are already complete on the card.
4. Select **Install**.

By default, zips that are not in the zip folder are downloaded from [ArcadeROMsDB_MiSTer](https://github.com/zakk4223/ArcadeROMsDB_MiSTer), a third-party database that is not part of this project. The user is responsible for holding the rights to the ROM sets, whether they are supplied as zips or downloaded. To use only your own zips, untick **Download missing files**.

updateAll is maintained in [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), whose SD-card archive carries it as well. The same installer is also available there as a Python script, `updateAll.py`, for Linux and macOS, and as a PowerShell script, `updateAll.ps1`. The [updateAll README](https://github.com/PicoPlus-devel/pico-bootLoader/blob/main/updateAll/README.md) describes all three and their options.

When the set is missing or incomplete, the board shows a screen that names the missing files. **SELECT** opens the settings menu from that screen; its *USB drive mode* shows the SD card on a computer, so the ROM set can be copied to it without removing the card. After leaving the menu, the board restarts and looks for the set again.

The ROM sets of the clones and bootlegs (Gremlin, the USA and UK versions, Super Moon Cresta, Eagle, Fantazia and others) are not supported.

***

## Supported hardware

pico-mooncresta runs on every RP2350 configuration of this family. It requires neither PSRAM nor HSTX: the emulated board is small enough for the internal SRAM, and both video back-ends are supported. RP2040 boards are not supported.

| HW_CONFIG | Hardware | Video | Binary |
| --- | --- | --- | --- |
| 1 | Pimoroni Pico DV Demo Base with a Raspberry Pi Pico 2 | PicoDVI | `picoMoonCresta_PimoroniDVI_pico2_arm.uf2` |
| 2 | Adafruit DVI Breakout and microSD breakout with a Raspberry Pi Pico 2, or the PicoNES PCB | HSTX | `picoMoonCresta_AdafruitDVISD_pico2_arm.uf2` |
| 5 | Adafruit Metro RP2350 | HSTX | `picoMoonCresta_AdafruitMetroRP2350_arm.uf2` |
| 6 | Waveshare RP2350-Zero with custom PCB | PicoDVI | `picoMoonCresta_WaveShareRP2350ZeroWithPCB_arm.uf2` |
| 7 | Waveshare RP2350-PiZero | PicoDVI | `picoMoonCresta_WaveShareRP2350PiZero_arm_piousb.uf2` |
| 8 | Adafruit Fruit Jam | HSTX | `picoMoonCresta_AdafruitFruitJam_arm_piousb.uf2` |
| 9 | Waveshare RP2350-USB-A | PicoDVI | `picoMoonCresta_WaveShare2350USBA_arm_piousb.uf2` |
| 10 | Spotpear HDMI with a Raspberry Pi Pico 2 | PicoDVI | `picoMoonCresta_SpotpearHDMI_pico2_arm.uf2` |
| 12 | Murmulator M1 with a Raspberry Pi Pico 2 | PicoDVI | `picoMoonCresta_MurmulatorM1_pico2_arm.uf2` |
| 13 | Murmulator M2 | HSTX | `picoMoonCresta_MurmulatorM2_arm.uf2` |
| 14 | Adafruit Feather RP2350 with HSTX Port and TLV320DAC3100 I2S DAC | HSTX | `picoMoonCresta_AdafruitFeatherRP2350_TLV320DAC3100_arm_piousb.uf2` |
| 15 | Olimex RP2040-PICO-PC with a Raspberry Pi Pico 2 | HSTX | `picoMoonCresta_OlimexPicoPC_arm.uf2` |
| 17 | Pico Computer 3 | HSTX | `picoMoonCresta_PicoComputer3_arm.uf2` |
| 18 | PCB for the Waveshare RP2350-PiZero | HSTX | `picoMoonCresta_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2` |
| 19 | Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" | LCD | `picoMoonCresta_AdafruitFruitJamTouchDeck_arm_piousb.uf2` |
| 20 | PicoPocket and PicoPocket Royale handhelds with a Raspberry Pi Pico 2 | LCD | `picoMoonCresta_PicoPocket_arm.uf2` |

The [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) (HW_CONFIG 18), designed by Liu Szuping.

The Adafruit Fruit Jam can also be used with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor (HW_CONFIG 19); see [Fruit Jam Touch Deck](#fruit-jam-touch-deck). The PicoPocket and PicoPocket Royale handhelds (HW_CONFIG 20), with a Raspberry Pi Pico 2, run it with their own display, buttons and speaker; see [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale).

For wiring and assembly instructions, see the setup sections of the [pico-infonesPlus README](https://github.com/PicoPlus-devel/pico-infonesPlus#setup). To flash a board, hold BOOTSEL while connecting it over USB, then copy the `.uf2` file onto the USB drive that appears.

Audio is sent over HDMI. Boards with an I2S DAC (configurations 8, 13, 14, 17 and 18) can use it instead through the *External Audio* setting; on the Fruit Jam, plugging in headphones selects it automatically. Configuration 15 also plays the sound on its PWM audio jack. Configuration 19 has no HDMI output and always plays the sound through the speaker or the headphone jack of the Fruit Jam, configuration 20 through the speaker of the handheld (on the PicoPocket Royale also its headphone jack).

***

## Fruit Jam Touch Deck

<img src="docs/images/TouchDeck.jpg" width="400" alt="The Fruit Jam Touch Deck 2.8-inch display (Rev A) on a Fruit Jam">

The [Adafruit Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) is a 320 x 240 display that plugs onto the Fruit Jam and is used instead of a monitor. There is no HDMI output. Flash `picoMoonCresta_AdafruitFruitJamTouchDeck_arm_piousb.uf2` instead of the Fruit Jam binary.

- With *Tate mode* off, the picture is shown upright, and its 256 lines are scaled to the 240 lines of the display; a line of the display that falls between two lines of the picture shows a mix of both. *Bottom left* and *Bottom right* show it one pixel of the game to one pixel of the display, for the Fruit Jam turned on its side as described for a monitor; see [Display and tate mode](#display-and-tate-mode).
- The settings menu does not offer the screen mode, the scanline type, *External Audio* or the overscan fix for the menus: the display has no scanlines and no overscan, and the sound always comes from the speaker or the headphone jack of the Fruit Jam.
- The touch screen and the buttons of the Touch Deck are not used.
- The USB-C port of the Fruit Jam appears on a computer as a serial port that carries the emulator's log messages, and in USB drive mode also as a drive. Entering and leaving USB drive mode disconnects and reconnects the serial port for about a second, as the drive is added to it and removed again.

***

## PicoPocket and PicoPocket Royale

| PicoPocket | PicoPocket Royale |
|:--|:--|
| <img src="docs/images/PicoPocket.jpg" height="320" alt="A PicoPocket handheld"> | <img src="docs/images/PicoPocketRoyale.jpg" height="320" alt="A PicoPocket Royale with the pico-infonesPlus menu on its display"> |
| Photo: [Megazoid](https://github.com/Megazoids-Hut) | Photo: [Gavin Knight](https://github.com/DynaMight1124) |

The [PicoPocket](https://github.com/Megazoids-Hut/PicoPocket) and the [PicoPocket Royale](https://github.com/Megazoids-Hut/PicoPocket-Royale) are handhelds by Megazoid's Hut, built around a Raspberry Pi Pico or Pico 2. They have a 320x240 display, a D-pad, four buttons, a speaker and a microSD card slot. The PicoPocket is also described on [Hackster.io](https://www.hackster.io/megazoid/picopocket-cb00f7). Both use the same file, `picoMoonCresta_PicoPocket_arm.uf2`. This emulator needs an RP2350, so it runs only on the Pico 2 versions of the handhelds.

- **Controls:** the D-pad, A and B are the controls of player 1, with the buttons of a NES controller: **B** and **A** fire. X (top left) is SELECT, which inserts a coin, and Y (top right) is START, so X + Y opens the settings menu.
- **Picture:** as on the [Fruit Jam Touch Deck](#fruit-jam-touch-deck), and the settings menu leaves out the same entries. The display takes about 19.5 ms to receive a picture, so it shows about 51 pictures per second; the game itself keeps its full speed.
- **Colors:** the display of the PicoPocket (2 inch) needs its colors inverted, the display of the PicoPocket Royale (2.8 inch) does not. Colors are not inverted by default. If the picture looks like a photographic negative, set **Invert Colors** in the settings menu to ON. The choice is stored in `/lcd.txt` on the SD card and applies to every emulator and to [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader). The file can also be written on a computer: the line `INVERT=1` inverts the colors, `INVERT=0` does not.
- **Sound:** through the speaker, and on the PicoPocket Royale also through the headphone jack. *Volume* in the settings menu sets the level.
- **No PSRAM** is needed: the game runs in the internal memory of the RP2350.

***

## Controls

Moon Cresta has a two-way joystick and one fire button. Two players take turns on the same controls.

Every face button fires. On a NES controller, **B** and **A** fire, each with its own rapid fire setting. On a controller with four face buttons (SNES, Xbox, PlayStation, Wii Classic), the *Button Layout* setting in the settings menu chooses which buttons take those settings, as in pico-infonesPlus. **NES**, the default, uses them as a NES controller: the bottom button fires as B and the right one as A. **SNES** uses them as SNES games do: the left button fires as B and the bottom one as A. All arcade games share the setting.

| Action | NES controller | Button Layout SNES | Button Layout NES | Keyboard |
| --- | --- | --- | --- | --- |
| Fire, with *Rapid Fire on B* | B | Y | B | Z |
| Fire, with *Rapid Fire on A* | A | B | A | X |
| Fire, single shots | - | A or X | Y or X | C or V |

The two layout columns name the buttons as on a SNES controller. On an Xbox pad, SNES Y, B, A and X are X, A, B and Y; on a PlayStation pad they are Square, Cross, Circle and Triangle.

| Controller | Moon Cresta |
| --- | --- |
| D-pad left / right | Move the ship |
| SELECT | Insert a coin (on release) |
| START | 1 player start |
| D-pad up | 2 player start |
| START on a second USB controller | 2 player start |
| START + A | Frame rate display on/off |
| SELECT + START | Settings menu |

USB game controllers, NES and SNES controllers on the GPIO ports and the Wii Classic controller are supported, as in the other emulators of this family. On the PicoPocket handhelds, their own buttons are the controls of player 1; see [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale). A USB keyboard plays as a NES controller: the arrow keys move, **S** is START and **A** is SELECT. The rapid fire settings, *Rapid Fire on B* and *Rapid Fire on A*, are named after the NES controller's buttons, so one of them can fire single shots and the other fire automatically. The coin is inserted when SELECT is released, and only when no other button was pressed while it was held, so opening the settings menu does not insert a coin. While START is held, A switches the frame rate display (top left, in the border) on or off, and the other face buttons do nothing; the same setting is also in the settings menu.

The game starts with its factory defaults: an upright cabinet, a bonus ship at 30,000 points, English text, and 1 coin for 1 credit. Apart from the cabinet, these can be changed in the settings menu; see [DIP switches](#dip-switches).

***

## Display and tate mode

Moon Cresta was made for a monitor mounted on its side: the original picture is 224 pixels wide and 256 pixels tall. The *Tate mode* setting chooses how it is shown:

| Tate mode | Picture | For |
| --- | --- | --- |
| Off (default) | Turned upright and shown in the centre of the screen. On boards with HSTX video output, all 256 lines are scaled to the height of the screen; a screen line that falls between two lines of the picture shows a mix of both. On boards with PicoDVI output, the 256 lines are fitted into the 240 of the screen by leaving out every sixteenth line. | A normal monitor or TV |
| Bottom left | The original 256 x 224 picture, unrotated and pixel exact. | A monitor turned 90 degrees clockwise, so that its bottom edge is on the left |
| Bottom right | The same picture, rotated by 180 degrees. | A monitor turned 90 degrees counter-clockwise, so that its bottom edge is on the right |

The setting takes effect immediately and is saved with the other settings. The settings menu itself is not rotated.

<table>
  <tr>
    <td><img width="320" alt="Tate mode Bottom left: the eyes wave shown unrotated, the score along the left edge" src="docs/screenshots/tate-bottom-left.png" /></td>
    <td><img width="320" alt="Tate mode Bottom right: the same picture rotated by 180 degrees, the score along the right edge" src="docs/screenshots/tate-bottom-right.png" /></td>
  </tr>
  <tr>
    <td align="center">Bottom left</td>
    <td align="center">Bottom right</td>
  </tr>
</table>

Both pictures appear upright once the monitor is turned as described in the table above.

***

## Settings menu

**SELECT + START** opens the settings menu during the game. Besides *Tate mode*, it offers the screen mode with or without scanlines (on boards with HSTX output; PicoDVI boards have no scanlines), the FPS overlay, audio on/off, the button layout, rapid fire on A and on B, the external audio output, the volume of the speaker or audio jack on the Fruit Jam, the Feather RP2350 with the TLV320DAC3100, the Olimex RP2040-PICO-PC and the PicoPocket handhelds (a short tune plays while it is selected), *Invert Colors* on the PicoPocket handhelds, the Fruit Jam VU meter, *Reset Game*, the game's [DIP switches](#dip-switches), the controller test, BOOTSEL mode, USB drive mode, the [theme, startup tune and button clicks](#graphical-menu) of the menu and *System info*. When started from pico-bootLoader, it also offers *Return to boot loader*.

The settings are stored on the SD card in `/settings_ARC.dat`, a file shared by all arcade games of this family. The game has no save states, and high scores are not kept after a reset or power cycle.

### Graphical menu

<img src="docs/screenshots/graphical-menu.png" alt="The splash screen, the settings over a running game, the game's DIP switches and a message about the game files">

- The settings and the messages have the same look, with the colors selected with **Theme** in the settings menu: *Dark*, *Light* or *NES grey*. The settings open in a panel; during a game, the game remains visible around and through it.
- Changed settings are saved when the settings are closed, also when that is done with an entry such as *Reset Game*. **UNDO** takes back the changes made since the settings were opened, and **DEFAULT** restores the default values; SELECT goes to these two buttons. A change that restarts the board or the game asks for confirmation first.
- The monitor of the cabinet on the splash screen shows a title screen and a few seconds of the game, repeated for as long as the splash screen is shown.
- A short tune is played with the splash screen, and the line under the title ends in a firework on its last chord. The game then starts. The tune starts 4 seconds after the video signal, because a monitor needs a few seconds before it shows a picture. Any button closes the splash screen and ends the tune. The tune can be turned off with **Startup tune** in the settings menu. The splash screen is not shown when the emulator is started from pico-bootLoader.
- With **Button clicks** in the settings menu, a short click is heard when a button is pressed in the settings. It is off by default.
- **System info** in the settings menu shows the version, the board the program was built for, a QR code that links to this repository, and the available space and size of the SD card, the flash memory, the internal SRAM and PSRAM.

### DIP switches

The settings menu also lists the DIP switches of the game, under a heading of their own:

| Setting | Choices |
| --- | --- |
| Coinage (coins for credits) | 4 for 1, 3 for 1, 2 for 1, **1 for 1** |
| Free play | **Off**, on |
| Bonus life | **30000**, 50000 |
| Language | **English**, Japanese |

- A changed switch restarts the game when the settings are closed, as the game reads its switches when it starts. The game in progress is lost, so the menu asks for confirmation first.
- **UNDO** leaves the switches as they were.
- **DEFAULT** selects the values shown in bold. These are the settings the game has when nothing was changed.

The coin button is the first coin slot. Free play is a setting of the coinage switches of the second slot, and is offered on a row of its own. The following switches are not offered: the cabinet, because the flipped picture of a cocktail cabinet is not emulated, and the other settings of the second coin slot, because there is one coin button.

The choices are kept on the SD card in `/SAVES/MOONCRESTA/MOONCRESTA.DIP`, a short text file with a line per bank of switches, such as `dsw1=0c`. Without the file, or when it cannot be read, the game uses its defaults, so deleting the file restores them. Anything in the file that is not a choice of a menu row is ignored.

***

## Building from source

Requirements: the Raspberry Pi Pico SDK (`PICO_SDK_PATH`), Pico-PIO-USB (`PICO_PIO_USB_PATH`) for the configurations that use it, the `arm-none-eabi` toolchain and `picotool`.

```sh
git clone --recursive https://github.com/PicoPlus-devel/pico-mooncresta.git
cd pico-mooncresta
./bld.sh -c 8 -2        # one configuration: HW_CONFIG 8 (Fruit Jam)
./bld.sh -b -c 8 -2     # the same, built for pico-bootLoader (releases_bl/)
./buildAll.sh           # every supported configuration (releases/)
./bld.sh -h             # all options
```

Every configuration must be built with `-2` (RP2350).

The instruction loop of the Z80 core, `mooncresta/z80_ops.h`, is generated from MAME's opcode list `mooncresta/z80.lst` and is checked in, so the build does not need Python. After a change to the list, regenerate it with `tools/z80gen.py mooncresta/z80.lst mooncresta/z80_ops.h`. The built-in screensaver image (`DefaultSS444.c`, `DefaultSS555.c`) and the pico-bootLoader menu artwork are built by `tools/mkartwork.py`. The pictures of the game in this artwork are captured from your own ROM set by the host harness, and then laid out in the style of the bootloader's two themes.

```sh
hosttest/build.sh
tools/capture_footage.sh ~/roms/arcade/MOONCRESTA /tmp/mcr_footage
tools/mkartwork.py --footage /tmp/mcr_footage --bootloader ../pico-bootLoader/emu/assets
```

`capture_footage.sh` keeps one frame per second of a scripted game in `/tmp/mcr_footage/frames`, and copies five of them to the names `mkartwork.py` reads (`badge`, `left`, `middle`, `right` and `screensaver.ppm`). Copy another frame over one of these names to change what that part of the artwork shows. Afterwards, run the bootloader's `tools/png2raw.py` on the two tiles to rebuild their `.444`/`.555` caches.

The picture of the splash screen (`splash_picture.h`) is made from `assets/SplashPicture.png` with pico_shared's `tools/mkpicture8.py`. The moving picture on the cabinet's monitor is made by the same tool from frames of Moon Cresta, captured with the host harness.

### Host test harness

The emulated board in `mooncresta/` is plain C without Pico dependencies, and also builds for Linux:

```sh
hosttest/build.sh
./hosttest/mcr_host ~/roms/arcade/MOONCRESTA 3600 300 hosttest/out --coin 1800 --start 1860 --play 1920 --wav hosttest/out/game.wav
python3 hosttest/ppm2png.py hosttest/out/frame_02400.ppm
./hosttest/dip_test
./hosttest/zex_host zexdoc.com zexall.com
```

`mcr_host` loads the ROM set through the same loader as the firmware, runs the given number of frames with scripted input, writes every Nth frame as a 320 x 240 PPM in the chosen orientation (`--tate 0|1|2`) and the sound as a WAV file. `--tall` writes instead the 640 x 480 picture that a board with HSTX video output shows with *Tate mode* off. `zex_host` runs the ZEXDOC and ZEXALL instruction exercisers on the Z80 core; the test programs are not part of this repository.

`dip_test` checks the file of the [DIP switches](#dip-switches) against a simulated FatFs, and the table of the game; it needs no ROM set. `mcr_host --dip-list` prints the rows of the DIP switches, and `--dip ROW=CHOICE` sets one from the start of a run, with the numbers that `--dip-list` shows. `--keys F:MASK` holds inputs from frame F for 4 frames, for example several coins.

***

## Credits and licence

- Galaxian and Moon Cresta driver and video emulation: the MAME project, by Aaron Giles, Couriersud, Stephane Humbert and Robbbert. Sound: Couriersud, with the discrete sound modules of K. Wilkins and Derrick Renaud. Z80 CPU core: Juergen Buchmueller and Andrei I. Holub. These parts are under the BSD-3-Clause licence; see [mooncresta/LICENSE](mooncresta/LICENSE).
- miniz (inflate and CRC32): Rich Geldreich and others; see the licence text in [third_party/miniz/miniz.c](third_party/miniz/miniz.c).
- updateAll, the ROM set installer included in the releases as `updateAll.exe`: [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader/tree/main/updateAll), under the GNU General Public License v3.0, built with miniz and cJSON (MIT licence). Its source is in that repository.
- Framework, menu, display, audio and controller support: [pico_shared](https://github.com/PicoPlus-devel/pico_shared) and the sister projects listed above.

### Use of AI

The adaptation of the emulation to the RP2350, the board glue, the host harness and the performance and memory work were developed by Frank Hoedemakers with the help of [Anthropic Claude](https://www.anthropic.com/claude) (Opus 5.5, Opus 5.6 and Fable 5.2).

### Licence

pico-mooncresta is distributed under the GNU General Public License v3.0; see [LICENSE](LICENSE).

Moon Cresta is copyright 1980 Nichibutsu (Nihon Bussan). This project is not affiliated with Nichibutsu or with the MAME project.
