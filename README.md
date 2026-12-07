# Blitzkrieg [UNOFFICIAL] — GD 2.2091 Port

> ### ⚠️ UNOFFICIAL COMMUNITY PORT — NOT THE OFFICIAL BLITZKRIEG MOD
>
> This repository is an **unofficial, fan-made port** of the MIT-licensed [Blitzkrieg](https://github.com/ZhulinskiiDanil/blitzkrieg) mod v2.3.5 (originally for GD 2.2081 / Geode v5 by **Zhulynskyi Danylo / Zhulis**) to **Geometry Dash 2.2091 / Geode v6.1.0+**, with additional GD 2.2091 crash fixes.
>
> **Not affiliated with, endorsed by, sponsored by, or supported by Zhulis, the official Blitzkrieg team, or RobTop Games.**
> **Do NOT report bugs or send crash logs from this port to the official Blitzkrieg Discord or developers.**
> See [`NOTICE.md`](NOTICE.md) for full attribution and non-affiliation details.

[![Build Geode Mod (GD 2.2091)](https://github.com/artemii14/Blitzkrieg-CE-Port/actions/workflows/multi-platform.yml/badge.svg)](https://github.com/artemii14/Blitzkrieg-CE-Port/actions/workflows/multi-platform.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE.txt)

Builds for **Windows, macOS, iOS, Android 32-bit and Android 64-bit** on GitHub Actions, packaged into a single multi-platform **`artemii14.blitzkrieg-unofficial.geode`**.

## What it does

Turns the **Blitzkrieg training method** (created by [Rudder](https://www.youtube.com/@TheRealRudder)) into an automatic practice tracker for Geometry Dash: create a profile for a startpos copy, play the level, and the mod tracks your **runs, stages, attempts, playtime, and progress** automatically — no spreadsheets.

### Features

- **Automatic run tracking** during gameplay
- **Attempts and playtime** tracked per range and stage
- **Best Run** and **First Clear** statistics
- **Repeated passes** and pass-rate tracking
- **Stage Browser** and **Stage Graph**
- **Multi-Level Profiles** (share progress between a startpos copy and the original level)
- **Noclip and speedhack detection** so invalid runs are ignored
- **Custom notifications and SFX**, **Streamer Mode**
- **Automatic local backups**
- **Automatic save import** from the official `zhulis.blitzkrieg` mod ID (see below)

### Differences from the official mod

- Rebranded as **`Blitzkrieg [UNOFFICIAL]`** with a separate mod ID **`artemii14.blitzkrieg-unofficial`** and badged `UNOFFICIAL / 2.2091` icons.
- **No official links or backend calls:** official homepage/Discord/tutorial links, official server news and the original author's online startpos-copy browser (`StartposLayer`) have been removed. The in-game **News** tab is now an offline **About** tab.
- Fixed a **pause-menu crash on GD 2.2091** (and hardened `EndLevelLayer` / `LevelInfoLayer` / startpos scanning against missing nodes), **Geode v6 list scroll offsets**, **short-window popup clipping**, **profile creation with fewer than 10 start positions**, and **editing profiles with empty stages or outside a level**.
- **Geode Index alignment:** `_spr`-prefixed node IDs, checked `Result`s / non-throwing legacy settings import, `typeinfo_cast`, declared `zhulis.blitzkrieg` conflict and `issues` metadata in `mod.json`, and validated opt-in Discord webhooks. See [`docs/GEODE_INDEX_COMPLIANCE.md`](docs/GEODE_INDEX_COMPLIANCE.md) and [`docs/UPSTREAM_PERMISSION.md`](docs/UPSTREAM_PERMISSION.md).

## Data & Privacy

- Profiles, backups, session logs and settings are stored locally in `geode/save/artemii14.blitzkrieg-unofficial`. There is **no telemetry** and **no mod-operated or official Blitzkrieg server traffic**.
- **Optional Discord run webhook (opt-in, disabled by default):** per profile in *Edit Profile*, you can paste your own official Discord webhook URL (`https://discord.com/api/webhooks/...`) and enable *Send run stats to Discord (opt-in)*. Closing a run then asynchronously sends only the profile name, run start/end %, completed stage X/Y (if any) and a short 7-character profile ID to that Discord webhook. Non-Discord or non-HTTPS URLs are rejected; turning the toggle off or clearing the URL stops all requests.
- Profile export excludes secret integration data (webhook credentials) by default and shows a warning if you choose to include it.

## Installation (GD 2.2091)

1. Install **Geode v6.1.0 or newer** on Geometry Dash **2.2091**.
2. Download **`artemii14.blitzkrieg-unofficial.geode`** from [**Releases**](https://github.com/artemii14/Blitzkrieg-CE-Port/releases) (`v2.4.2` or newer, or the rolling `ci-gd2.2091` prerelease).
3. Place it in your `geode/mods` folder (or drag it into the Geode mods menu in-game).
4. Geode automatically installs the required dependencies:
   - `cvolton.level-id-api` **>= v2.1.0**
   - `geode.node-ids` **>= v1.24.1**

### Keeping your existing profiles & saves

Because this port uses a new mod ID, on **first launch** it automatically copies (without deleting the originals and without overwriting any existing port saves) from `geode/save/zhulis.blitzkrieg/` into `geode/save/artemii14.blitzkrieg-unofficial/`:

- `profiles/` and `backups/`
- `session.json` and `session-logs/`
- `saved.json` (also merged into memory)
- `settings.json` (also applied immediately)

**Important:** if you previously had the official `zhulis.blitzkrieg` installed, **disable it** in Geode (choose *keep save data*) and restart the game so both mods don't hook gameplay at the same time. The port shows an in-game reminder if both are enabled.

## Quick Start

1. Create or find a level copy with **start positions** (around **12–18** recommended).
2. Open **Blitzkrieg [UNOFFICIAL]** from the pause menu, level page or end screen and create a profile.
3. Training stages are generated automatically.
4. Start playing.

For the most reliable tracking, using **2.1% percentages** (for example `zsa.percentage-toggle`) is recommended.

### How runs are assigned

Each gameplay attempt is assigned to exactly one range. Only that range receives `attempts`, `timePlayed`, `bestRun`, and a possible `PASS`.

The mod first collects all ranges touched by the run. If at least one touched range is unchecked, checked ranges are ignored for target selection. Among touched unchecked ranges, it prefers a range the run fully completes (smallest `from`, then smaller range); otherwise it picks the unchecked range with the largest proportional coverage. If all touched ranges are checked, the same rule is applied to checked ranges.

```text
Touched(range)   = min(runEnd, to) - max(runStart, from) > eps
Passable(range)  = runStart <= range.from + eps && runEnd + eps >= range.to
Coverage(range)  = overlap / (range.to - range.from)
1 attempt        -> 1 target range
```

## Building

### GitHub Actions

[`.github/workflows/multi-platform.yml`](.github/workflows/multi-platform.yml) compiles all five platforms against Geode SDK **v6.1.0** / GD **2.2091** bindings and merges them into `artemii14.blitzkrieg-unofficial.geode`:

- **Push / manual dispatch** updates the rolling prerelease **`ci-gd2.2091`**. Release assets are used for staging so publishing works even when the private repo's 500 MB Actions artifact quota is exhausted; an Actions artifact is also uploaded whenever quota is available.
- **Pushing a `v*` tag** (e.g. `git tag v2.4.0 && git push origin v2.4.0`) publishes the merged `.geode` to that tag's GitHub Release, using the matching `# vX.Y.Z` section of [`changelog.md`](changelog.md) as release notes.
- **Fork pull requests** build all five platforms without touching Releases. A lightweight `preflight` job skips same-repo `pull_request` runs (already covered by `push`) and skips a branch `push` whose commit is already tagged `v*` (covered by the tag run), so releases queue only two macOS arm64 jobs at a time; per-ref `concurrency` queues repeated pushes without cancelling in-flight builds.

### Locally

Requires CMake 3.29+, a C++23 compiler (Clang 19+ / Apple Clang in Xcode 16.3+) and Geode CLI v4+:

```sh
geode sdk install
geode sdk update v6.1.0
geode sdk install-binaries --platform win   # or mac / ios / android32 / android64
cmake -B build -DCMAKE_BUILD_TYPE=Release -G Ninja -DGEODE_TARGET_PLATFORM=Win64
cmake --build build --config Release
```

## Credits & License

- **Original Blitzkrieg mod:** [Zhulis (Zhulynskyi Danylo)](https://github.com/ZhulinskiiDanil/blitzkrieg) — Copyright (c) 2026 Zhulynskyi Danylo, [MIT License](LICENSE.txt). *Upstream credit only — Zhulis does not maintain, review, or endorse this port.*
- **Blitzkrieg training method:** [Rudder](https://www.youtube.com/@TheRealRudder).
- **Unofficial GD 2.2091 port & crash fixes:** [artemii14](https://github.com/artemii14) — Copyright (c) 2026 artemii14, [MIT License](LICENSE.txt).

## Support (this port only)

- **Issues / bug reports:** <https://github.com/artemii14/Blitzkrieg-CE-Port/issues>
- **Source:** <https://github.com/artemii14/Blitzkrieg-CE-Port>

Enable **Debug mode** in the mod settings and attach the newest `.log` file from `geode/logs` when reporting a crash.
