#include "migrateLegacySaveData.hpp"

#include <Geode/Geode.hpp>
#include <Geode/loader/Dirs.hpp>
#include <Geode/utils/file.hpp>
#include <asp/fs/fs.hpp>

using namespace geode::prelude;

namespace
{
  geode::Result<> copyMissingRecursive(asp::fs::PathView from, asp::fs::PathView to)
  {
    if (auto res = asp::fs::createDirAll(to); res.isErr())
      return geode::Err(fmt::format("Failed to create {}: {}", to, res.unwrapErr()));

    auto iterResult = asp::fs::iterDir(from);
    if (iterResult.isErr())
      return geode::Err(fmt::format("Failed to read {}: {}", from, iterResult.unwrapErr()));

    for (auto item : iterResult.unwrap())
    {
      if (item.isErr())
        continue;

      auto const &entry = item.unwrap();
      const auto filename = entry.path.filename().value_or("");
      if (filename.empty())
        continue;

      const auto dest = to / filename;
      if (dest.exists())
        continue;

      if (entry.path.isDir())
      {
        if (auto res = copyMissingRecursive(entry.path, dest); res.isErr())
          return res;
      }
      else if (entry.path.isFile())
      {
        if (auto res = asp::fs::copy(entry.path, dest); res.isErr())
          return geode::Err(fmt::format("Failed to copy {}: {}", filename, res.unwrapErr()));
      }
    }

    return geode::Ok();
  }
}

bool migrateLegacySaveData()
{
  auto *mod = Mod::get();
  if (!mod || mod->getID() == "zhulis.blitzkrieg")
    return false;

  if (mod->getSavedValue<bool>("unofficial-save-import-completed"))
    return false;

  const auto oldDir = dirs::getModsSaveDir() / "zhulis.blitzkrieg";
  const auto newDir = mod->getSaveDir();

  if (!oldDir.exists() || oldDir == newDir)
  {
    mod->setSavedValue("unofficial-save-import-completed", true);
    return false;
  }

  const bool hadNewSaved = (newDir / "saved.json").exists();
  const bool hadNewSettings = (newDir / "settings.json").exists();
  const bool hadNewProfiles = (newDir / "profiles").exists();

  // Never overwrite saves if the user already uses the new mod ID
  if (hadNewSaved && hadNewProfiles)
  {
    mod->setSavedValue("unofficial-save-import-completed", true);
    return false;
  }

  if (auto res = copyMissingRecursive(oldDir, newDir); res.isErr())
  {
    log::error("Failed to import saves from zhulis.blitzkrieg: {}", res.unwrapErr());
    return false;
  }

  // Mod::Impl::loadData() already ran before $on_mod(Loaded), so also apply the
  // imported saved values & settings to the in-memory state of this session.
  if (!hadNewSaved)
  {
    if (auto jsonRes = file::readJson(oldDir / "saved.json"); jsonRes.isOk() && jsonRes.unwrap().isObject())
    {
      auto &saved = mod->getSaveContainer();
      for (auto const &[key, value] : jsonRes.unwrap())
      {
        if (!saved.contains(key))
          saved[key] = value;
      }
    }
  }

  if (!hadNewSettings)
  {
    if (auto jsonRes = file::readJson(oldDir / "settings.json"); jsonRes.isOk() && jsonRes.unwrap().isObject())
    {
      for (auto const &[key, value] : jsonRes.unwrap())
      {
        if (auto setting = mod->getSetting(key))
        {
          // SettingV3::load() validates the JSON type via json.as<T>() and
          // returns false on mismatch instead of throwing C++ exceptions.
          if (!setting->load(value))
            log::warn("Skipped incompatible imported setting '{}'", key);
        }
      }
    }
  }

  mod->setSavedValue("unofficial-save-import-completed", true);
  mod->setSavedValue("unofficial-save-imported-from-official-id", true);
  log::info("Imported profiles, backups and settings from zhulis.blitzkrieg into {}", mod->getID());
  return true;
}
