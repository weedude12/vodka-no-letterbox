# VODKA: remove letterboxing

Removes the black cinematic bars in GTA VI cutscenes and on the idle camera when the game runs on [VODKA](https://github.com/skuza-oss/vodka). It is a source patch for VODKA **v0.8.1**, and adds a **Remove letterboxing** toggle to the launcher's Display page. With the toggle off, nothing changes.

The same change is open as a pull request: [skuza-oss/vodka#340](https://github.com/skuza-oss/vodka/pull/340). Once it is merged you won't need this repo.

## Use it

This is not a ready-made download: you build VODKA yourself with the patch in it.

```powershell
git clone --branch v0.8.1 https://github.com/skuza-oss/vodka
git clone https://github.com/weedude12/vodka-no-letterbox
cd vodka
git apply ..\vodka-no-letterbox\no-letterbox-v0.8.1.patch
```

Then build it as VODKA's README says, under "Build from source". Build both `vodka.exe` and the launcher, since the toggle is in the launcher.

Turn it on under **Settings > Display > Remove letterboxing**. Without the launcher, set the environment variable `LARP_NO_LETTERBOX=1` before starting the game.

## How it works

The game works out how tall the bars are with one instruction. Before the game starts, the copy of it in memory is changed so the answer is always 0:

| | Instruction at title+0x1914942 | Bytes |
|---|---|---|
| Before | `vmulps xmm0, xmm2, xmm0` | `c5 e8 59 c0` |
| After | `vxorps xmm0, xmm2, xmm2` | `c5 e8 57 c2` |

With a height of 0 the game makes no bars at all, and they don't slide in. The scene is already drawn behind them, so nothing is stretched. Your game files are not changed.

The bytes at and around that spot are checked first. If they don't match, nothing is written and the log gets a warning.

## Limits

- Game build **1.0.2.1** only.
- The intro's title cards are a movie with the bars baked in, so they keep them.
- The launcher text is translated into VODKA's 13 other languages by machine.

## Tested

- In game on an RTX 4080 at 2560x1440: no bars and no slide-in, in cutscenes and on the idle camera. That was with the same memory patch on VODKA 0.6.0.
- The v0.8.1 version here compiles and passes VODKA's GPU and launcher tests. This exact build has not been run in game.

## Credits

- [DriveLab](https://codefloe.com/eswrg1243124srg/DriveLab) (MIT) found the instruction to patch.
- [VODKA](https://github.com/skuza-oss/vodka) by skuza and contributors, which this patches.
- Written with the help of Claude Code.

## License

GPL-3.0-or-later, the same as VODKA. See [LICENSE](LICENSE). Not affiliated with Rockstar Games.
