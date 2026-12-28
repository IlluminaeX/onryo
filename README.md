# Onryō: Ghost of Yōtei PC port

**Coming soon. There is nothing to download or play yet.**

**Onryō** is an unofficial, work-in-progress way to play the PS5 game **Ghost of Yōtei** on Windows with AMD graphics cards, using **your own copy** of the game.
No game files are included here, and none will be in any release.

## What it is
This is not a static recompilation. It is a version of the open-source [KytyPS5](https://github.com/KytyPS5/KytyPS5) emulator tuned for this one game: the game's own program runs on your processor, and its graphics are translated to Vulkan.
It builds on [KytyPS5-zm-perf](https://github.com/Z0mbieee547/KytyPS5-zm-perf). On our test PC that version did not get past startup; the changes here made the game playable there.

## Where it stands
Tested on one PC only: Radeon RX 7700 XT, Ryzen 5 9600X, 32 GB RAM, Windows 11.

- Starts, loads a save and reaches real gameplay: opening, first village, first boss fight.
- Real frame rate at 720p with lowered detail settings: about **18 to 23 fps** in the village and the first boss fight. The goal is a steady 30.
- AMD FSR frame generation works and adds in-between pictures. Those are not counted in the numbers above.
- Added: edge smoothing, a loading screen, sharper text with frame generation, shaders prepared before play.

**Known problems**
- Below 30 fps in busy places.
- Distant torches flicker, and flames look soft.
- Birds can snap between poses.
- Some ember and smoke effects are simplified to save time.
- Long sessions and most of the game are untested. Only AMD was tested.

## Planned before the first release
- A steady 30 fps.
- A launcher with settings, and support for RecompLauncher.
- Longer play tests.

## What you will need
- Windows 10 or 11, 64-bit.
- Your own decrypted copy of Ghost of Yōtei, `PPSA26344`, version **02.002.000**, dumped from your own console. This project does not explain how to get one and will not link to one.
- 32 GB RAM and a 12 GB graphics card are what we test with. Lower limits are not known.

## Source
| Folder | Contents |
|---|---|
| `engine/amd.patch` | All our engine changes, as one patch for KytyPS5-zm-perf |
| `engine/commits.txt` | The list of those changes |
| `game-patches/` | Resolution and detail patches, applied in memory only; your game files are not changed |
| `play.ps1` | Start script with the settings we use |
| `tests/` | Checks for the shader changes on the graphics card |

[BUILDING.md](BUILDING.md) explains how to build it. It is for developers and has not been tried on a second PC.

## Credits
- **Sucker Punch Productions** and **Sony Interactive Entertainment**: Ghost of Yōtei.
- **InoriRus**: [Kyty](https://github.com/InoriRus/Kyty). The **KytyPS5** team: [KytyPS5](https://github.com/KytyPS5/KytyPS5).
- **Erlou93**: [KytyPS5-Erlou](https://github.com/Erlou93/KytyPS5-Erlou), with parts from chenxiao07, Senaxx, yumlevi, CarRamRod-963, nmzik and superkeka.
- **Z0mbieee547**: [KytyPS5-zm-perf](https://github.com/Z0mbieee547/KytyPS5-zm-perf), the direct base.
- **DarthPotato**: [yotei-patches](https://github.com/DarthPotato/yotei-patches) (CC0), the detail and ray tracing patches. **Adithya0765**: their 02.002 versions. **shahulmubeen-a**: the 1080p output patch.
- **rwwo8**: [yotei-port](https://github.com/rwwo8/yotei-port), read for its notes.
- **AMD**: FidelityFX Super Resolution (not included here).
- Written with the help of Claude (Anthropic).

## Licence and legal
GPL-2.0, like the engine it is based on: see [LICENSE](LICENSE).
Not affiliated with, or endorsed by, Sony Interactive Entertainment or Sucker Punch Productions. All names belong to their owners.
Please never post game files, dumps or saves in issues.
