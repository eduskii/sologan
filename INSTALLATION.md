# Install SOLOGAN on the M-VAVE FM-1

1. Save your changes and make a full device backup with [M-Flasher](https://jvitkauskas.github.io/m-apps/flasher/). Keep a copy and the previous working installer.
2. Download the single .fwsc file from the [release](https://github.com/eduskii/sologan/releases/tag/v1.0.2). Verify it against SHA256SUMS.txt.
3. Select the firmware installation operation in M-Flasher. Check the target device and the proposed changes. Preserve the bootloader and user data. Keep the FM-1 connected until verification is complete.
4. Restart at a low volume. Check version 1.0.2, play F03 Stardust and F08 Nebula and test both instrument panels.

SOLOGAN uses its own preset format. It cannot load other firmware projects or guarantee their preservation. It looks for a compatible bank or an available pair of storage sectors. Back up before switching. Reinstalling SOLOGAN may recover existing SOLOGAN memories. To clear U01–U16 see page 7 of the [manual](SOLOGAN-102-User-Manual.pdf).

For rollback use the known working firmware for this FM-1. To recover earlier data use your own full backup from this same instrument.
