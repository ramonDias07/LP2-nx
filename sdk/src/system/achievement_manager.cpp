/**
 * @file        system/achievement_manager.cpp
 * @brief       AchievementManager implementation.
 *
 * @copyright   Copyright (c) 2026 Rien Gupta <rgupta9@scu.edu>
 *              All rights reserved.
 *
 * @license     BSD 3-Clause License
 *              See LICENSE file in the project root for full license text.
 */

#include <rex/system/achievement_manager.h>

#include <algorithm>
#include <chrono>
#include <cstdio>    // lp2-nx t101
#include <fstream>
#include <iterator>  // lp2-nx t101
#include <string>
#include <system_error>  // lp2-nx t101
#include <utility>
#include <vector>  // lp2-nx t101

#if defined(__SWITCH__)
#include <unistd.h>  // lp2-nx t101: fsync
#endif

#include <fmt/format.h>
#include <rex/filesystem.h>  // lp2-nx t101: OpenFile
#include <rex/logging.h>
#include <toml++/toml.hpp>

namespace rex::system {

/*
 * lp2-nx t101 (2026-12-30, review kernel-io #6): the unlock file is written as <file>.tmp, checked, and only then takes the
 * place of the good one, which waits as <file>.bak while the names change (the card's file system renames onto no
 * existing file). The load looks at all three, so a cut anywhere, or a full card, loses no unlock.
 */
namespace {

using UnlockMap = std::unordered_map<uint32_t, uint64_t>;

std::filesystem::path WithSuffix(std::filesystem::path path, const char* suffix) {
  path += suffix;
  return path;
}

bool PathExists(const std::filesystem::path& path) {
  std::error_code ec;
  return std::filesystem::exists(path, ec) && !ec;
}

// Adds a file's unlocks to `unlocks` (one already there keeps its time). false: it does not parse, or it is empty; what
// was read before the fault stays out. `legacy`: the old list of numbers with no times.
bool ReadUnlockFile(const std::filesystem::path& path, uint64_t now, UnlockMap& unlocks, bool& legacy) {
  UnlockMap found;
  bool old_form = false;
  try {
    std::error_code ec;
    if (std::filesystem::file_size(path, ec) == 0 && !ec) {
      REXSYS_WARN("Achievement save: {} is empty", path.string());
      return false;
    }
    auto table = toml::parse_file(path.string());
    if (const auto* unlocked = table["unlocked"].as_table()) {
      for (const auto& [key, value] : *unlocked) {
        uint32_t id = 0;
        try {
          id = static_cast<uint32_t>(std::stoul(std::string(key.str())));
        } catch (const std::exception&) {
          continue;  // not a number: one odd line does not lose the others
        }
        uint64_t filetime = 0;
        if (const auto* entry = value.as_table()) {
          filetime = static_cast<uint64_t>((*entry)["filetime"].value_or<int64_t>(0));
        }
        found.emplace(id, filetime != 0 ? filetime : now);
      }
    } else if (const auto* unlocked = table["unlocked"].as_array()) {
      old_form = true;
      for (const auto& node : *unlocked) {
        if (auto value = node.value<int64_t>()) {
          uint32_t id = static_cast<uint32_t>(*value);
          if (id != 0) {
            found.emplace(id, now);
          }
        }
      }
    }
  } catch (const std::exception& error) {
    REXSYS_WARN("Failed to parse unlock save {}: {}", path.string(), error.what());
    return false;
  }
  legacy = legacy || old_form;
  unlocks.insert(found.begin(), found.end());
  return true;
}

// Whether a .tmp was written to its end: the file always ends with a blank line, and a cut number does not.
bool WrittenToTheEnd(const std::filesystem::path& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    return false;
  }
  const std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  return text.ends_with("\n\n");
}

// Writes a whole file and asks it down to the card; every result is checked.
bool WriteWholeFile(const std::filesystem::path& path, const std::string& content) {
  FILE* file = rex::filesystem::OpenFile(path, "wb");
  if (!file) {
    return false;
  }
  bool ok = fwrite(content.data(), 1, content.size(), file) == content.size();
  ok = fflush(file) == 0 && ok;
#if defined(__SWITCH__)
  fsync(fileno(file));  // its answer alone does not condemn a file whose size is right (below)
#endif
  ok = fclose(file) == 0 && ok;
  std::error_code ec;
  return ok && std::filesystem::file_size(path, ec) == content.size() && !ec;
}

}  // namespace

uint64_t AchievementManager::CurrentFileTime() {
  using namespace std::chrono;
  auto now = system_clock::now().time_since_epoch();
  auto intervals = duration_cast<duration<int64_t, std::ratio<1, 10'000'000>>>(now);
  constexpr uint64_t kEpochDelta = 116'444'736'000'000'000ULL;
  return static_cast<uint64_t>(intervals.count()) + kEpochDelta;
}

bool AchievementManager::RegisterAchievement(AchievementInfo info) {
  if (info.id == 0) {
    REXSYS_WARN("Achievement store: refusing achievement with ID 0");
    return false;
  }

  std::lock_guard lock(mutex_);
  auto existing =
      std::find_if(achievements_.begin(), achievements_.end(),
                   [&](const AchievementInfo& current) { return current.id == info.id; });
  if (existing != achievements_.end()) {
    *existing = std::move(info);
  } else {
    achievements_.push_back(std::move(info));
  }
  return true;
}

void AchievementManager::RegisterAchievements(std::span<const AchievementInfo> achievements) {
  for (const auto& achievement : achievements) {
    RegisterAchievement(achievement);
  }
}

void AchievementManager::ReplaceAchievements(std::vector<AchievementInfo> achievements) {
  std::lock_guard lock(mutex_);
  achievements_.clear();
  for (auto& achievement : achievements) {
    if (achievement.id == 0) {
      REXSYS_WARN("Achievement store: refusing achievement with ID 0");
      continue;
    }
    auto existing =
        std::find_if(achievements_.begin(), achievements_.end(),
                     [&](const AchievementInfo& current) { return current.id == achievement.id; });
    if (existing != achievements_.end()) {
      *existing = std::move(achievement);
    } else {
      achievements_.push_back(std::move(achievement));
    }
  }
  REXSYS_DEBUG("Achievement store: loaded {} entries", achievements_.size());
}

bool AchievementManager::LoadMetadataFile(const std::filesystem::path& path) {
  try {
    auto table = toml::parse_file(path.string());
    const auto* entries = table["achievements"].as_array();
    if (!entries) {
      REXSYS_WARN("Achievement metadata has no [[achievements]] entries: {}", path.string());
      return false;
    }

    size_t loaded = 0;
    for (const auto& node : *entries) {
      const auto* entry = node.as_table();
      if (!entry) {
        continue;
      }

      AchievementInfo info;
      info.id = static_cast<uint32_t>((*entry)["id"].value_or<int64_t>(0));
      info.label = (*entry)["label"].value_or<std::string>("");
      info.description = (*entry)["description"].value_or<std::string>("");
      info.unachieved_description = (*entry)["unachieved_description"].value_or<std::string>("");
      info.icon_path = (*entry)["icon_path"].value_or<std::string>("");
      info.image_id = static_cast<uint32_t>((*entry)["image_id"].value_or<int64_t>(0));
      info.gamerscore = static_cast<uint32_t>((*entry)["gamerscore"].value_or<int64_t>(0));
      info.flags = static_cast<uint32_t>((*entry)["flags"].value_or<int64_t>(0));
      if (RegisterAchievement(std::move(info))) {
        ++loaded;
      }
    }
    REXSYS_DEBUG("Loaded achievements.toml: {} entries from {}", loaded, path.string());
    return true;
  } catch (const toml::parse_error& error) {
    REXSYS_WARN("Failed to parse {}: {}", path.string(), error.what());
    return false;
  }
}

std::vector<AchievementInfo> AchievementManager::ListAchievements() const {
  std::lock_guard lock(mutex_);
  return achievements_;
}

std::optional<AchievementInfo> AchievementManager::FindAchievement(uint32_t id) const {
  std::lock_guard lock(mutex_);
  auto it = std::find_if(achievements_.begin(), achievements_.end(),
                         [&](const AchievementInfo& info) { return info.id == id; });
  if (it == achievements_.end()) {
    return std::nullopt;
  }
  return *it;
}

AchievementUnlockResult AchievementManager::UnlockAchievement(
    uint32_t id, AchievementNotification notification) {
  AchievementEvent event;
  {
    std::lock_guard lock(mutex_);
    auto info = std::find_if(achievements_.begin(), achievements_.end(),
                             [&](const AchievementInfo& current) { return current.id == id; });
    if (info == achievements_.end()) {
      REXSYS_WARN("Achievement store: ignoring unknown achievement {:08X}", id);
      return AchievementUnlockResult::kUnknownAchievement;
    }

    uint64_t filetime = CurrentFileTime();
    auto [it, inserted] = unlocked_achievements_.emplace(id, filetime);
    if (!inserted) {
      return AchievementUnlockResult::kAlreadyUnlocked;
    }
    event = {*info, it->second};
  }

  REXSYS_INFO("Achievement unlocked: {:08X}", id);
  SaveUnlockState();
  DispatchCallbacks(unlock_callbacks_, event);
  if (notification == AchievementNotification::kShow) {
    DispatchCallbacks(notification_callbacks_, event);
  }
  return AchievementUnlockResult::kUnlocked;
}

bool AchievementManager::ShowAchievementNotification(uint32_t id) {
  AchievementEvent event;
  {
    std::lock_guard lock(mutex_);
    auto info = std::find_if(achievements_.begin(), achievements_.end(),
                             [&](const AchievementInfo& current) { return current.id == id; });
    if (info == achievements_.end()) {
      return false;
    }
    auto unlock = unlocked_achievements_.find(id);
    event = {*info, unlock != unlocked_achievements_.end() ? unlock->second : 0};
  }
  DispatchCallbacks(notification_callbacks_, event);
  return true;
}

bool AchievementManager::IsUnlocked(uint32_t id) const {
  std::lock_guard lock(mutex_);
  return unlocked_achievements_.contains(id);
}

uint64_t AchievementManager::GetUnlockTime(uint32_t id) const {
  std::lock_guard lock(mutex_);
  auto it = unlocked_achievements_.find(id);
  return it != unlocked_achievements_.end() ? it->second : 0;
}

AchievementListenerHandle AchievementManager::RegisterUnlockCallback(AchievementCallback callback) {
  if (!callback) {
    return 0;
  }
  std::lock_guard lock(mutex_);
  AchievementListenerHandle handle = next_listener_handle_++;
  unlock_callbacks_.emplace(handle, std::move(callback));
  return handle;
}

AchievementListenerHandle AchievementManager::RegisterNotificationCallback(
    AchievementCallback callback) {
  if (!callback) {
    return 0;
  }
  std::lock_guard lock(mutex_);
  AchievementListenerHandle handle = next_listener_handle_++;
  notification_callbacks_.emplace(handle, std::move(callback));
  return handle;
}

void AchievementManager::UnregisterCallback(AchievementListenerHandle handle) {
  std::lock_guard lock(mutex_);
  unlock_callbacks_.erase(handle);
  notification_callbacks_.erase(handle);
}

void AchievementManager::SetUnlockSavePath(std::filesystem::path path) {
  std::lock_guard lock(mutex_);
  unlock_save_path_ = std::move(path);
  unlocked_achievements_.clear();
}

void AchievementManager::LoadUnlockState() {
  std::filesystem::path save_path;
  {
    std::lock_guard lock(mutex_);
    save_path = unlock_save_path_;
  }
  if (save_path.empty()) {
    return;
  }
  // lp2-nx t101 (review kernel-io #6): the file, and what a cut or a failed write left beside it.
  const std::filesystem::path temporary_path = WithSuffix(save_path, ".tmp");
  const std::filesystem::path backup_path = WithSuffix(save_path, ".bak");
  std::error_code ec;
  const uint64_t now = CurrentFileTime();
  UnlockMap unlocks;
  bool migrated = false;
  bool good = false;
  // lp2-nx t101 (2026-12-30, diff review a B5): .bad, .bad2 ... .bad9. None is ever deleted, and what can be read in them
  // joins the list below: a file set aside for a read that failed is not lost.
  constexpr int kBadFiles = 9;
  const auto bad_file = [&save_path](int n) {
    const std::string suffix = n == 1 ? std::string(".bad") : ".bad" + std::to_string(n);
    return WithSuffix(save_path, suffix.c_str());
  };
  if (PathExists(save_path)) {
    good = ReadUnlockFile(save_path, now, unlocks, migrated);
    if (!good) {  // t101, B5: a card that did not answer once looks the same as a damaged file
      good = ReadUnlockFile(save_path, now, unlocks, migrated);
    }
    if (!good) {
      // Not written over by the next unlock: whatever can still be read in it stays.
      int n = 1;
      while (n < kBadFiles && PathExists(bad_file(n))) {
        ++n;
      }
      const std::filesystem::path bad_path = bad_file(n);
      ec.clear();
      if (PathExists(bad_path)) {
        ec = std::make_error_code(std::errc::file_exists);
      } else {
        std::filesystem::rename(save_path, bad_path, ec);
      }
      REXSYS_WARN("Achievement save: {} is damaged: {}", save_path.string(),
                  ec ? "it could not be renamed (" + ec.message() + ")" : "kept as " + bad_path.string());
    }
  }
  const size_t from_file = unlocks.size();
  std::vector<std::filesystem::path> extras{temporary_path, backup_path};
  for (int n = 1; n <= kBadFiles; ++n) {  // t101, B5
    extras.push_back(bad_file(n));
  }
  for (const auto& extra : extras) {
    if (!PathExists(extra)) {
      continue;
    }
    if (extra == temporary_path && !WrittenToTheEnd(extra)) {
      REXSYS_WARN("Achievement save: {} was cut while it was written: not used", extra.string());
      continue;
    }
    bool stays = false;  // t101, B5: a .bad in the old form stays: it must not ask for a save at every start
    bool& form = extra == temporary_path || extra == backup_path ? migrated : stays;
    if (ReadUnlockFile(extra, now, unlocks, form) && !good && !PathExists(save_path)) {
      // One rename and the file is back, with nothing written: the only copy is never the one written over.
      ec.clear();
      std::filesystem::rename(extra, save_path, ec);
      good = !ec;
      REXSYS_WARN("Achievement save: {} {} from {}", save_path.string(), good ? "recovered" : "could NOT be recovered",
                  extra.string());
    }
  }
  const bool more = unlocks.size() > from_file;
  if (more) {
    REXSYS_WARN("Achievement save: {} unlock(s) read from the copies beside {}", unlocks.size() - from_file,
                save_path.string());
  }
  {
    std::lock_guard lock(mutex_);
    for (const auto& [id, filetime] : unlocks) {
      unlocked_achievements_.emplace(id, filetime);
    }
    if (!unlocked_achievements_.empty()) {
      REXSYS_DEBUG("Loaded {} persisted unlocks from {}", unlocked_achievements_.size(),
                   save_path.string());
    }
  }

  if (migrated) {
    REXSYS_DEBUG("Migrating legacy achievement save format: {}", save_path.string());
  }
  if (good && (migrated || more)) {
    SaveUnlockState();
  } else if (good) {
    // Nothing in them that the file does not have.
    std::filesystem::remove(temporary_path, ec);
    std::filesystem::remove(backup_path, ec);
  }
}

void AchievementManager::SaveUnlockState() const {
  std::lock_guard save_lock(save_mutex_);

  std::filesystem::path save_path;
  std::unordered_map<uint32_t, uint64_t> unlocked;
  {
    std::lock_guard lock(mutex_);
    save_path = unlock_save_path_;
    unlocked = unlocked_achievements_;
  }
  if (save_path.empty()) {
    return;
  }

  std::error_code ec;
  if (!save_path.parent_path().empty()) {
    std::filesystem::create_directories(save_path.parent_path(), ec);
  }
  if (ec) {
    REXSYS_WARN("Achievement save: cannot create {}: {}", save_path.parent_path().string(),
                ec.message());
    return;
  }

  std::string content = "# Achievement unlock state - managed by ReXGlue runtime\n\n";
  for (const auto& [id, filetime] : unlocked) {
    content += fmt::format("[unlocked.{}]\nfiletime = {}\n\n", id, filetime);
  }

  // lp2-nx t101 (2026-12-30, review kernel-io #6): the comment at the top. A write that fails leaves the good file alone;
  // the next unlock writes the whole list again.
  const std::filesystem::path temporary_path = WithSuffix(save_path, ".tmp");
  const std::filesystem::path backup_path = WithSuffix(save_path, ".bak");
  if (!WriteWholeFile(temporary_path, content)) {
    REXSYS_WARN("Achievement save: could not write {} ({} bytes): the file before it stays", temporary_path.string(),
                content.size());
    std::filesystem::remove(temporary_path, ec);
    return;
  }

  const bool had = PathExists(save_path);
  if (had) {
    std::filesystem::remove(backup_path, ec);
    ec.clear();
    std::filesystem::rename(save_path, backup_path, ec);
    if (ec) {
      REXSYS_WARN("Achievement save: {} could not be set aside ({}): the new one stays in {}", save_path.string(),
                  ec.message(), temporary_path.string());
      return;
    }
  }
  ec.clear();
  std::filesystem::rename(temporary_path, save_path, ec);
  if (ec) {
    REXSYS_WARN("Achievement save: rename failed: {}", ec.message());
    if (had) {
      std::error_code back_ec;
      std::filesystem::rename(backup_path, save_path, back_ec);
    }
    return;
  }
  std::filesystem::remove(backup_path, ec);
  REXSYS_INFO("Achievement save: {} unlock(s) written and checked ({} bytes)", unlocked.size(), content.size());
}

void AchievementManager::DispatchCallbacks(
    const std::unordered_map<AchievementListenerHandle, AchievementCallback>& callbacks,
    const AchievementEvent& event) const {
  std::vector<AchievementCallback> snapshot;
  {
    std::lock_guard lock(mutex_);
    snapshot.reserve(callbacks.size());
    for (const auto& [handle, callback] : callbacks) {
      (void)handle;
      snapshot.push_back(callback);
    }
  }
  for (const auto& callback : snapshot) {
    callback(event);
  }
}

}  // namespace rex::system
