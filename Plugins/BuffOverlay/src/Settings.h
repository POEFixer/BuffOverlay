// Persistent settings: config/settings.json next to the DLL. The upstream
// key=value file (config/settings.txt) is read once when no JSON exists yet,
// so players who used the original plugin keep their trackers.
#pragma once

#include "Tracker.h"

#include <filesystem>
#include <string>
#include <vector>

namespace BuffOverlay {

// The "version" settings.json is written with.
//  1: a buff tracker's stageCompare / stageValue were saved but never applied.
//  2: they apply, and a tracker has "conditions".
constexpr int kSettingsVersion = 2;

struct Settings {
    std::vector<Tracker> trackers;
    bool textOutline = true;   // dark outline around overlay text
    float opacity = 1.0f;      // multiplies every overlay colour's alpha
};

enum class LoadOrigin {
    Defaults,   // no file at all: first start
    Json,       // config/settings.json
    Legacy,     // migrated from the upstream config/settings.txt
    Unreadable, // a file exists but could not be read: empty settings, written over it only by an edit
    Corrupt,    // settings.json is damaged: empty settings, written over it only by an edit
};

// Parses the upstream key=value format. Unknown keys and malformed values are
// skipped (the field keeps its default). A buff tracker's comparison, which that plugin saved
// without applying it, is dropped.
Settings ParseLegacySettings(const std::string& text);

// Parses settings.json content. Returns false (and leaves out untouched) when
// the text is not a JSON object. From a file older than version 2 (or without a version)
// a buff tracker's comparison is dropped, so the tracker keeps showing what it showed.
bool ParseJsonSettings(const std::string& text, Settings& out);

std::string SerializeJsonSettings(const Settings& s);

// Loads from <dir>/config. Never throws; falls back to defaults.
Settings LoadSettingsFrom(const std::filesystem::path& dir, LoadOrigin& origin);

// Writes <dir>/config/settings.json atomically, unless `onDisk` (the text it was last
// read or written as; empty: not known) says that it holds these settings already.
// Returns false on I/O failure. After a load `onDisk` is the loaded settings serialized, so a
// file of an older version stays byte for byte as it is until a setting changes.
bool SaveSettingsTo(const std::filesystem::path& dir, const Settings& s, std::string& onDisk);

// Best effort: copies a config/settings.json that could not be loaded (Unreadable or
// Corrupt) to settings.json.unreadable / .corrupt before the first save replaces it.
void KeepReplacedCopy(const std::filesystem::path& dir, LoadOrigin origin);

// Best effort: renames config/settings.txt to settings.txt.imported once settings.json
// holds the settings, so the original plugin's values are never imported a second time.
void RetireLegacyFile(const std::filesystem::path& dir);

// The example tracker a first start shows, and its name (stored in English; the
// settings tab shows it in the program language while it is unchanged).
constexpr const char* kExampleTrackerLabel = "Ancestral Bond charges";
Tracker MakeExampleTracker();

} // namespace BuffOverlay
