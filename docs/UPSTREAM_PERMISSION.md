# Upstream Provenance, Permission & Port Changes

This document records the provenance and permission basis of **Blitzkrieg [UNOFFICIAL]**
(`artemii14.blitzkrieg-unofficial`) for users and Geode Index reviewers, per the Index guideline
["Mods based on other people's mods"](https://docs.geode-sdk.org/mods/guidelines/).

## 1. Upstream source

| Item | Value |
| --- | --- |
| Original mod | **Blitzkrieg** (`zhulis.blitzkrieg`), v**2.3.5** |
| Original developer | **Zhulynskyi Danylo ("Zhulis")** |
| Upstream repository | <https://github.com/ZhulinskiiDanil/blitzkrieg> |
| Upstream target at import | Geometry Dash **2.2081**, Geode **5.10.1** (`mod.json` in upstream `main`) |
| Import commit in this repo | `33fdcb6a548c1120b1e52098b0c1dee9967eb3a4` (*Import Blitzkrieg v2.3.5 source from ZhulinskiiDanil/blitzkrieg*) |
| Training method credit | **Rudder** (<https://www.youtube.com/@TheRealRudder>) |

## 2. Permission basis (MIT License)

Upstream distributes the code under the **MIT License** (`LICENSE.txt` in upstream, reported as
`MIT` by the GitHub repository license API). The upstream copyright and full MIT permission/warranty
text are preserved verbatim in [`LICENSE.txt`](../LICENSE.txt):

> Copyright (c) 2026 Zhulynskyi Danylo
>
> Permission is hereby granted, free of charge, to any person obtaining a copy
> of this software and associated documentation files (the "Software"), to deal
> in the Software without restriction, including without limitation the rights
> to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
> copies of the Software, and to permit persons to whom the Software is
> furnished to do so, subject to the following conditions:
>
> The above copyright notice and this permission notice shall be included in all
> copies or substantial portions of the Software.

This grant permits creating and distributing a modified port as long as the notice is retained. Credit
is **not** erased anywhere: upstream authorship is stated in `LICENSE.txt`, `about.md`, `mod.json`,
`README.md` and [`NOTICE.md`](../NOTICE.md).

### Personal sign-off status (no endorsement claimed)

- **No personal review, sponsorship or endorsement by Zhulis is claimed.** As of this writing,
  upstream issue [#28 "Port to 2.209"](https://github.com/ZhulinskiiDanil/blitzkrieg/issues/28) and PR
  [#27 "2.2091 support"](https://github.com/ZhulinskiiDanil/blitzkrieg/pull/27) contain community
  requests/comments but no statement from Zhulis about this repository.
- If Geode Index staff requires an **explicit statement from the original author** in addition to the
  MIT license grant, record it here **before** submitting/updating on the Index (never paraphrase an
  approval that does not exist):

| Evidence | Link / file | Date | Scope / notes |
| --- | --- | --- | --- |
| Upstream MIT License grant | [`LICENSE.txt`](../LICENSE.txt) (upstream `LICENSE.txt` at `33fdcb6`) | 2026 (upstream copyright) | Modification & redistribution with preserved notice |
| Explicit author sign-off for this port | *Not yet provided* | — | Attach issue/PR comment URL or screenshot under `docs/` if requested by Index staff |

Zhulis (or any rights holder) can comment or open an issue at
<https://github.com/artemii14/Blitzkrieg-CE-Port/issues> to approve, ask for attribution adjustments,
or request takedown.

## 3. Meaningful changes vs upstream v2.3.5

This is not a re-upload or trivial rebrand. Substantive engineering changes include:

1. **GD 2.2091 / Geode v6.1.0 port across 5 platforms** (Windows, macOS universal, iOS, Android32,
   Android64): migrated storage/backups/file pickers from `std::filesystem` to `asp::fs`, migrated to
   `cvolton.level-id-api >= v2.1.0` and `geode.node-ids >= v1.24.1`, Geode v6 `TextInput`, popup,
   `async`/`Task`, `utils::web` timeout, `Notification` and `matjson` v4 APIs, and updated the
   `PlayLayer::init` signature.
2. **GD 2.2091 crash fixes:** recursive, null-checked lookup of `left-button-menu` and progress nodes
   under `main-layer` in `PauseLayer`; support for 2.2091's unified `progress-bar` / `current-bar`;
   hardened `EndLevelLayer`, `LevelInfoLayer`, level search and startpos scanning when nodes or
   `PlayLayer` are absent.
3. **Geode v6 UI/layout fixes:** shared bottom-left `createListScrollLayer` viewport helper for all
   seven lists (Geode v6 `ScrollLayer` defaults to a `{0.5, 0.5}` anchor with
   `ignoreAnchorPointForPosition(false)`), exact content-layer viewport sizing, disabled horizontal
   auto-squeezing, and window-size-adaptive main popup + tab-row scaling for short windows / large UI
   scales.
4. **Additional stability & data-safety fixes:**
   - Fixed out-of-bounds slicing in `CreateProfilePopup` when a level has **1–9 start positions** and
     restored the missing background on the 5th non-compact cell.
   - Replaced JSON round-trip + unchecked `.unwrap()` profile generation with direct `makeProfile` /
     `buildStages` construction and `sanitizeStartposes` (finite values, clamped to `0..100`, sorted,
     deduplicated, guaranteed `0%` and `100%`).
   - Replaced unchecked `.unwrap()` in `Stage` / `ProfileData` / `Profile` / `getOr` deserialization
     with typed `matjson::Value::get<T>(...).unwrapOr(...)` and element checks.
   - Guarded `EditProfilePopup` against null profiles, empty `stages` and missing popup creation;
     allowed saving profile edits even when no `GJGameLevel` pointer is supplied.
   - Hardened `ToggablePercentagesList` with `typeinfo_cast`, null and tag-bounds checks, and duplicate
     prevention.
   - Replaced `try/catch` around `SettingV3::load` in legacy save import with its non-throwing `bool`
     return check.
5. **Mod compatibility & Index compliance:** all mod-created node IDs use `_spr`; declared
   non-breaking `incompatibilities` with `zhulis.blitzkrieg`; wired `issues` and `links`; trimmed tags
   to accurate Index tags; restricted optional Discord run webhooks to official Discord HTTPS webhook
   endpoints with explicit opt-in and full `about.md` disclosure.
6. **Unofficial separation & save preservation:** distinct mod ID, badged icons, offline About tab,
   removal of official links/news/online startpos-copy API, launch warning when both mods are enabled,
   and non-destructive first-launch copy of profiles/backups/sessions/settings from
   `geode/save/zhulis.blitzkrieg` (originals are never deleted; existing port saves are never
   overwritten).

Every release binary is built and merged by GitHub Actions (`build-geode-mod`) in
[`.github/workflows/multi-platform.yml`](../.github/workflows/multi-platform.yml), never uploaded from
a local developer build.
