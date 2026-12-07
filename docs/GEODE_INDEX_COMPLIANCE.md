# Geode Index Guidelines Compliance Notes

Audited against:
- <https://docs.geode-sdk.org/mods/guidelines/>
- <https://docs.geode-sdk.org/mods/guidelines-tips/>

Situational note (`other-1984`): Index moderators and Geode lead developers always have the final say,
including retroactively. This file documents repository evidence; it is not a guarantee of acceptance.

## Repository-level compliance

| Rule | Status / repository evidence |
| --- | --- |
| `ban-malware`, `reject-ace`, `reject-runtime-code` | No dynamic code loading, no mod installer/downloader, no shell/command execution, no arbitrary non-Discord webhook targets. Only outbound code path is `src/main.cpp` (`utils::web::WebRequest` async POST) gated by per-profile opt-in and `isValidDiscordWebhookUrl` (`src/utils/discordWebhook.cpp`). The only browser link opened by the mod is this port's GitHub Issues page (`BlitzkriegPopup/index.cpp`). |
| `ban-spyware` | All saves stay in `Mod::getSaveDir()` (`geode/save/artemii14.blitzkrieg-unofficial`). No analytics/telemetry, no official Blitzkrieg backend calls. Optional per-profile Discord run webhook is **off by default**, explicitly labeled opt-in in `EditProfilePopup`, documented with exact payload in `about.md` → *Data Storage & Network Access*, and can be disabled per profile at any time. Export excludes secret integration data by default (`WhiteListExport`) and warns before including it. |
| `ban-stolen`, `reject-lies` | Original MIT copyright (`Copyright (c) 2026 Zhulynskyi Danylo`) preserved in `LICENSE.txt`; upstream Blitzkrieg + Zhulis and Rudder credited in `about.md`, `README.md`, `NOTICE.md` and `docs/UPSTREAM_PERMISSION.md`. No endorsement or personal sign-off is claimed where none exists. |
| Mods based on other people's mods | (1) Permission basis & provenance committed in `docs/UPSTREAM_PERMISSION.md` (upstream MIT grant + verbatim notice; explicit author sign-off table if Index staff requires more than MIT); (2) meaningful changes: full GD 2.2091 / Geode v6.1.0 five-platform port plus crash, layout, bounds and parser fixes (listed in `docs/UPSTREAM_PERMISSION.md` §3); (3) original mod & developer credited in `about.md`. |
| `reject-bad-metadata` | Unambiguous name `Blitzkrieg [UNOFFICIAL]`, accurate description, badged `logo.png`, valid Index tags only (`gameplay`, `utility`, `interface`, `customization`, `bugfix`, `offline` — verified against `geode-sdk/server` `mod_tags`), `links.homepage`/`links.source`, and Geode `issues` info + URL pointing solely to this port's tracker. |
| `ok-logically-incompatible`, `other-incompatible` | `zhulis.blitzkrieg` declared in `mod.json` `incompatibilities` with `"version": "*", "breaking": false` (avoids Geode v6's ambiguous breaking-direction TODO while surfacing the conflict); launch alert warns if both are enabled. All mod-created `setID` nodes use `"..."_spr` (pause button, end-level button, tab buttons, session empty-state labels, percentage list cell nodes). Pause/end-level buttons are added through existing menus + `updateLayout()` and tolerate menus rearranged by other mods (recursive lookup + null guards). |
| `reject-crash`, `other-buggy`, `guidelines-tips` | No `try`/`catch`, no throwing `std::stoi`/`stof` (uses `geode::utils::numFromString`), no `std::filesystem` in `src/` (uses `asp::fs`), no `dynamic_cast` (uses `typeinfo_cast`), no unchecked `Result::unwrap()` (every remaining `.unwrap()` follows `isErr()` early return, `isOk()` guard, or `if (auto res = ...)`), no blocking main-thread web requests, no `CCScheduler::update` per-frame hook. Fixed upstream out-of-bounds slicing for <10 startpos lists, empty `stages[0]` access in `EditProfilePopup`, unchecked popup `create()->show()`, and null node dereferences. |
| `reject-enshittification` | Vanilla features are not stripped globally. Progression bar replacement applies only to levels linked to a Blitzkrieg profile and is controlled by a clearly described setting (`replace-practice-bar-with-blitzkrieg`). |
| `reject-nsfw`, `reject-hateful`, `ok-language`, `Paid` / in-game GenAI tags | Not applicable: no NSFW/hateful content, English UI, free MIT mod, no in-game generative AI. |
| CI-built releases (`guidelines-tips`) | `.github/workflows/multi-platform.yml` uses `geode-sdk/build-geode-mod` (`combine: false`) and merges platform binaries into `artemii14.blitzkrieg-unofficial.geode` on GitHub Releases. Submit only that CI-built `.geode`, never a local build. |

## Maintainer responsibilities before an Index submission

These cannot be satisfied by code edits alone:

1. **Code understanding (`reject-vibecoded`):** AI assistance is allowed as a productivity aid, but the
   submitting maintainer (`artemii14`) must actually read, understand and be able to explain/maintain
   the changes — in particular `generateStages.cpp` / `generateProfile.cpp`,
   `serialization/profile/index.hpp`, `discordWebhook.cpp`, `migrateLegacySaveData.cpp`,
   `EditProfilePopup`, `CreateProfilePopup`, `ToggablePercentagesList` and `main.cpp`'s webhook guard.
2. **Reviewer access to this repo:** `links.source`, `issues.url`, `NOTICE.md` and
   `docs/UPSTREAM_PERMISSION.md` must be reachable by Index moderators (the repository was private
   during initial development; make it public or otherwise ensure moderators can inspect the source and
   permission evidence before submitting).
3. **Upstream approval if requested:** the MIT license grants modification/redistribution rights, and
   that evidence is committed in `docs/UPSTREAM_PERMISSION.md`. If an Index moderator asks for explicit
   personal sign-off from Zhulis for a fork/port, request it first (for example via upstream issue #28
   or an issue here) and commit the verbatim link/screenshot to `docs/UPSTREAM_PERMISSION.md`.
4. **Runtime smoke test on GD 2.2091 / Geode v6.1.0+:** verify pause menu, end screen, level info,
   creating a profile on a level with <10 start positions, editing a profile (with and without Discord
   webhook), import from `zhulis.blitzkrieg`, and all seven list tabs before submitting.
