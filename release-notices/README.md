# Distribution notices

NeoDS is by Ben Ingram, with the BlocksDS port maintained by DS-Homebrew.
SombrAbsol designed the icon. The original terms and credits remain in
`readme.md`; NeoDS, Cyclone and DrZ80 permit noncommercial use. These notices
do not relicense the inherited code. The converter retains its separate
MAME/zlib notices in source.

The argv and DSi SD changes build on DS-Homebrew commit
`6cd27250b217f244f31b31c33304a87ae35a518e`. Keep these notices with the binary.
No game, commercial BIOS or converted game is included. A converted `.neo`
contains the BIOS selected by its owner during conversion.

## SDK source

The build uses BlocksDS 1.25.0, SDK commit
`da93ad5cda6f3aea01769959b3ef7b3c5dd93673`, and Wonderful GCC 16.2.0.
The retained SDK files are full, unchanged notice texts.

- [BlocksDS SDK and CRT source](https://codeberg.org/blocksds/sdk/src/commit/da93ad5cda6f3aea01769959b3ef7b3c5dd93673)
- [libnds source selected by that SDK](https://codeberg.org/blocksds/sdk/src/commit/da93ad5cda6f3aea01769959b3ef7b3c5dd93673/libs/libnds)
- [Picolibc source](https://codeberg.org/WonderfulToolchain/wf-picolibc/src/commit/770d868896622d726129fa99168d5d20160d0f55)
- [Wonderful toolchain](https://wonderful.asie.pl/)

CRT MPL-2.0 covered source is available at the pinned SDK link above. The
packaged source contains the modified emulator, its cores and build scripts;
the unmodified SDK/toolchain are external build dependencies.
