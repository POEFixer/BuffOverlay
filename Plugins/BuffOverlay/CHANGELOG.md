# Changelog

## 1.1.1

- New part "Only while": up to 3 extra conditions for a tracker, on your buffs and skills. The tracker shows only while all of them hold, for example an icon that appears only while a skill is ready and you have 5 Power Charges.
- "Show when" and "Compare with" now work for buffs too: show a buff only from a number of charges or stacks on.
- A dot beside each condition shows whether it holds right now.
- Your trackers keep working as before. A comparison that was saved for a buff without any effect is cleared.

## 1.1.0

- Built with the plugin SDK headers of POEFixer 438. Nothing changes in what the plugin does.

## 1.0.9

- A stacked buff shows the time left of its last instance. Before, it could count down to 0 while the buff was still on you.
- A damaged settings file is reported and kept instead of being replaced.

## 1.0.8

- Built with the current plugin SDK headers (desktop 398: Path of Exile 2 1.0). Nothing changes in what the plugin does.

## 1.0.7

- Built with the current plugin SDK headers (desktop 396: the Well of Souls offers; desktop 395: merchant tab listings and item granted skills). Nothing changes in what the plugin does.

## 1.0.6

- Buff names saved with the old "_79" ending keep matching after POEFixer 376 shows plain buff ids.
- The example tracker of a new install and the buff name hints use the plain buff id.

## 1.0.5

- Built with the current plugin SDK: a controller that is not XInput reports no port (-1) even when ready.

## 1.0.4

- Follows the program language (ten languages).
- A long text typed in another alphabet (Cyrillic, Thai, Chinese) is no longer cut in the middle of a letter.

## 1.0.3

- Works with the separate menu window (POEFixer 366): the host hands the plugin the right drawing context for its settings tab and for its overlay.
- With the menu in a separate window, an icon dropped from the settings preview is freed only after both windows have drawn it (before, this could crash).
- "Add tracker" and "Center on screen" place the tracker by the game's screen size, not by the size of a separate menu window.

## 1.0.2

- Rebuilt with the updated plugin SDK headers (POEFixer 365 adds optional calls for UI control names, stash objects and tabs, wider entity scans and the host automation flag). No change in what the plugin does.

## 1.0.1

- Diagnostics now looks the same as in the other POEFixer plugins.
- The bottom of the settings tab names the plugin's original author, as in the other plugins maintained by POEFixer.

## 1.0.0

- First POEFixer release of Buff Overlay, with your trackers from the original plugin imported automatically.
- Much lighter on the game: buffs and skills are read 20 times a second instead of every frame, and only when a tracker needs them.
- Pick a buff or skill from what is active on your character; names ending in a changing number get a "Starts with" rule.
- New settings layout with a live preview, plain choices for icon, text and time left, and tooltips on every option.
- "Arrange on screen" lets you drag trackers with the menu open or closed and is no longer left on after a restart.
- Text outline and overall opacity for better readability; time left above a minute shows as minutes:seconds.
- Icons are chosen from the plugin's icons folder inside the overlay (no more blocking file dialog).
- Settings save automatically and safely; removing every tracker no longer brings the example back.
