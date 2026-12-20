# VODKA-NoLetterbox

Removes the black cinematic bars in GTA VI cutscenes and on the idle camera. It is a small mod for a stock [VODKA](https://github.com/skuza-oss/vodka): no changes to vodka.exe, and your game files are never touched.

> **On VODKA 0.9.0 or newer you don't need this mod.** Letterbox removal is built in there (from [PR #340](https://github.com/skuza-oss/vodka/pull/340)): turn it on with the launcher's letterbox toggle, or set `LARP_NO_LETTERBOX=1`. This DLL is for VODKA 0.8.1. If you leave it in `mods` after updating, it does no harm: it finds nothing to change and says so in its log.

## Install

1. Download **VODKA-NoLetterbox-1.0.0.zip** from the [latest release](https://github.com/weedude12/vodka-no-letterbox/releases/latest) and open it.
2. Put `VODKA-NoLetterbox.dll` in the `mods` folder beside `vodka.exe`. Make the folder if it isn't there.
3. Start the game as usual.

To turn it off, take the DLL out of `mods` and restart the game.

**Not working?** Open `VODKA-NoLetterbox.log`, next to the DLL. It says whether the bars were removed, and why not. If there is no log, the DLL wasn't loaded: check that it is in the right `mods` folder and that native mods aren't turned off in the launcher.

## Limits

- Game build **1.0.2.1** only. On any other build it changes nothing and says so in the log.
- The intro's title cards are a movie with the bars baked in, so they keep them.

## How it works

The game works out how tall the bars are with one instruction. The mod changes the copy of it in memory, so the answer is always 0:

| | Instruction at title+0x1914942 | Bytes |
|---|---|---|
| Before | `vmulps xmm0, xmm2, xmm0` | `c5 e8 59 c0` |
| After | `vxorps xmm0, xmm2, xmm2` | `c5 e8 57 c2` |

With a height of 0 the game makes no bars at all, and they don't slide in. The scene is already drawn behind them, so nothing is stretched. The bytes at and around that spot are checked first, and nothing is written if they differ.

## Building

Run `build.cmd` (MSVC, Visual Studio 2022 with "Desktop development with C++"). Output: `VODKA-NoLetterbox.dll`.

`build.cmd test` also builds `test.exe`, which checks the DLL against the game image VODKA keeps in its cache, without running the game (see `tests\test.c`).

## As a launcher toggle instead

The same change is open as a pull request to VODKA, with a **Remove letterboxing** toggle in the launcher: [skuza-oss/vodka#340](https://github.com/skuza-oss/vodka/pull/340). If you build VODKA yourself, `patch\no-letterbox-v0.8.1.patch` is that change for v0.8.1 (`git apply` it). You don't need the mod as well.

## Credits and license

- [DriveLab](https://codefloe.com/eswrg1243124srg/DriveLab) (MIT) found the instruction to patch.
- [VODKA](https://github.com/skuza-oss/vodka) by skuza and contributors.
- Written with the help of Claude Code.

GPL-3.0-or-later, the same as VODKA. See [LICENSE](LICENSE). Not affiliated with Rockstar Games.
