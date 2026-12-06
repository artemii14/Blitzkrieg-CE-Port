# Blitzkrieg (GD 2.2091 Port)

> **Geometry Dash 2.2091 / Geode v6.1.0 port** of [ZhulinskiiDanil/blitzkrieg](https://github.com/ZhulinskiiDanil/blitzkrieg) v2.3.5 (originally for GD 2.2081 / Geode v5).
> Builds for **Windows, macOS, iOS, Android 32-bit and Android 64-bit** on GitHub Actions.

**Blitzkrieg** turns the Blitzkrieg training method into an automatic practice tracker for Geometry Dash.

No spreadsheets. No manual run tracking.

Create a profile, play the level, and let the mod track your **runs, stages, attempts, playtime, and progress** automatically.

## Features

- **Automatic run tracking** during gameplay
- **Attempts and playtime** tracked per range and stage
- **Best Run** tracking for each range
- **First Clear** statistics
- **Repeated passes** and pass-rate tracking
- **Stage Browser** for completed and upcoming stages
- **Stage Graph** for attempts and playtime
- **Multi-Level Profiles** for sharing progress between level copies
- **Noclip and speedhack detection** so invalid runs can be ignored
- **Custom notifications and SFX**
- **Streamer Mode**
- **Curated startpos copies**

## Quick Start

1. Create or find a level copy with **start positions**. Around **12-18 start positions** is recommended.
2. Open Blitzkrieg and create a profile.
3. Blitzkrieg generates the training stages automatically.
4. Start playing.

The same profile can be connected to multiple levels, for example a startpos copy and the original level.

## How Runs Are Assigned

Each gameplay attempt is assigned to exactly one range. Only that range receives `attempts`, `timePlayed`, `bestRun`, and a possible `PASS`.

Blitzkrieg first collects all ranges actually touched by the run. If at least one touched range is unchecked, checked ranges are ignored for target selection.

Among touched unchecked ranges, the mod first prefers a range the run can fully complete. If several are passable, the range with the smallest `from` is selected; if `from` is equal, the smaller range is preferred.

If no unchecked range can be completed, the attempt is assigned to the unchecked range that was covered the most proportionally by the run.

If all touched ranges are already checked, the same idea is applied to checked ranges. A fully covered checked range still counts as another pass.

```text
Touched(range) =
    min(runEnd, to) - max(runStart, from) > eps

Passable(range) =
    runStart <= range.from + eps
    &&
    runEnd + eps >= range.to

Coverage(range) =
    overlap / (range.to - range.from)

1 attempt -> 1 target range
```

### Examples

```text
20->40 | 10->30 unchecked, 20->30 unchecked, 30->40 unchecked
-> 20->30 stats + PASS

25->28 | 10->30 unchecked, 20->35 unchecked, 25->40 unchecked
-> 25->40 stats

40->60 | 30->50 unchecked, 50->70 unchecked
-> 30->50 stats

65->100 | 50->70 checked, 70->85 unchecked, 85->100 unchecked
-> 70->85 stats + PASS

0->100 | 0->20 checked, 20->40 checked, 40->60 unchecked,
          60->80 unchecked, 80->100 unchecked
-> 40->60 stats + PASS
```

The important rule is simple: one attempt always belongs to one target range. Stats and `PASS` are never split between different ranges.

## Recommended Setup

For the most reliable tracking, using **2.1% percentages** while practicing Blitzkrieg is recommended.

The mod can be used together with `zsa.percentage-toggle`.

## Tutorials

- **English:** https://youtu.be/v2CqPpV1kds
- **Spanish:** https://youtu.be/3zeuT4ggzZk
- **Russian:** https://youtu.be/d6jAYVD1144

## Installation (GD 2.2091)

1. Install **Geode v6.1.0 or newer** for Geometry Dash **2.2091**.
2. Download **`zhulis.blitzkrieg.geode`** from **Releases** (`v2.3.7` or the latest `ci-gd2.2091` CI build). If your GitHub account has Actions artifact quota available, it is also attached to each successful Actions run as `zhulis.blitzkrieg-gd2.2091`.
3. Place it in `geode/mods` (or drag it into the Geode mods menu).
4. Make sure the required dependencies are installed (Geode downloads them automatically):
   - `cvolton.level-id-api` **>= v2.1.0**
   - `geode.node-ids` **>= v1.24.1**

Existing profiles and session data are kept unchanged — this port keeps the same `zhulis.blitzkrieg` mod ID and save layout.

## Building on GitHub Actions

The workflow in [`.github/workflows/multi-platform.yml`](.github/workflows/multi-platform.yml) compiles all five platforms against Geode SDK **v6.1.0** and GD **2.2091** bindings, then merges them into a single multi-platform `zhulis.blitzkrieg.geode`:

- **Every push / manual run** (`Actions → Build Geode Mod (GD 2.2091) → Run workflow`) updates the rolling prerelease **`ci-gd2.2091`** with the merged `zhulis.blitzkrieg.geode`. Release assets are used for staging so builds still publish when the account's 500 MB private-repo Actions artifact quota is full; an Actions artifact is also uploaded whenever quota is available.
- **Pushing a `v*` tag** (for example `git tag v2.3.6 && git push origin v2.3.6`) publishes `zhulis.blitzkrieg.geode` to the GitHub Release for that tag, using the matching section of `changelog.md` as release notes.
- Pull requests from forks build all five platforms without touching Releases.

### Building locally

Requires CMake 3.29+, a C++23 compiler (Clang 19+ / Apple Clang in Xcode 16.3+) and Geode CLI v4+:

```sh
geode sdk install
geode sdk update v6.1.0
geode sdk install-binaries --platform win   # use mac / ios / android64 as needed
cmake -B build -DCMAKE_BUILD_TYPE=Release -G Ninja -DGEODE_TARGET_PLATFORM=Win64
cmake --build build --config Release
```

## Credits

Original mod by **[Zhulis](https://github.com/ZhulinskiiDanil/blitzkrieg)**.

The **Blitzkrieg training method** was originally created by [Rudder](https://www.youtube.com/@TheRealRudder).

Blitzkrieg automates the tracking workflow around that training method.

## Support

Found a bug or need help?

- **Discord:** https://discord.gg/duuG4RqJKh
- **Homepage:** https://www.blitzkrieg-mod.com
- **Source:** https://github.com/ZhulinskiiDanil/blitzkrieg

Bug reports and feature requests can also be submitted through GitHub Issues.
