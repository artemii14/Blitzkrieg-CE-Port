# Attribution & Non-Affiliation Notice

## What this repository is

`artemii14/Blitzkrieg-CE-Port` distributes **Blitzkrieg [UNOFFICIAL]** (`artemii14.blitzkrieg-unofficial`),
an **unofficial, fan-made source port** of the MIT-licensed Blitzkrieg Geometry Dash mod from
GD 2.2081 / Geode v5 to **GD 2.2091 / Geode v6.1.0+**, plus stability/crash fixes for GD 2.2091.

## Upstream attribution

- **Original mod:** Blitzkrieg (`zhulis.blitzkrieg`) by **Zhulynskyi Danylo ("Zhulis")** —
  <https://github.com/ZhulinskiiDanil/blitzkrieg>
- **Upstream license:** MIT License, `Copyright (c) 2026 Zhulynskyi Danylo` (preserved verbatim in
  [`LICENSE.txt`](LICENSE.txt) as required by the MIT License).
- **Training method:** the "Blitzkrieg" practice method was created by **Rudder**
  (<https://www.youtube.com/@TheRealRudder>). References to "Blitzkrieg" describe that training
  method and the upstream MIT-licensed codebase.

## Non-affiliation & changes made to avoid confusion

1. **Not official:** this project is **not** affiliated with, endorsed by, sponsored by, or supported
   by Zhulynskyi Danylo ("Zhulis"), the official Blitzkrieg team, or RobTop Games AB.
2. **Distinct mod ID & package:** the mod ID is `artemii14.blitzkrieg-unofficial` and the package is
   `artemii14.blitzkrieg-unofficial.geode` — it cannot overwrite or be confused by Geode with the
   official `zhulis.blitzkrieg` package.
3. **Distinct branding:** the in-game name (`Blitzkrieg [UNOFFICIAL]`), mod description, popup title,
   About tab and badged icons (`UNOFFICIAL / 2.2091`) explicitly mark it as unofficial.
4. **No official services or links:** official homepage/Discord links, official tutorial links,
   official news feed and all requests to the original author's backend API were removed.
5. **Separate support channel:** bug reports for this port are accepted only at
   <https://github.com/artemii14/Blitzkrieg-CE-Port/issues> (also wired to Geode's `issues` field in
   `mod.json`). Users are explicitly told in-game not to send logs from this port to the original author.
6. **Declared logical conflict:** `mod.json` lists `zhulis.blitzkrieg` under `incompatibilities`
   (`"version": "*"`, `"breaking": false`), and the mod warns on launch if both are enabled at once
   so runs are not tracked twice while keeping save import non-destructive.

## Permission & Geode Index provenance

Upstream v2.3.5 is published under the MIT License, which expressly grants the rights to **use, copy,
modify, merge, publish and distribute** the software provided its copyright and permission notice are
included; both are preserved in [`LICENSE.txt`](LICENSE.txt) and `about.md`. See
[`docs/UPSTREAM_PERMISSION.md`](docs/UPSTREAM_PERMISSION.md) for exact upstream provenance, the license
grant, the list of substantive port/bugfix changes, and how explicit upstream sign-off will be recorded
if Geode Index staff requests it beyond the MIT grant. **No personal endorsement by Zhulis is claimed.**

## Data storage & optional Discord webhooks

All mod data stays local in `geode/save/artemii14.blitzkrieg-unofficial` (`Mod::getSaveDir()`); save
import from `geode/save/zhulis.blitzkrieg` only copies missing files. There is no telemetry and no
mod-operated or official Blitzkrieg backend traffic. The only outbound requests are **opt-in,
per-profile Discord run webhooks** (disabled by default, restricted to official Discord HTTPS webhook
URLs, asynchronous via `utils::web`, sending only profile name, run percentages, stage X/Y and a short
profile ID). Full disclosure is in `about.md` under **Data Storage & Network Access**.

If you are a rights holder and have a concern about this attribution, please open an issue on this
repository so it can be addressed promptly.
