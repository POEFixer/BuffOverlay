# Buff Overlay

Current version: 1.1.1

Requires POE2Fixer 364 or newer.

Shows the buffs and skill states you care about as large, readable icons and
text anywhere on your screen: charges and stacks, time left, or a word of your
own, for example "BOND 12.4s" next to your character while Ancestral Bond is up.

## Using it

1. Install **Buff Overlay** from the Plugin Manager (the first tab of the
   Plugins window), then tick **Enabled** on its tab. Updates are offered in
   the Plugin Manager too.
2. In **Trackers**, select the example tracker or press **Add tracker**.
3. In **What to watch**, press **Pick** to choose from the buffs (or skills) that
   are active on your character right now, or type the name yourself.
4. In **What to show**, choose icon, text and time left; the preview shows the
   result live.
5. Tick **Arrange on screen** and drag the tracker where you want it. Press
   **Done** at the top of the screen when finished (this also works with the
   POEFixer menu closed).

Settings are saved automatically about a second after each change.

## Settings

### Overlay
- **Arrange on screen**: shows every enabled tracker with a frame you can drag,
  even when its buff is not active. Not remembered after a restart.
- **Text outline**: a thin dark outline that keeps text readable on bright and
  dark parts of the map.
- **Opacity**: how see-through all trackers are.

### Trackers
The list of trackers. The tick box turns a tracker on or off; the dot is green
while the tracker matches something. **Add tracker**, **Duplicate** and
**Remove** manage the list (up to 64 trackers).

### What to watch
- **Tracker name**: your own name for the tracker.
- **Watch**: a buff on your character, or one of your active skills.
- **Name to find**: the game's internal name of the buff or skill. **Pick** lists
  what is active now; a buff name ending in a number (such as `shrine_cold_2`,
  Freezing Shrine) is turned into a "Starts with" rule automatically. POEFixer
  375 and older showed every buff name with a stray `_79` ending; names saved
  from those lists keep finding the same buff.
- **Match**: exact name, starts with, or contains (case-sensitive).
- **Skill value** (skills only): use stage, total uses, available charges, max
  uses, or ready to use.
- **Show when** and **Compare with**: the tracker counts as found only while its
  value meets this condition. The value of a buff is its charges or stacks, the
  same number the tracker shows; for a skill it is the chosen skill value.
- **An icon while a skill is ready**: set **Skill value** to **Ready to use** and
  **Show when** to **When ready**. There is no number to compare then. Ready
  means only that the skill is not on cooldown: missing Power Charges, mana or a
  wrong weapon are not seen. For the charges, add a condition under **Only while**
  (see the example there).
- **Several matches** (buffs only): add up the charges of every matching buff,
  or show the first one only.
- **When not found**: hide the tracker, or show it with 0. This also applies while
  **Show when** is not met or a condition under **Only while** does not hold.

### Only while
Extra conditions for the tracker, up to 3. All of them must hold, or the tracker
counts as not found. What the tracker shows always comes from what it watches,
never from a condition.

- **Add condition** adds one; the button with the bin removes it.
- A condition looks at a **Buff** on your character or at one of your skills
  (**Skill**). Its name works as under **What to watch**, with the same **Pick** list.
- For a buff, **Is on you** and **Is not on you** ask only whether the buff is there.
  Use them for buffs without charges or stacks. A new condition starts with
  **Is on you**. The other choices, such as **Value >=**, compare its charges or
  stacks with the number beside them. A buff that is not on you counts as 0, so
  "less than 5" also holds without the buff.
- For a skill, choose which value is compared. **Ready to use** offers
  **When ready** and **When not ready** instead of a number.
- The dot is green while the condition holds right now, so you see which one is
  missing. A condition without a name is ignored.

Example: an icon that shows only while a skill is ready and you have 5 Power Charges.

1. Press **Add tracker**. Set **Watch** to **An active skill** and choose the skill
   with **Pick**.
2. Set **Skill value** to **Ready to use** and **Show when** to **When ready**.
   Leave **When not found** on **Hide the tracker**.
3. Under **Only while**, press **Add condition**. Enter the name `power_charge`,
   change **Is on you** to **Value >=** and set the number to 5.
4. Under **What to show**, tick **Icon**, choose a picture and set **Text** to
   **None**. **Center on screen** under **Look and position** moves it to the middle.

When you use the skill, the icon disappears. It comes back once the cooldown is over
and you have 5 charges again. The names of the other charges are `frenzy_charge` and
`endurance_charge`.

### What to show
- **Icon**: a picture before the text. Put PNG, JPG or BMP files (up to
  1024 x 1024) into the plugin's `icons` folder and pick them with **Choose**,
  or enter a full path. **Reload** reads a replaced file again.
- **Text**: none, the value (charges, stacks or the skill value), or your own
  custom text.
- **Time left** (buffs only): seconds until the buff ends (minutes:seconds above
  a minute); buffs without a duration show an infinity sign.
- **Icon size** and a live **Preview**.

### Look and position
- **Text size**, **Text colour**, and an optional rounded **Background** behind
  the text.
- **Position**: the top-left corner in screen pixels. **Center on screen** moves
  the tracker to the middle of the screen.

### Diagnostics
Collapsed by default. Lists every buff and active skill the plugin can see on
your character (click a name to copy it) and opens the settings folder.

## Known limits

- Buff and skill names are the game's internal names, not the names shown in
  the game. Use **Pick** or the Diagnostics lists to find them.
- Positions are screen pixels: after changing the game resolution, trackers
  outside the new screen are kept at its edge until you move them.
- Active skills have no duration, so time left is available for buffs only.
- All conditions of a tracker must hold together; there is no "one or the other".
  For that, make two trackers and place them on the same spot.

## Settings file

`config/settings.json` in the plugin folder. Trackers from the original plugin's
`config/settings.txt` are imported automatically the first time.

## Install

Install it from POE2Fixer → Plugins → Plugin Manager (one click, updates included), or download `BuffOverlay.zip` from [Releases](https://github.com/POEFixer/BuffOverlay/releases/latest) and extract it into the POE2Fixer folder (it creates `Plugins\BuffOverlay\`). Then enable the plugin in the Plugins tab.

## Build from source

This repository is the plugin folder from the POE2Fixer source tree (`Plugins/BuffOverlay/`) together with the host files it compiles against, kept at the same relative paths:

- `POEFixer/plugin_sdk/` - the POE2Fixer Plugin SDK v6 headers (`PluginAbi.h`, `PluginSDK.h`)
- `POEFixer/imgui/` - the Dear ImGui sources the DLL compiles against
- `tools/plugin_i18n/gen.py` - the translation tool: after editing `Plugins/BuffOverlay/lang/en.json` run `python tools/plugin_i18n/gen.py Plugins/BuffOverlay` (it rewrites the embedded English header); `--gate` checks every language file and the keys the sources use

1. Install Visual Studio 2022 with the "Desktop development with C++" workload (MSVC v143, Windows 10/11 SDK).
2. Open `BuffOverlay.sln`, select **Release | x64** and build the solution.
3. The plugin is written to `x64\Release\Plugins\BuffOverlay\BuffOverlay.dll` (Release builds carry no debug information, see `Directory.Build.targets`).
4. Copy `BuffOverlay.dll` into `Plugins\BuffOverlay\` next to the POE2Fixer executable, together with `Plugins\BuffOverlay\lang` from this repository (same folder names).

## Credits

Originally created by 1k4ru5g3 (https://github.com/1k4ru5g3/BuffOverlayPlugin).
Maintained by POEFixer since October 2026.
