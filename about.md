# Blitzkrieg [UNOFFICIAL] — GD 2.2091 Port

<cr>**UNOFFICIAL COMMUNITY PORT — NOT THE OFFICIAL BLITZKRIEG MOD**</c>

This mod is an **<co>unofficial, fan-made port</co>** of the open-source Blitzkrieg practice tracker (originally by **Zhulis / Zhulynskyi Danylo**, MIT License) to **Geometry Dash 2.2091 / Geode v6.1.0+**, maintained by **artemii14**.

- **<cr>Not affiliated with, endorsed by, or supported by Zhulis or the official Blitzkrieg team.</c>**
- **<cr>Do NOT send bug reports, crash logs or support requests about this port to the official Blitzkrieg Discord, website or developers.</c>**
- Uses a separate mod ID (**<cy>artemii14.blitzkrieg-unofficial</c>**) so Geode never overwrites or confuses it with the official `zhulis.blitzkrieg` release.
- Official website/Discord/tutorial links, official server news and calls to the original author's online startpos-copy API have been **removed**.

# Quick Start

1. Create or find a level copy with **<cy>start positions</c>** *(around 12–18 is recommended)*.
2. Open **Blitzkrieg [UNOFFICIAL]** and **<cg>create a profile</c>**.
3. Training stages are generated automatically.
4. Start playing — your **<cg>runs, stages, attempts, playtime and progress</c>** are tracked automatically in the background.

You can connect the same profile to **multiple levels**, such as a startpos copy and the original level.

# What It Tracks

- **<cg>Runs</c>** — automatically detected during gameplay
- **<cg>Attempts</c>** — per run and per stage
- **<cg>Playtime</c>** — time spent practicing
- **<cg>Best Run</c>** — your best progress for each range
- **<cg>First Completion</c>** — attempts and progress from your first clear
- **<cg>Completions</c>** — repeated successful runs
- **<cg>Stage Progress</c>** — overall training progression

# Included Tools

- **<cg>Stage Browser</c>** — inspect completed and upcoming stages
- **<cg>Stage Graph</c>** — visualize attempts and playtime
- **<cg>Multi-Level Profiles</c>** — track several level copies together
- **<cg>Noclip & Speedhack Detection</c>** — automatically ignore invalid runs
- **<cg>Custom Notifications & SFX</c>** — feedback for completed runs and stages
- **<cg>Automatic Backups</c>** — local profile backups
- **<cg>Automatic Save Import</c>** — copies existing profiles, backups, session logs and settings from `zhulis.blitzkrieg` on first launch without deleting the originals

# Recommended Setup

For the most reliable tracking, use **2.1% percentages** while practicing with the Blitzkrieg method (for example with `zsa.percentage-toggle`).

# Data Storage & Network Access

- **<cg>Local-first:</c>** profiles, backups, session logs, goals and settings are stored only in this mod's save folder (`geode/save/artemii14.blitzkrieg-unofficial`). On first launch, missing files are **copied** from `geode/save/zhulis.blitzkrieg` without deleting or overwriting anything.
- **<cg>No telemetry or mod servers:</c>** this port collects no analytics, sends nothing to the original Blitzkrieg backend, and runs no mod-operated server.
- **<co>Optional Discord run webhook (opt-in, off by default):</c>** a profile sends a network request **only** if you paste your own Discord webhook URL into *Edit Profile* **and** enable *Send run stats to Discord (opt-in)*. When a run closes, only the **profile name, run start/end %, completed stage X/Y (if any) and a short 7-character profile ID** are sent asynchronously over HTTPS to official Discord webhook hosts (`discord.com` / `discordapp.com`, `/api/webhooks/...`). Turn the toggle off or clear the URL at any time to stop all requests.
- **<cy>Webhook secret:</c>** the webhook URL is stored in your local profile JSON. Profile export excludes secret integration data by default and warns before including it.

# What Changed Compared to Upstream v2.3.5

- Ported from GD 2.2081 / Geode v5 to **GD 2.2091 / Geode v6.1.0+** on Windows, macOS, iOS, Android32 and Android64 (`asp::fs`, `utils::web`, Geode v6 UI & input APIs).
- Fixed **GD 2.2091 pause-menu / end-level / level-info crashes**, the unified 2.2091 progress bar, **Geode v6 `ScrollLayer` list offsets**, short-window popup clipping, profile creation with **fewer than 10 start positions**, and editing profiles with empty stages or outside a level.
- Hardened JSON parsing, legacy save import and UI lookups against invalid data (checked `Result`s, no C++ exception dependence, `typeinfo_cast`, mod-prefixed `_spr` node IDs).
- Removed official services/links and separated saves, branding and support under `artemii14.blitzkrieg-unofficial` (declared conflict with `zhulis.blitzkrieg` in `mod.json`). See `docs/UPSTREAM_PERMISSION.md` and `NOTICE.md` in the source repository.

# Credits & License

- **Original Blitzkrieg mod (`zhulis.blitzkrieg`, v2.3.5):** **Zhulis (Zhulynskyi Danylo)** — [github.com/ZhulinskiiDanil/blitzkrieg](https://github.com/ZhulinskiiDanil/blitzkrieg), Copyright (c) 2026 Zhulynskyi Danylo, **MIT License** (modification and redistribution permitted with copyright notice preserved; upstream attribution only — Zhulis does not maintain, review or endorse this port).
- **Blitzkrieg training method:** **[Rudder](https://www.youtube.com/@TheRealRudder)**.
- **Unofficial GD 2.2091 port & crash fixes:** **artemii14** — [github.com/artemii14/Blitzkrieg-CE-Port](https://github.com/artemii14/Blitzkrieg-CE-Port), **MIT License**.

# Support (This Port Only)

Report bugs and crashes **only** on this port's GitHub Issues:
https://github.com/artemii14/Blitzkrieg-CE-Port/issues

Attach the latest `.log` file from `geode/logs` (enable **Debug mode** in mod settings first if asked).
