#include "BackupStore.hpp"

#include <algorithm>
#include <asp/fs/fs.hpp>
#include <fmt/chrono.h>

#include "../GlobalStore.hpp"
#include "../../events/ProfilesChangedEvent.hpp"
#include "../../utils/getOr.hpp"

using namespace geode::prelude;

namespace
{
  const char *META_FILE = "meta.json";
  const char *PROFILES_FOLDER = "profiles";

  asp::fs::Path getProfilesDir()
  {
    return Mod::get()->getSaveDir() / "profiles";
  }

  std::string toString(asp::fs::PathView path)
  {
    return path.string();
  }

  // Copies the files of a folder, not its subfolders
  geode::Result<> copyFiles(asp::fs::PathView from, asp::fs::PathView to)
  {
    if (auto res = asp::fs::createDirAll(to); res.isErr())
      return geode::Err(fmt::format("Failed to create {}: {}", to, res.unwrapErr()));

    auto iterResult = asp::fs::iterDir(from);
    if (iterResult.isErr())
      return geode::Err(fmt::format("Failed to read {}: {}", from, iterResult.unwrapErr()));

    for (auto item : iterResult.unwrap())
    {
      if (item.isErr())
        return geode::Err(fmt::format("Failed to read {}: {}", from, item.unwrapErr()));

      auto const &entry = item.unwrap();
      if (!entry.path.isFile())
        continue;

      const auto filename = entry.path.filename().value_or("");
      if (auto res = asp::fs::copy(entry.path, to / filename); res.isErr())
        return geode::Err(fmt::format("Failed to copy {}: {}", filename, res.unwrapErr()));
    }

    return geode::Ok();
  }

  std::uintmax_t getFolderSize(asp::fs::PathView path)
  {
    std::uintmax_t size = 0;

    if (auto iter = asp::fs::iterDirRecursive(path); iter.isOk())
    {
      for (auto item : iter.unwrap())
      {
        if (item.isErr())
          continue;

        auto const &entry = item.unwrap();
        if (entry.path.isFile())
          size += asp::fs::fileSize(entry.path).unwrapOr(0);
      }
    }

    return size;
  }

  // Backup ids are folder names made by create(), nothing else is touched
  bool isValidId(std::string const &id)
  {
    return !id.empty() &&
           id.find("..") == std::string::npos &&
           id.find('/') == std::string::npos &&
           id.find('\\') == std::string::npos;
  }
}

const char *getBackupReasonName(BackupReason reason)
{
  switch (reason)
  {
  case BackupReason::Manual:
    return "Manual";
  case BackupReason::BeforeDelete:
    return "Before delete";
  case BackupReason::BeforeImport:
    return "Before import";
  case BackupReason::BeforeStartposChange:
    return "Before start pos change";
  case BackupReason::BeforeRestore:
    return "Before restore";
  default:
    return "Automatic";
  }
}

BackupStore *BackupStore::get()
{
  static BackupStore instance;
  return &instance;
}

asp::fs::Path BackupStore::getDir() const
{
  return Mod::get()->getSaveDir() / "backups";
}

// ! --- Create --- !

geode::Result<BackupInfo> BackupStore::create(BackupReason reason, std::string const &note)
{
  const auto profilesDir = getProfilesDir();

  bool hasProfiles = false;
  if (profilesDir.isDir())
  {
    if (auto iter = asp::fs::iterDir(profilesDir); iter.isOk())
    {
      auto it = iter.unwrap();
      hasProfiles = it.next().has_value();
    }
  }

  if (!hasProfiles)
    return geode::Err("There are no profiles to back up");

  // ! --- A free folder name, two backups can land in one second --- !
  const auto now = std::time(nullptr);
  const auto baseId = fmt::format("{:%Y%m%d-%H%M%S}", geode::localtime(now));

  std::string id = baseId;

  for (int i = 2; (getDir() / id).exists(); ++i)
    id = fmt::format("{}-{}", baseId, i);

  const auto path = getDir() / id;

  if (auto result = copyFiles(profilesDir, path / PROFILES_FOLDER); result.isErr())
  {
    (void)asp::fs::removeDirAll(path, false);
    return geode::Err(result.unwrapErr());
  }

  // ! --- Meta --- !
  BackupInfo info;
  info.id = id;
  info.path = path;
  info.createdAt = now;
  info.reason = reason;
  info.note = note;

  for (auto const &profile : GlobalStore::get()->getProfiles())
    info.profileNames.push_back(profile.profileName);

  auto names = matjson::Value::array();

  for (auto const &name : info.profileNames)
    names.push(name);

  auto meta = matjson::Value::object();
  meta["createdAt"] = info.createdAt;
  meta["reason"] = static_cast<int>(reason);
  meta["reasonName"] = getBackupReasonName(reason);
  meta["note"] = note;
  meta["profileNames"] = names;

  if (auto result = file::writeStringSafe(path / META_FILE, meta.dump()); result.isErr())
    log::warn("Failed to write backup meta {}: {}", id, result.unwrapErr());

  info.size = getFolderSize(path);

  log::info("Profiles backed up to {} ({})", id, getBackupReasonName(reason));

  rotate();

  return geode::Ok(info);
}

void BackupStore::createAutomaticIfDue()
{
  if (!Mod::get()->getSettingValue<bool>("auto-backups"))
    return;

  const auto intervalHours = Mod::get()->getSettingValue<int64_t>("backups-interval");
  std::time_t lastAutomatic = 0;

  for (auto const &backup : list())
  {
    if (backup.reason == BackupReason::Automatic)
    {
      lastAutomatic = backup.createdAt;
      break;
    }
  }

  if (lastAutomatic > 0 && std::time(nullptr) - lastAutomatic < intervalHours * 60 * 60)
    return;

  if (auto result = create(BackupReason::Automatic); result.isErr())
    log::info("Automatic backup skipped: {}", result.unwrapErr());
}

// ! --- List --- !

std::vector<BackupInfo> BackupStore::list() const
{
  std::vector<BackupInfo> backups;

  auto iterResult = asp::fs::iterDir(getDir());
  if (iterResult.isErr())
    return backups;

  for (auto item : iterResult.unwrap())
  {
    if (item.isErr())
      continue;

    auto const &entry = item.unwrap();
    if (!entry.path.isDir())
      continue;

    BackupInfo info;
    info.path = entry.path;
    info.id = toString(entry.path.filename().value_or(""));

    if (auto meta = file::readJson(info.path / META_FILE); meta.isOk())
    {
      auto json = meta.unwrap();

      info.createdAt = getOr<std::time_t>(json, "createdAt", 0);
      info.reason = static_cast<BackupReason>(getOr<int>(json, "reason", 0));
      info.note = getOr<std::string>(json, "note", "");
      info.profileNames = getOr<std::vector<std::string>>(json, "profileNames", {});
    }

    // A folder without meta still shows up, dated by the folder itself
    if (info.createdAt <= 0)
    {
      if (auto meta = info.path.metadata(); meta.isOk())
      {
        if (auto modified = meta.unwrap().modifiedAt)
          info.createdAt = modified->to_time_t();
      }
    }

    info.size = getFolderSize(info.path);
    backups.push_back(std::move(info));
  }

  std::sort(backups.begin(), backups.end(), [](BackupInfo const &a, BackupInfo const &b)
            { return a.createdAt != b.createdAt ? a.createdAt > b.createdAt : a.id > b.id; });

  return backups;
}

// ! --- Restore and remove --- !

geode::Result<> BackupStore::restore(std::string const &id)
{
  if (!isValidId(id))
    return geode::Err("Invalid backup");

  const auto source = getDir() / id / PROFILES_FOLDER;

  if (!source.isDir())
    return geode::Err("The backup has no profiles folder");

  // ! The current state can be brought back too
  if (auto result = create(BackupReason::BeforeRestore, id); result.isErr())
    log::info("No backup before restore: {}", result.unwrapErr());

  // ! Replace the files, the folder itself stays
  const auto profilesDir = getProfilesDir();

  if (auto iter = asp::fs::iterDir(profilesDir); iter.isOk())
  {
    for (auto item : iter.unwrap())
    {
      if (item.isOk() && item.unwrap().path.isFile())
        (void)asp::fs::remove(item.unwrap().path);
    }
  }

  if (auto result = copyFiles(source, profilesDir); result.isErr())
    return result;

  GlobalStore::get()->reloadProfiles();
  ProfilesChangedEvent().send();

  return geode::Ok();
}

geode::Result<> BackupStore::remove(std::string const &id)
{
  if (!isValidId(id))
    return geode::Err("Invalid backup");

  const auto path = getDir() / id;
  if (path.exists())
  {
    if (auto res = asp::fs::removeDirAll(path); res.isErr())
      return geode::Err(fmt::format("Failed to delete the backup: {}", res.unwrapErr()));
  }

  return geode::Ok();
}

void BackupStore::rotate()
{
  const auto keep = std::max<int64_t>(1, Mod::get()->getSettingValue<int64_t>("backups-keep"));
  int64_t automatic = 0;

  for (auto const &backup : list())
  {
    if (backup.reason != BackupReason::Automatic)
      continue;

    if (++automatic > keep)
      (void)remove(backup.id);
  }
}
