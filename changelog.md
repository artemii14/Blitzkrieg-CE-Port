# v2.4.2
**UNOFFICIAL community port for GD 2.2091 / Geode v6.1.0+ — not affiliated with, endorsed by, or supported by Zhulis or the official Blitzkrieg team.**

## Geode Index guidelines & crash-safety hardening
- **Node IDs & mod compatibility:** prefixed all remaining mod-created node IDs with `_spr` (pause/end-level buttons, session empty-state labels, percentage-list cells) and declared `zhulis.blitzkrieg` as a non-breaking conflict in `mod.json` `incompatibilities` alongside the existing in-game dual-mod warning
- **Metadata:** wired Geode's `issues` info/URL and `links.homepage` to this port's repository/issue tracker only, and trimmed `tags` to accurate Geode Index tags (`gameplay`, `utility`, `interface`, `customization`, `bugfix`, `offline`)
- **Preventible crashes fixed:**
  - Fixed out-of-bounds `std::vector` slicing in **Create Profile** when a level has **1–9 start positions**, plus the missing background on the 5th non-compact cell and unchecked cell indexing when toggling 2.1/2.2 percentages
  - Fixed **Edit Profile** and `getAllStartposesFromProfile` indexing `stages[0]` on profiles with no stages, Edit Profile silently refusing to save when no `GJGameLevel` was passed (e.g. opened from the menu), and unchecked `EditProfilePopup::create(...)->show()`
  - Replaced JSON round-trip + unchecked `.unwrap()` profile/stage generation with direct `makeProfile` / `buildStages` and `sanitizeStartposes` (finite, clamped `0..100`, sorted, deduplicated, always includes `0%` and `100%`)
  - Replaced unchecked `.unwrap()` calls in `Stage`, `ProfileData`, `Profile` and `getOr` JSON deserialization with typed `matjson::Value::get<T>(...).unwrapOr(...)` and per-element checks
  - Hardened `ToggablePercentagesList::onToggleStartpos` with `typeinfo_cast`, null checks, tag bounds checks and duplicate prevention; guarded `WhiteListExport::create` and alert creation
- **No C++ exception dependence:** removed `try/catch` from legacy `zhulis.blitzkrieg` settings import in favor of `SettingV3::load`'s non-throwing `bool` result
- **Discord webhook safety & disclosure:** per-profile run webhooks remain **off by default** and are now labeled opt-in in Edit Profile, validated against official Discord HTTPS `/api/webhooks/<id>/<token>` endpoints both on save and before async `utils::web` send, and documented (exact payload, local storage, opt-out, secret-free default export) in `about.md`
- **Attribution & Index docs:** added `docs/UPSTREAM_PERMISSION.md` (upstream v2.3.5 provenance, MIT modification/redistribution grant, substantive port/bugfix list, honest personal sign-off status) and `docs/GEODE_INDEX_COMPLIANCE.md`, and expanded `NOTICE.md` / `README.md`

# v2.4.1
**UNOFFICIAL community port for GD 2.2091 / Geode v6.1.0+ — not affiliated with, endorsed by, or supported by Zhulis or the official Blitzkrieg team.**

- Fixed list rows shifting left/down by half their size (e.g. profile cards sticking out past the left edge of the screen): Geode v6's `ScrollLayer` uses a centered `{0.5, 0.5}` anchor with `ignoreAnchorPointForPosition(false)`, unlike Geode v5's bottom-left origin. All lists (Profiles, Stage Browser, Session, Backups, Goals, Export and About) now use a shared bottom-left viewport helper
- Matched each `ScrollLayer`'s `m_contentLayer` width to its actual viewport and disabled horizontal auto-squeezing in `ColumnLayout` (including the nested content layer in `StagePage`)
- Made the main `Blitzkrieg [UNOFFICIAL]` popup adapt its size and vertical position to the available window size (accounting for the tab row above the frame) so the frame, tabs and close button stay on screen with large UI scale or short windows; default `420x250` centered layout is unchanged on standard windows
- Scale down the tab row if it would overflow a narrow popup, and added null guards for list creation

# v2.4.0
**UNOFFICIAL community port for GD 2.2091 / Geode v6.1.0+ — not affiliated with, endorsed by, or supported by Zhulis or the official Blitzkrieg team. Original mod by Zhulynskyi Danylo (MIT License).**

## Unofficial rebranding & separation from the official mod
- Renamed to **Blitzkrieg [UNOFFICIAL]** and changed mod ID to **`artemii14.blitzkrieg-unofficial`** (`artemii14.blitzkrieg-unofficial.geode`) so Geode never confuses it with or overwrites the official `zhulis.blitzkrieg` mod
- Added explicit non-affiliation disclaimers in the mod description, About page, popup title, progression bar label, first-launch notice, README and `NOTICE.md`; badged both mod icons with **UNOFFICIAL / 2.2091**
- Preserved original MIT copyright attribution (`Copyright (c) 2026 Zhulynskyi Danylo`) and credited Rudder for the Blitzkrieg training method
- Removed official website/Discord/tutorial links, first-person official copy and `<mod:zsa.percentage-toggle>` embed
- Removed all calls to the original author's backend API: the online startpos-copy browser (`StartposLayer`) and the official news feed (`NewsLayer`) are gone; the News tab was replaced with an offline **About** tab explaining the port's unofficial status
- **Preserves your saves:** on first launch, existing profiles, backups, session logs, saved values and settings are automatically copied from `zhulis.blitzkrieg` (originals are left untouched and existing port saves are never overwritten)
- Warns in-game if the official `zhulis.blitzkrieg` mod is still enabled alongside the port (disable the old one so attempts are not tracked twice)
- Report bugs **only** at https://github.com/artemii14/Blitzkrieg-CE-Port/issues — do not send logs from this port to the official Blitzkrieg developers

## GD 2.2091 crash fixes (previously staged as unreleased v2.3.7)
- Fixed a crash when opening the pause menu: `left-button-menu` and progress nodes live inside `main-layer`, so lookups are now recursive and null-checked (also safe alongside Eclipse Menu's pause hooks)
- Added support for GD 2.2091's unified pause progress bar (`progress-bar` / `current-bar`) alongside the legacy practice bar
- Hardened `EndLevelLayer`, `LevelInfoLayer`, `LevelSearchLayer` and startpos scanning against missing nodes or a missing `PlayLayer`

# v2.3.6 (Unofficial GD 2.2091 port)
- Ported to Geometry Dash 2.2091 on Geode v6.1.0 (Windows, macOS, iOS, Android32 and Android64)
- Updated to `cvolton.level-id-api` v2.1.0+ and `geode.node-ids` v1.24.1+
- Migrated file storage, backups, file settings and file dialogs from `std::filesystem` to `asp::fs`
- Migrated text inputs, popup titles and web request timeouts to the Geode v6 APIs
- Adapted `PlayLayer::init` hook to GD 2.2091 and resolved `NewsItem` / `StartPosLayer` name collisions with GD classes
- Fixed a crash when saving an empty or invalid startpos percentage and when the level search filter menu is unavailable

# v2.3.5
- Added a popup to choose which profiles and data fields to include when exporting profile backups, instead of always exporting everything raw
- Improved News card layout to support dynamic height and multi-line descriptions
- Fixed stage progression counter showing one stage behind

# v2.3.4
- Fixed incorrect run assignment when multiple ranges overlap.
- Runs now always assign stats and PASS to the same target range.
- Improved fallback selection when no unchecked range can be completed.
- Fixed repeated PASS counting for already completed ranges.

# 2.3.3
- Fixed a memory lifetime issue in StageRangeCell that could cause crashes when toggling ranges
- Improved cleanup and recreation of Stage Browser UI elements

# 2.3.2
- Fixed an edge case where valid runs could be assigned to an earlier overlapping range that the run could not complete
- Run assignment now prioritizes an unchecked overlapping range that the current attempt can actually pass

# 2.3.1
- Replaced platform-specific time formatting with Geode time utilities and `fmt::format`
- Cleaned up backup filename time formatting

# 2.3.0
- Reworked run assignment so each attempt is tracked by exactly one target range
- Improved run completion checks and floating-point comparison handling
- Improved attempts, playtime, best run, and completion tracking
- Reworked range statistics and status display in the Stage Browser
- Added movement-aware speedhack detection to prevent manipulated runs from being counted
- Added an option to disable speedhack detection
- Reduced News refresh cache from 5 minutes to 1 minute
- Updated Geode compatibility to 5.10.1

# 2.2.5
- Added a News tab for StartPos publications, mod updates, announcements, and warnings
- Added news action buttons for opening levels, opening links, and copying text
- Added news caching for offline use and temporary API failures
- Improved run statistics layout, labels, and pluralization
- Improved profile loading stability

# 2.2.4
- Fixed invisible StartPos page buttons remaining active after leaving the page
- Fixed a crash when exiting the game after visiting the High-Quality Start Positions page
- Fixed potential crashes when search results contain fewer than two levels
- Fixed a memory leak when reloading the StartPos levels list

# 2.2.3
- Reduced lag spikes after deaths by saving profiles separately
- Added automatic migration from the legacy profile storage format
- Improved profile loading and data validation
- Improved profile import and persistence logic
- Updated Geode to 5.8.2

# 2.2.2
- Updated StartPos recommendation value to 8
- Added best run line visualization in StageRangeCell
- Fixed input focus issue when exiting layers by defocusing the search bar
- Improved About section and refined various UI elements
- Updated about.md content
- Removed leftover debug logging from StartPosLayer
- Minor internal refactors and cleanup
- Update geode to 5.7.1

# 2.2.1
- Fixed Stage Browser issues for fully completed profiles
- Fixed incorrect initial stats (Attempts / Time Played)
- Fixed stage selection fallback (now opens on final stage)
- Fixed missing navigation arrows
- Improved logic for profiles without unchecked stages
- Minor improvements and fixes
- Thanks to [**jordiedh**](https://github.com/jordiedh) for the contribution

# 2.2.0
- Added the ability to sort and filter runs in the stage browser
- Added the ability to switch to the startpos version from the original level layer
- Added a visual progress line under each run for better visual perception
- Added the Stage Graph showing playtime and number of attempts per stage
- Added keybinds for stage switching (A <-, D ->, Q <-, E ->)
- Added a list of starting positions for Nayloren's team copies (High-Quality Start Positions)
- Added a streamer mode that hides profile names, leaving only one letter
- General code improvements and cleanup
- General stability improvements
- Added GitHub source metadata
- Removed the ability to save removed startposes in profiles

# 2.1.0
- Replaced the practice bar with the Blitzkrieg progression system
- If a profile is attached to a level, the stage browser now opens by default
- Added the ability to adjust the SFX volume ratio

# 2.0.1
- Fixed a bug where the player had already completed a level, but on the way to the portal there was a hitbox that he was clinging to, and safe mode identified this as a no-clip and did not count runs to 100%. Example levels: "Poocubed, Cat Planet"

# 2.0.0
- Ability to change every percentage in the Create/Edit Profile popups
- Fixed a bug with 0 as the start position
- Small UI improvements for `CreateProfilePopup`
- Added border animation when switching between percentages
- 2.1 percentages are now selected by default in `CreateProfilePopup`

# 2.0.0-beta.2
- Added Discord webhook notifications when closing runs in a profile
- Ability to enable or disable Discord notifications
- Ability to configure a Discord webhook per profile

# 2.0.0-beta.1
- Ability to change profile name
- Ability to create profiles with specific percentages
- Ability to edit profiles with specific percentages
- Warning when creating a profile with fewer than 6 start positions
- Blitzkrieg button at the end of a level
- Added error popups for profile import errors
- Additional utilities, including `getMetaInfoFromStages`
- Added a Settings button to the Create Profile popup
- Updated the mod logo
- Updated Geode to version 5.0.3
- Renamed "Profiles List" tab to "Profiles"
- Renamed "Current Stage" tab to "Stage Browser"
- Updated unchecked stage handling in `StagesList` to prevent incorrect stage displaying
- Refactored utils and removed `getProfileStats`
- Fixed stage displaying issues
- Fixed a bug where the next stage would not unlock even when all progresses were completed
- Fixed crashes when switching between the Profiles tab and the Stage Browser
- Fixed a bug where custom SFX sounds were cut off due to their length
- Various crashes

# 1.6.5
- Added node-ids dependency
- Autofill profile name with level name

# 1.6.4
- Fixed a crash caused by an event listener not being properly cleaned up
- Fixed a bug with the calculation of the scroll height for the progress list in the "Current Stage" section
- Update geode v5.0.1

# 1.6.3
- Update to stable geode v5

# 1.6.2
- Fixed negative number of attempts
- Increase the hook priority for destroyPlayer to fix the issue in safe mode

# 1.6.1
- Fixed crashes caused by level IDs.

# 1.6.0
- Migrate to geode v5 beta

# 1.5.9
- Mark the stage as completed when all progresses are checked

# 1.5.8
- Added total stage playtime & attempts

# v1.5.7
- Added playtime tracking for each individual progress
- Added safeguard: automatic early data save to prevent total progress loss in case of a crash

# v1.5.6
- Fixed switching between stages
- Fixed switching progress of previous stages

# v1.5.5
Features:
- Added ability to pin and bind profile in "Create Profile" popup
- Shows the number of attempts for the first completion

Improvements/Fixes:
- Now the new profile will be created on top of the list
- When progress is marked as not closed, 1 completion is removed, 1 attempt is decremented and the first run is reset
- Fixed bug when deleted profiles visible again after restarting the game

# v1.5.4
- Fixed issues with auto-switching stages

# v1.5.3
- Fixed an issue where the profile was not saved correctly after an attempt in the game

# v1.5.2
- Fixed incorrect progress checking

# v1.5.1
- Fixed incorrect completions counting

# v1.5.0
- Improved dispaly of percentages in the "Create Profile" popup
- Improved display of decimals in the stage progresses
- Every stage progress now shows run statistics (first run, best run, completions, attempts)

# v1.4.2
- Ability to load custom SFX sounds
- Option to disable tracking in practice mode
- Four visual states for **RangeCell**: *default*, *completed*, *current*, *disabled*

# v1.4.1
- Fixed incorrect display of the profile connection button

# v1.4.0
- Added the ability to add profiles to favorites (pinned profiles)
- Implemented manual reordering of profiles
- Added a confirmation modal when deleting a profile

# v1.3.4
- Optimization
- The game no longer crashes when the user opens the "Current Stage" tab at a level without an attached profile.

# v1.3.3
- Added the ability to switch between stages as in pages

# v1.3.2
- Fixed incorrect marking of runs

# v1.3.1
- Added website link
- Added Discord community link

# v1.3.0
- Profile creation using the automatic start position finder
- Profile deletion support
- Redesigned interface

# v1.2.0
- Added notes to stage ranges
- Updated the font for ranges
- Increased cell sizes
- Display current stage ranges in 2 columns
- Display current stage number and total number of stages

# v1.1.6
- Fixed import error

# v1.1.5
- Refactor

# v1.1.4
- Fixed an issue where stage progress checkmarks were not being saved
- Improved profiles list interface for a smoother experience

# v1.1.3
- Added the ability to mark progress in the stage tab

# v1.1.2
- Added background to tab buttons

# v1.1.1
- Added `about.md` (mod description for Geode Manager)
- Added `changelog.md` (contains a tutorial)
- Added `support.md`

# v1.1.0
- Added a list of progresses in the pause menu to see which progresses are already closed and which are in progress