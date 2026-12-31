// Tracker model and the pure rules that turn a buff / active-skill list into
// what one tracker shows. No ImGui, no host calls: tests/ builds it without the SDK.
#pragma once

#include "TextUtil.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace BuffOverlay {

enum class MatchMode : int { Exact = 0, Prefix = 1, Contains = 2 };
enum class SourceMode : int { Buff = 0, ActiveSkill = 1 };
enum class StageCompare : int { Any = 0, Equal = 1, NotEqual = 2, Greater = 3, GreaterEqual = 4, Less = 5, LessEqual = 6 };
enum class SkillValue : int { UseStage = 0, TotalUses = 1, AvailableCharges = 2, MaxUses = 3, CanBeUsed = 4 };
enum class MissingMode : int { Hide = 0, ShowZero = 1 };

// The comparison of an extra condition: 1..6 are StageCompare's, so StageMatches judges them.
enum class ConditionCompare : int {
    Present = 0, Equal = 1, NotEqual = 2, Greater = 3, GreaterEqual = 4, Less = 5, LessEqual = 6, Absent = 7
};
static_assert(static_cast<int>(ConditionCompare::Equal) == static_cast<int>(StageCompare::Equal) &&
              static_cast<int>(ConditionCompare::NotEqual) == static_cast<int>(StageCompare::NotEqual) &&
              static_cast<int>(ConditionCompare::Greater) == static_cast<int>(StageCompare::Greater) &&
              static_cast<int>(ConditionCompare::GreaterEqual) == static_cast<int>(StageCompare::GreaterEqual) &&
              static_cast<int>(ConditionCompare::Less) == static_cast<int>(StageCompare::Less) &&
              static_cast<int>(ConditionCompare::LessEqual) == static_cast<int>(StageCompare::LessEqual));

// The stored display mode keeps the upstream numbering (0..10) so existing
// settings load unchanged. The settings tab edits it as three independent
// parts (icon, text, time left) through Compose/Decompose below.
enum class DisplayMode : int {
    Charges = 0, CustomText = 1, Icon = 2, IconAndCharges = 3, IconAndText = 4,
    TimeLeft = 5, ChargesAndTimeLeft = 6, CustomTextAndTimeLeft = 7,
    IconAndTimeLeft = 8, IconChargesAndTimeLeft = 9, IconTextAndTimeLeft = 10,
};
constexpr int kDisplayModeCount = 11;

enum class TextPart : int { None = 0, Value = 1, Custom = 2 };

struct DisplayParts {
    bool icon = false;
    TextPart text = TextPart::Value;
    bool time = false;
};

inline DisplayParts Decompose(DisplayMode m) {
    switch (m) {
        case DisplayMode::Charges:                return { false, TextPart::Value,  false };
        case DisplayMode::CustomText:             return { false, TextPart::Custom, false };
        case DisplayMode::Icon:                   return { true,  TextPart::None,   false };
        case DisplayMode::IconAndCharges:         return { true,  TextPart::Value,  false };
        case DisplayMode::IconAndText:            return { true,  TextPart::Custom, false };
        case DisplayMode::TimeLeft:               return { false, TextPart::None,   true  };
        case DisplayMode::ChargesAndTimeLeft:     return { false, TextPart::Value,  true  };
        case DisplayMode::CustomTextAndTimeLeft:  return { false, TextPart::Custom, true  };
        case DisplayMode::IconAndTimeLeft:        return { true,  TextPart::None,   true  };
        case DisplayMode::IconChargesAndTimeLeft: return { true,  TextPart::Value,  true  };
        case DisplayMode::IconTextAndTimeLeft:    return { true,  TextPart::Custom, true  };
    }
    return {};
}

// Every combination maps to a stored mode; "nothing at all" becomes the value.
inline DisplayMode Compose(DisplayParts p) {
    if (!p.icon && p.text == TextPart::None && !p.time) p.text = TextPart::Value;
    if (p.icon) {
        if (p.time) {
            return p.text == TextPart::Value  ? DisplayMode::IconChargesAndTimeLeft
                 : p.text == TextPart::Custom ? DisplayMode::IconTextAndTimeLeft
                                              : DisplayMode::IconAndTimeLeft;
        }
        return p.text == TextPart::Value  ? DisplayMode::IconAndCharges
             : p.text == TextPart::Custom ? DisplayMode::IconAndText
                                          : DisplayMode::Icon;
    }
    if (p.time) {
        return p.text == TextPart::Value  ? DisplayMode::ChargesAndTimeLeft
             : p.text == TextPart::Custom ? DisplayMode::CustomTextAndTimeLeft
                                          : DisplayMode::TimeLeft;
    }
    return p.text == TextPart::Custom ? DisplayMode::CustomText : DisplayMode::Charges;
}

struct Color { float r = 1, g = 1, b = 1, a = 1; };

inline bool IsSkill(int source) { return static_cast<SourceMode>(source) == SourceMode::ActiveSkill; }

// An extra condition of a tracker. The tracker is found only while all of them hold; what it
// shows never comes from them.
struct Condition {
    int source = static_cast<int>(SourceMode::Buff);
    std::string pattern;   // empty: not checked, as if it held
    // Exact, unlike a tracker: "power_charge" as a prefix would also count the game's
    // power_charge_on_mana_spent.
    int matchMode = static_cast<int>(MatchMode::Exact);
    int skillValue = static_cast<int>(SkillValue::UseStage);
    int compare = static_cast<int>(ConditionCompare::Present);
    int value = 0;
};
constexpr size_t kMaxConditions = 3;

// One tracker as stored in settings.json. Plain data, safe to copy.
struct Tracker {
    bool enabled = true;
    std::string label = "Tracker";
    std::string pattern;
    int source = static_cast<int>(SourceMode::Buff);
    int matchMode = static_cast<int>(MatchMode::Prefix);
    int skillValue = static_cast<int>(SkillValue::UseStage);
    // Compares the value the tracker shows; a comparison that does not hold is "not found".
    int stageCompare = static_cast<int>(StageCompare::Any);
    int stageValue = 0;
    std::vector<Condition> conditions;   // at most kMaxConditions
    int displayMode = static_cast<int>(DisplayMode::Charges);
    int missingMode = static_cast<int>(MissingMode::Hide);
    bool sumCharges = true;
    std::string customText = "BUFF";
    std::string iconPath;
    float x = 500.0f;
    float y = 300.0f;
    float fontScale = 2.0f;
    float iconSize = 42.0f;
    Color color{ 1, 1, 1, 1 };
    bool textBackground = false;
    Color backgroundColor{ 0.0f, 0.0f, 0.0f, 0.70f };
};

// Ranges every loaded or edited value is clamped into.
constexpr float kMinFontScale = 0.5f, kMaxFontScale = 5.0f;
constexpr float kMinIconSize = 12.0f, kMaxIconSize = 128.0f;
constexpr float kMaxCoord = 16384.0f;
constexpr size_t kMaxTrackers = 64;
constexpr size_t kMaxTextLen = 256;
constexpr size_t kMaxPathLen = 1024;

// "Ready to use" is yes or no (1 or 0), not a number to compare.
inline bool IsReadyValue(int source, int skillValue) {
    return IsSkill(source) && static_cast<SkillValue>(skillValue) == SkillValue::CanBeUsed;
}

// Where a comparison starts. A condition on a buff starts as "is on you": a buff without charges
// can come with 0, and ">= 1" would not hold for it. One on a skill starts as ">= 1", on "Ready to
// use" as "when ready".
inline void ResetComparison(Tracker& t) {
    t.stageCompare = static_cast<int>(StageCompare::Any);
    t.stageValue = 0;
}
inline void ResetComparison(Condition& c) {
    c.compare = static_cast<int>(!IsSkill(c.source)                     ? ConditionCompare::Present
                                 : IsReadyValue(c.source, c.skillValue) ? ConditionCompare::Equal
                                                                        : ConditionCompare::GreaterEqual);
    c.value = 1;
}

inline float Clamp01(float v) { return std::isfinite(v) ? std::clamp(v, 0.0f, 1.0f) : 1.0f; }

inline void Sanitize(Condition& c) {
    c.source = std::clamp(c.source, 0, 1);
    c.matchMode = std::clamp(c.matchMode, 0, 2);
    c.skillValue = std::clamp(c.skillValue, 0, 4);
    c.compare = std::clamp(c.compare, 0, 7);
    // Ready is 1 or 0; the page shows any other number as "when ready", so it has to mean that.
    if (IsReadyValue(c.source, c.skillValue) && c.compare == static_cast<int>(ConditionCompare::Equal))
        c.value = c.value != 0 ? 1 : 0;
    Utf8Truncate(c.pattern, kMaxTextLen);
}

inline void Sanitize(Tracker& t) {
    auto clampInt = [](int v, int lo, int hi) { return std::clamp(v, lo, hi); };
    t.source = clampInt(t.source, 0, 1);
    t.matchMode = clampInt(t.matchMode, 0, 2);
    t.skillValue = clampInt(t.skillValue, 0, 4);
    t.stageCompare = clampInt(t.stageCompare, 0, 6);
    t.displayMode = clampInt(t.displayMode, 0, kDisplayModeCount - 1);
    t.missingMode = clampInt(t.missingMode, 0, 1);
    auto finiteOr = [](float v, float d) { return std::isfinite(v) ? v : d; };
    t.x = std::clamp(finiteOr(t.x, 500.0f), 0.0f, kMaxCoord);
    t.y = std::clamp(finiteOr(t.y, 300.0f), 0.0f, kMaxCoord);
    t.fontScale = std::clamp(finiteOr(t.fontScale, 2.0f), kMinFontScale, kMaxFontScale);
    t.iconSize = std::clamp(finiteOr(t.iconSize, 42.0f), kMinIconSize, kMaxIconSize);
    for (Color* c : { &t.color, &t.backgroundColor }) {
        c->r = Clamp01(c->r); c->g = Clamp01(c->g); c->b = Clamp01(c->b); c->a = Clamp01(c->a);
    }
    // Cut on a character boundary: labels and texts are often Cyrillic, Thai or CJK.
    Utf8Truncate(t.label, kMaxTextLen);
    Utf8Truncate(t.pattern, kMaxTextLen);
    Utf8Truncate(t.customText, kMaxTextLen);
    Utf8Truncate(t.iconPath, kMaxPathLen);
    if (t.conditions.size() > kMaxConditions) t.conditions.resize(kMaxConditions);
    for (Condition& c : t.conditions) Sanitize(c);
    // Active skills carry no remaining time: drop the time part for them.
    if (static_cast<SourceMode>(t.source) == SourceMode::ActiveSkill) {
        DisplayParts p = Decompose(static_cast<DisplayMode>(t.displayMode));
        if (p.time) {
            p.time = false;
            t.displayMode = static_cast<int>(Compose(p));
        }
    }
}

// The settings page changes what a Tracker or a Condition looks at only through these two: the
// comparison starts again, so a number set for one kind never applies to another.
template <class Watched>
void SetSource(Watched& w, int source) {
    w.source = source;
    ResetComparison(w);
    Sanitize(w);
}
template <class Watched>
void SetSkillValue(Watched& w, int skillValue) {
    w.skillValue = skillValue;
    ResetComparison(w);
    Sanitize(w);
}

inline bool Matches(const std::string& name, const std::string& pattern, MatchMode mode) {
    if (pattern.empty()) return false;
    switch (mode) {
        case MatchMode::Exact:    return name == pattern;
        case MatchMode::Prefix:   return name.size() >= pattern.size() && name.compare(0, pattern.size(), pattern) == 0;
        case MatchMode::Contains: return name.find(pattern) != std::string::npos;
    }
    return false;
}

// Buff names only (never skills). POEFixer 375 and older showed every buff name
// with a stray "_79" ending; 376 and newer show the plain id. Users' saved patterns
// still carry that ending, so they are judged against name + "_79" as well:
//  - a pattern ending in "_79": Exact and Prefix match the name equal to the
//    pattern without "_79", Contains a name that ends with it;
//  - a Prefix pattern ending in "_" (the picker's prefix of an old "<id>_79")
//    matches the name equal to the pattern without that "_".
// Nothing else is broadened: "x_79" never prefix-matches "x_other".
inline bool MatchesBuffName(const std::string& name, const std::string& pattern, MatchMode mode) {
    if (Matches(name, pattern, mode)) return true;
    if (name.empty()) return false;
    auto namePlus = [&](const char* ending) {  // pattern == name + ending
        const size_t n = std::strlen(ending);
        return pattern.size() == name.size() + n && pattern.compare(0, name.size(), name) == 0 &&
               pattern.compare(name.size(), n, ending) == 0;
    };
    switch (mode) {
        case MatchMode::Exact:    return namePlus("_79");
        case MatchMode::Prefix:   return namePlus("_79") || namePlus("_");
        case MatchMode::Contains: {
            if (pattern.size() <= 3 || pattern.compare(pattern.size() - 3, 3, "_79") != 0) return false;
            const size_t n = pattern.size() - 3;
            return name.size() >= n && name.compare(name.size() - n, n, pattern, 0, n) == 0;
        }
    }
    return false;
}

inline bool StageMatches(int actual, StageCompare mode, int expected) {
    switch (mode) {
        case StageCompare::Any:          return true;
        case StageCompare::Equal:        return actual == expected;
        case StageCompare::NotEqual:     return actual != expected;
        case StageCompare::Greater:      return actual > expected;
        case StageCompare::GreaterEqual: return actual >= expected;
        case StageCompare::Less:         return actual < expected;
        case StageCompare::LessEqual:    return actual <= expected;
    }
    return true;
}

// The minimum a tracker needs from a buff / skill (decoupled from the SDK
// structs so tests can feed plain values).
struct BuffSample {
    std::string name;
    float totalTime = 0.0f;
    float timeLeft = 0.0f;
    int charges = 0;
};

struct SkillSample {
    std::string name;
    int useStage = 0;
    int totalUses = 0;
    int maxUses = 0;
    int activeCooldowns = 0;
    bool canBeUsed = false;
};

inline bool IsPermanent(const BuffSample& b) {
    return b.totalTime <= 0.0f || !std::isfinite(b.timeLeft) || !std::isfinite(b.totalTime);
}

// The game keeps one entry per instance of a buff (a charge can be its own instance with its own
// timer). Turns that list into one entry per name, in the order the names first appear: the
// charges are the first instance's plus one per further instance, as the game's charge icon counts
// them, and the time is that of the instance that ends last, because the buff lasts until then. A
// permanent instance decides only when no timed one is there.
inline void MergeInstances(std::vector<BuffSample>& buffs) {
    size_t count = 0;
    for (size_t i = 0; i < buffs.size(); ++i) {
        BuffSample& b = buffs[i];
        const auto end = buffs.begin() + static_cast<std::ptrdiff_t>(count);
        const auto have = std::find_if(buffs.begin(), end, [&](const BuffSample& o) { return o.name == b.name; });
        if (have == end) {
            if (count != i) buffs[count] = std::move(b);
            ++count;
            continue;
        }
        ++have->charges;
        if (!IsPermanent(b) && (IsPermanent(*have) || b.timeLeft > have->timeLeft)) {
            have->timeLeft = b.timeLeft;
            have->totalTime = b.totalTime;
        }
    }
    buffs.resize(count);
}

inline int SkillValueOf(const SkillSample& s, SkillValue v) {
    switch (v) {
        case SkillValue::UseStage:         return s.useStage;
        case SkillValue::TotalUses:        return s.totalUses;
        case SkillValue::AvailableCharges: return std::max(0, s.maxUses - s.activeCooldowns);
        case SkillValue::MaxUses:          return s.maxUses;
        case SkillValue::CanBeUsed:        return s.canBeUsed ? 1 : 0;
    }
    return s.useStage;
}

// "totem_ancestral_bond_reservation_79" -> prefix "totem_ancestral_bond_reservation_":
// names whose trailing number changes are matched by their prefix.
inline bool SplitNumericSuffix(const std::string& name, std::string& prefix) {
    size_t end = name.size();
    while (end > 0 && name[end - 1] >= '0' && name[end - 1] <= '9') --end;
    if (end == name.size() || end < 2 || name[end - 1] != '_') return false;
    prefix = name.substr(0, end);
    return true;
}

// Whether the extra condition holds for these (merged) buffs and skills.
//  - Buff: the comparison takes the summed charges of every match, and no match is 0.
//  - Skill: one matching skill whose value passes is enough; without a match no comparison holds.
inline bool ConditionHolds(const Condition& c, const std::vector<BuffSample>& buffs,
                           const std::vector<SkillSample>& skills) {
    if (c.pattern.empty()) return true;
    const MatchMode mode = static_cast<MatchMode>(c.matchMode);
    const ConditionCompare compare = static_cast<ConditionCompare>(c.compare);
    const bool numeric = compare != ConditionCompare::Present && compare != ConditionCompare::Absent;
    const StageCompare stage = static_cast<StageCompare>(c.compare);   // read only when numeric
    bool present = false;
    if (IsSkill(c.source)) {
        for (const SkillSample& sk : skills) {
            if (!Matches(sk.name, c.pattern, mode)) continue;
            present = true;
            if (numeric && StageMatches(SkillValueOf(sk, static_cast<SkillValue>(c.skillValue)), stage, c.value))
                return true;
        }
        if (numeric) return false;
    } else {
        int sum = 0;
        for (const BuffSample& b : buffs) {
            if (!MatchesBuffName(b.name, c.pattern, mode)) continue;
            present = true;
            sum += b.charges;
        }
        if (numeric) return StageMatches(sum, stage, c.value);
    }
    return present == (compare == ConditionCompare::Present);
}

// Which of the player's two lists are needed, or were read.
struct PlayerLists {
    bool buffs = false;
    bool skills = false;
};

// Only an enabled tracker with a name is judged; the game is read for no other.
inline bool IsJudged(const Tracker& t) { return t.enabled && !t.pattern.empty(); }

inline PlayerLists ListsNeeded(const std::vector<Tracker>& trackers) {
    PlayerLists need;
    const auto add = [&need](int source) { (IsSkill(source) ? need.skills : need.buffs) = true; };
    for (const Tracker& t : trackers) {
        if (!IsJudged(t)) continue;
        add(t.source);
        for (const Condition& c : t.conditions)
            if (!c.pattern.empty()) add(c.source);
    }
    return need;
}

// Fills the player's two lists for one sample, whatever they held before, and says which of them
// were read. A list the player has no component for just now is not read, which is not an empty list.
// `both`: also a list that no tracker needs. `game` is the player as the program sees it:
//   FindPlayer()                          once per sample, only when a list is needed
//   HasBuffs(), HasSkills()               whether the player has the component of that list
//   ReadBuffs(buffs), ReadSkills(skills)  append every instance of a buff / every skill
template <class Game>
PlayerLists SampleLists(const std::vector<Tracker>& trackers, bool both, Game& game, std::vector<BuffSample>& buffs,
                        std::vector<SkillSample>& skills) {
    buffs.clear();
    skills.clear();
    const PlayerLists need = both ? PlayerLists{ true, true } : ListsNeeded(trackers);
    PlayerLists read;
    if (!need.buffs && !need.skills) return read;
    game.FindPlayer();
    read.buffs = need.buffs && game.HasBuffs();
    read.skills = need.skills && game.HasSkills();
    if (read.buffs) {
        game.ReadBuffs(buffs);
        MergeInstances(buffs);
    }
    if (read.skills) game.ReadSkills(skills);
    return read;
}

// NotChecked: no name, a list that was not read, or a tracker that is not judged.
enum class ConditionState : unsigned char { NotChecked = 0, Holds = 1, Fails = 2 };

// What a tracker resolved to at one sample.
struct TrackerState {
    bool found = false;
    int value = 0;
    bool timed = false;       // at least one matching buff has a finite duration
    bool permanent = false;   // at least one matching buff is permanent
    float timeLeft = 0.0f;    // longest remaining time among timed matches
    std::array<ConditionState, kMaxConditions> conditions{};   // by index in Tracker::conditions
};

// What the tracker watches, with its own comparison and without the extra conditions.
inline TrackerState EvaluateWatched(const Tracker& t, const std::vector<BuffSample>& buffs,
                                    const std::vector<SkillSample>& skills) {
    TrackerState s;
    const MatchMode mode = static_cast<MatchMode>(t.matchMode);
    if (IsSkill(t.source)) {
        const SkillValue v = static_cast<SkillValue>(t.skillValue);
        for (const SkillSample& sk : skills) {
            if (!Matches(sk.name, t.pattern, mode)) continue;
            const int candidate = SkillValueOf(sk, v);
            if (!StageMatches(candidate, static_cast<StageCompare>(t.stageCompare), t.stageValue)) continue;
            s.found = true;
            s.value = candidate;
            break;
        }
        return s;
    }
    for (const BuffSample& b : buffs) {
        if (!MatchesBuffName(b.name, t.pattern, mode)) continue;
        if (!s.found) {
            s.found = true;
            s.value = b.charges;
        } else if (t.sumCharges) {
            s.value += b.charges;
        }
        // Several matches: show the longest remaining duration, since the
        // tracked effect lasts until the last matching timed buff ends.
        if (IsPermanent(b)) {
            s.permanent = true;
        } else {
            const float remaining = std::max(0.0f, b.timeLeft);
            if (!s.timed || remaining > s.timeLeft) s.timeLeft = remaining;
            s.timed = true;
        }
        if (!t.sumCharges) break;
    }
    if (s.found && !StageMatches(s.value, static_cast<StageCompare>(t.stageCompare), t.stageValue)) return {};
    return s;
}

// `read` says which lists were read for this sample: a condition on a list that was not read is
// unknown and does not count as holding.
inline TrackerState Evaluate(const Tracker& t, const std::vector<BuffSample>& buffs,
                             const std::vector<SkillSample>& skills, PlayerLists read = { true, true }) {
    TrackerState s = EvaluateWatched(t, buffs, skills);
    std::array<ConditionState, kMaxConditions> states{};
    bool all = true;
    for (size_t i = 0; i < std::min(t.conditions.size(), kMaxConditions); ++i) {
        const Condition& c = t.conditions[i];
        if (c.pattern.empty()) continue;
        const bool known = IsSkill(c.source) ? read.skills : read.buffs;
        const bool holds = known && ConditionHolds(c, buffs, skills);
        if (!holds) all = false;
        if (known && IsJudged(t)) states[i] = holds ? ConditionState::Holds : ConditionState::Fails;
    }
    if (!all) s = {};
    s.conditions = states;
    return s;
}

// The words FormatTrackerText writes, in the program language: the caller looks
// them up (the tests pass their own), so this header needs no plugin SDK.
struct TrackerWords {
    const char* ready = "";      // a skill that can be used now
    const char* notReady = "";
    const char* seconds = "";    // a time under a minute: "{value}s", {value} = "12.3"
};

// `text` with its "{value}" replaced by `value`, into out (no allocation).
inline void FillValue(char* out, size_t size, const char* text, const char* value) {
    if (!out || size == 0) return;
    const char* mark = text ? std::strstr(text, "{value}") : nullptr;
    if (!mark) {
        std::snprintf(out, size, "%s", value);
        return;
    }
    std::snprintf(out, size, "%.*s%s%s", static_cast<int>(mark - text), text, value, mark + 7);
    DropIncompleteUtf8Tail(out);
}

// Formats the text part of a tracker into buf (no allocation; called per
// frame). elapsed = seconds since the sample, subtracted from the time left.
inline void FormatTrackerText(const Tracker& t, const TrackerState& s, float elapsed, const TrackerWords& words,
                              char* buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    const DisplayParts parts = Decompose(static_cast<DisplayMode>(t.displayMode));
    const bool skill = static_cast<SourceMode>(t.source) == SourceMode::ActiveSkill;

    char value[64] = "";
    if (parts.text == TextPart::Value) {
        if (skill && static_cast<SkillValue>(t.skillValue) == SkillValue::CanBeUsed) {
            std::snprintf(value, sizeof(value), "%s", (s.found && s.value != 0) ? words.ready : words.notReady);
            DropIncompleteUtf8Tail(value);
        } else
            std::snprintf(value, sizeof(value), "%d", s.found ? s.value : 0);
    }

    char time[64] = "";
    if (parts.time && !skill) {
        // The infinity sign only when no timed buff matched.
        if (s.found && !s.timed && s.permanent) {
            // The host font carries no U+221E; the merged icon font has an infinity sign.
            std::snprintf(time, sizeof(time), "%s", "\xef\x94\xb4");  // ICON_FA_INFINITY
        } else {
            float left = s.found ? s.timeLeft - std::max(0.0f, elapsed) : 0.0f;
            if (left < 0.0f) left = 0.0f;
            if (left >= 60.0f) {
                std::snprintf(time, sizeof(time), "%d:%02d", static_cast<int>(left) / 60, static_cast<int>(left) % 60);
            } else {
                char number[16];
                std::snprintf(number, sizeof(number), "%.1f", left);
                FillValue(time, sizeof(time), words.seconds, number);
            }
        }
    }

    const char* text = parts.text == TextPart::Custom ? t.customText.c_str()
                     : parts.text == TextPart::Value  ? value : "";
    if (text[0] && time[0])
        std::snprintf(buf, size, "%s  %s", text, time);
    else
        std::snprintf(buf, size, "%s", text[0] ? text : time);
    // A long custom text in a short buffer: never end inside a character.
    DropIncompleteUtf8Tail(buf);
}

} // namespace BuffOverlay
