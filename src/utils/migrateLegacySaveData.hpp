#pragma once

/// One-time, non-destructive import of profiles, backups, session logs,
/// saved values and settings from the original mod ID ("zhulis.blitzkrieg")
/// into this unofficial port's save directory.
/// Existing files in the port's save directory are never overwritten and
/// the original save directory is left untouched.
/// Returns true if legacy data was imported on this launch.
bool migrateLegacySaveData();
