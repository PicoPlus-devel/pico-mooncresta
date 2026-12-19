# pico-mooncresta

**v0.4** adds support for the Adafruit Fruit Jam Touch Deck and a *Button Layout* setting, extends the volume setting to more boards, and lets USB controllers recover by themselves when they briefly stop responding.

An emulator of the arcade game Moon Cresta (Nichibutsu, 1980) for RP2350 boards with DVI/HDMI output. Besides HDMI, LCD screens are supported, starting with the Fruit Jam Touch Deck.

# General Info

[Binaries for each configuration and PCB design are at the end of this page](#downloads___).

[See the readme for the supported boards, the game data and the controls](https://github.com/PicoPlus-devel/pico-mooncresta#readme)

> [!IMPORTANT]
> An **RP2350** board is required. The original RP2040 (Pico 1) is not supported.

# Changelog

## v0.4

- **Adafruit Fruit Jam Touch Deck.** The game now runs on an Adafruit Fruit Jam with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor, with sound from the speaker or the headphone jack of the Fruit Jam. *Tate mode* works with the Fruit Jam turned on its side. See [Fruit Jam Touch Deck](https://github.com/PicoPlus-devel/pico-mooncresta#fruit-jam-touch-deck) in the readme.
- **USB controllers.** A USB controller that briefly stopped responding stayed unresponsive until it was plugged in again. It now recovers by itself.
- **Button layout.** Controllers with four face buttons follow the new *Button Layout* setting, as in pico-infonesPlus. It chooses the buttons that take the rapid fire settings, which are named after the NES controller's buttons. NES, the default, gives *Rapid Fire on B* to the bottom button and *Rapid Fire on A* to the right one, as before. SNES gives them to Y and B. The other two buttons now fire single shots. A NES controller works as before.
- **Volume.** *Fruit Jam Volume Control* in the settings menu is now called *Volume* and also sets the level of the Feather RP2350 with the TLV320DAC3100 and the audio jack of the Olimex RP2040-PICO-PC. A short tune plays while it is selected, so you can hear the level.

## v0.3.1

- Includes the changes of v0.3_bl below, which so far were only in pico-bootLoader's SD-card archive.
- The settings menu now marks SAVE with an asterisk when a DIP switch is changed, as it does for the other settings.

## v0.3_bl

This version is built for [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) only, and is included in its SD-card archive. It has no release of its own: without pico-bootLoader, keep using v0.3.

- **Attract mode.** pico-bootLoader's new attract mode can now start the game when its ROMs are on the card; it then plays its own demo. Press any button to play yourself.
- Built with Pico SDK 2.3.1. This leaves a little more memory free, about 4.4 KB.

## v0.3

- **The DIP switches can now be changed in the settings menu**: coins per credit, free play, the bonus life and the language. Saving a change restarts the game. The choices are kept on the SD card. The readme lists them.
- **Pico Computer 3.** The game now runs on the [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3): HDMI, sound through HDMI or the audio jack, USB controllers, and NES or SNES controllers and a Wii Classic controller on the I/O header. The pin assignment may still change. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme. Thanks to javavi.
- **PCB for the Waveshare RP2350-PiZero.** The game now runs on a PCB for the Waveshare RP2350-PiZero, designed by szuping: HDMI, sound through HDMI or the audio jack, a USB controller on the PIO-USB port, NES and SNES controller ports, and a socket for an ESP32 module that connects Bluetooth controllers through [BlueRetro](https://github.com/darthcloud/blueretro). The PCB design is not yet available. See [PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) in the pico-infonesPlus readme.
- **NES and SNES controllers on the controller ports are now read with the same timing as a real console**, on all boards. Thanks to javavi.
- Under pico-bootLoader, the settings menu entry that goes back to the bootloader is now called **Return to boot loader**.
- Fixed: on boards with HSTX video, with *Display Mode* set to DVI, the picture could randomly drop out, and now and then a single line was shown shifted to the right for one frame.
- **Pico Computer 3** (updated 15 November 2026): the NES and SNES controllers on the I/O header moved to other pins. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme for the new pins, and download `picoMoonCresta_PicoComputer3_arm.uf2` again.

## v0.2.3

- **No scanlines on boards with PicoDVI output.** With *Tate mode* off they did not display well, so the scanline screen mode is no longer offered on these boards. A saved scanline setting switches to the mode without scanlines.
- **USB keyboard in the menus.** Enter selects and Esc goes back.
- Fixed: on the Adafruit Fruit Jam and other boards with PIO-USB, USB controllers were often not found at start-up.

## v0.2.2

- The release now includes updateAll.exe, which installs the ROM set on the SD card from a Windows computer. The readme explains how to use it.

## v0.2.1

- **Every line of the picture is shown** on boards with HSTX video output, such as the Adafruit Fruit Jam, when *Tate mode* is off. Before, one line in sixteen was left out.

## v0.2

- **Settings are shared with the other arcade games** of this family and stored in `/settings_ARC.dat`. Settings saved by v0.1 are not carried over, so they return to their defaults once.
- **Quieter sound on the I2S DAC** (Fruit Jam headphone jack, external audio): it was too loud.
- The menu colour settings are no longer shown in the settings menu.

## v0.1

Initial release.

- Moon Cresta with sound, on every RP2350 board of this family. PSRAM is not needed.
- The game ROMs are not included. Copy MAME's `mooncrst.zip` to `/roms/arcade/MOONCRESTA` on the SD card, as it is or unzipped. Missing files are named on screen.
- **Tate mode** setting: the picture is turned upright for a normal screen, or shown unrotated for a monitor turned on its side, either way round.
- A and B both fire, each with its own rapid fire setting.
- Can be started from pico-bootLoader, where it appears in the Arcade category.

<a name="downloads___"></a>
## Downloads by configuration

Binaries for each configuration are listed below. Only RP2350-based boards are supported; no RP2040 / Pico 1 binaries are provided.

Wiring and assembly are the same as for the NES emulator; see the [pico-infonesPlus documentation](https://github.com/PicoPlus-devel/pico-infonesPlus#setup) for the RP2350 boards listed below.

### Standalone boards

| Board | Binary |
|:--|:--|
| Adafruit Metro RP2350 | [picoMoonCresta_AdafruitMetroRP2350_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitMetroRP2350_arm.uf2) |
| Adafruit Fruit Jam | [picoMoonCresta_AdafruitFruitJam_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitFruitJam_arm_piousb.uf2) |
| Adafruit Fruit Jam with the Fruit Jam Touch Deck | [picoMoonCresta_AdafruitFruitJamTouchDeck_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitFruitJamTouchDeck_arm_piousb.uf2) |
| Adafruit Feather RP2350 with TLV320DAC3100 | [picoMoonCresta_AdafruitFeatherRP2350_TLV320DAC3100_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitFeatherRP2350_TLV320DAC3100_arm_piousb.uf2) |
| Waveshare RP2350-PiZero | [picoMoonCresta_WaveShareRP2350PiZero_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_WaveShareRP2350PiZero_arm_piousb.uf2) |

### Breadboard

| Board | Binary |
|:--|:--|
| Pico 2 | [picoMoonCresta_AdafruitDVISD_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitDVISD_pico2_arm.uf2) |
| Pimoroni Pico Plus 2 | [picoMoonCresta_AdafruitDVISD_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitDVISD_pico2_arm.uf2) |

### PicoNES PCB (PCB required)

| Board | Binary |
|:--|:--|
| Pico 2 / Pico 2 W | [picoMoonCresta_AdafruitDVISD_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitDVISD_pico2_arm.uf2) |
| Pimoroni Pico Plus 2 | [picoMoonCresta_AdafruitDVISD_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_AdafruitDVISD_pico2_arm.uf2) |

PCB: [pico_nesPCB_v2.6.zip](https://github.com/PicoPlus-devel/pico-infonesPlus/releases/latest/download/pico_nesPCB_v2.6.zip). [Readme](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2)

3D-printed case: [thingiverse.com/thing:6689537](https://www.thingiverse.com/thing:6689537). When the board is fitted on male headers, use the latest top cover; the older covers assume a Pico soldered flat and leave no room for the USB cable.

### PicoNES Mini PCB, Waveshare RP2350-Zero (PCB required)

| Board | Binary |
|:--|:--|
| Waveshare RP2350-Zero | [picoMoonCresta_WaveShareRP2350ZeroWithPCB_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_WaveShareRP2350ZeroWithPCB_arm.uf2) |

PCB: [Gerber_PicoNES_Mini_PCB_v2.0.zip](https://github.com/PicoPlus-devel/pico-infonesPlus/releases/latest/download/Gerber_PicoNES_Mini_PCB_v2.0.zip)

3D-printed case: [thingiverse.com/thing:7041536](https://www.thingiverse.com/thing:7041536)

### PicoNES Micro PCB, Waveshare RP2350-USBA (PCB required)

[Binary](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_WaveShare2350USBA_arm_piousb.uf2)

PCB: [Gerber_PicoNES_Micro_v1.2.zip](https://github.com/PicoPlus-devel/pico-infonesPlus/releases/latest/download/Gerber_PicoNES_Micro_v1.2.zip)

[Build guide](https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/)

### Pimoroni Pico DV

| Board | Binary |
|:--|:--|
| Pico 2 / Pico 2 W | [picoMoonCresta_PimoroniDVI_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_PimoroniDVI_pico2_arm.uf2) |
| Pimoroni Pico Plus 2 | [picoMoonCresta_PimoroniDVI_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_PimoroniDVI_pico2_arm.uf2) |

### SpotPear HDMI

For more info about the SpotPear HDMI see https://spotpear.com/index/product/detail/id/1207.html and https://spotpear.com/index/study/detail/id/971.html.

| Board | Binary |
|:--|:--|
| Pico 2 / Pico 2 W | [picoMoonCresta_SpotpearHDMI_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_SpotpearHDMI_pico2_arm.uf2) |

### Murmulator M1

For more info about the Murmulator see https://murmulator.ru/.

| Board | Binary |
|:--|:--|
| Pico 2 / Pico 2 W | [picoMoonCresta_MurmulatorM1_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_MurmulatorM1_pico2_arm.uf2) |

### Murmulator M2

For more info about the Murmulator see https://murmulator.ru/.

| Board | Binary |
|:--|:--|
| Murmulator M2 | [picoMoonCresta_MurmulatorM2_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_MurmulatorM2_arm.uf2) |

### Olimex RP2040-PICO-PC

| Board | Binary |
|:--|:--|
| Olimex RP2040-PICO-PC with a Pico 2 | [picoMoonCresta_OlimexPicoPC_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_OlimexPicoPC_arm.uf2) |

### Pico Computer 3

For more info about the Pico Computer 3 see https://github.com/UKTailwind/Pico-Computer-3

| Board | Binary |
|:--|:--|
| Pico Computer 3 (PC3) | [picoMoonCresta_PicoComputer3_arm.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_PicoComputer3_arm.uf2) |

### PCB Waveshare RP2350-PiZero

For more info about this PCB, designed by Liu Szuping, see [PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero). The PCB design is not yet available.

| Board | Binary |
|:--|:--|
| Waveshare RP2350-PiZero (*) | [picoMoonCresta_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-mooncresta/releases/latest/download/picoMoonCresta_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2) |

This binary is only for the RP2350-PiZero on this PCB.

(*) If you fitted this board with PSRAM and it has a non-Winbond flash chip, apply the [flash_config fix](https://github.com/PicoPlus-devel/pico-infonesPlus#psram-with-a-non-winbond-flash-chip) before flashing the emulator.
