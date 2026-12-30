![SOLOGAN 1.0.2 — Two string machines. One keyboard.](Identity/SOLOGAN-Cover.png)

# SOLOGAN 1.0.2

**Two string machines. One keyboard.** SOLOGAN is independent firmware for the M-VAVE FM-1, built on Felucca.

![Solina panel](Panels/Solina.png) ![Logan panel](Panels/Logan.png)

Turn ALGORITHM to switch instruments. On Solina, layer six registers and bring in the ensemble. On Logan, balance the two keyboard sections against the monophonic bass and percussion. Recordings of an original Logan String Melody II guided the sound design.

Play up to 12 voices from the touch keys or over USB or TRS MIDI. Tap REC to latch a chord, then hold FX for 0.8 seconds to shape it with a four-stage phaser and plate reverb.

[Download v1.0.2](https://github.com/eduskii/sologan/releases/tag/v1.0.2) · [Installation](INSTALLATION.md) · [Build guide](BUILDING.md) · [Licence and sound sources](LICENSING.md) · [Changes](CHANGELOG.md)

## Hear the factory bank

[Listen to all 16 presets](SOLOGAN-102-Banco.wav) or [play the MIDI file](SOLOGAN-102-Banco.mid) through your FM-1. Solar System and Deep Space each contain eight factory sounds. A fresh installation starts on Solaris with all 16 user slots empty. Existing compatible user banks take precedence over the empty defaults.

## Installation

Read the [English user manual](SOLOGAN-102-User-Manual.pdf) before installing. This firmware replaces the current instrument on your FM-1. SOLOGAN cannot read projects saved by other firmware. Back up before switching.

1. Save any edits and make a full backup with M-Flasher. Keep the backup private and separate from the release files.
2. Select [SOLOGAN-1.0.2.fwsc](SOLOGAN-1.0.2.fwsc) in M-Flasher. Preserve your bootloader and user data. Keep the instrument connected until verification completes.
3. Restart, check the version and start with the volume low. Press SEL to browse. Turn SEL to highlight a sound, then press PLAY to load. Tap REC for HOLD.
4. To return to a previous version, use its known working .fwsc and keep the original device backup. Versions before 0.9.3 cannot read the extended internal backup format.

## Logan and user memories

In ORCH., set Perc and Bass to zero to silence the bass section. The fixed orchestral string layer remains audible through Lower and Upper. The on-screen sliders increase upwards, opposite to the drawbar-style controls on the original Logan.

Reinstalling the firmware can leave earlier user sounds in place. To remove **all 16 active user sounds**, release the keys and pedal, switch off HOLD and let the tail fade. Press SEL, then EDIT. Turn SEL one step left to **Clear USER bank**, press SAVE to review and PLAY to confirm. HOME cancels before confirmation. Wait for **USER cleared**. This preserves the internal backup, GLOBAL settings and factory sounds.

## Included files

- Identity contains the cover, presentation artwork and wordmarks in PNG and SVG.

- SOLOGAN-102-User-Manual.pdf covers the controls, editing, effects, memory, MIDI and installation.
- SOLOGAN-102-Banco.wav is a two-minute recording of the emulator. Each preset plays for 7.5 seconds, starting at F01. A common playback gain and short clip fades are applied.
- SOLOGAN-102-Banco.mid sends notes and program changes. Save edits before playback. Use 120 BPM, MIDI channel 1 or OMNI and Preset FX mode. The Last setting may remember the final program.
- SOLOGAN-CC.csv lists the MIDI controller assignments.
- Source contains the modified Felucca source tree, build tools, licence texts and credits. The upstream README describes Felucca. Follow the SOLOGAN manual for the controls of this version.

## Build and verification

Follow Source/BUILDING.md for the JieLi toolchain, SDK and dependencies. Set JIELI_TOOLCHAIN and AC79_SDK, change into Source and run sh experimental.sh for the SOLOGAN feature set. The installable file is build/SOLOGAN-1.0.2.fwsc. Use the supplied SHA256SUMS to verify the distributed files.

SOLOGAN is independent firmware built on Felucca by Leo Kuroshita and contributors. See Source/LICENSE, Source/LICENSING.md, Source/LICENSES and Source/CREDITS.md for the GPL-3.0-only terms, component licences and acknowledgements. The hardware and instrument names identify the target and the sound references.

## Source changes

SOLOGAN 1.0.2 (2026-12-30) modifies Felucca's application, audio processing, display, input handling, patch storage and packaging for the two string machines. Source/firmware/src/main.c is the application entry point. The build uses the compiled panel data in Source/firmware/src/tiles42.h. Artwork contains historical panel generation scripts and font attribution. Those scripts require separate design inputs and are optional for building the firmware.
