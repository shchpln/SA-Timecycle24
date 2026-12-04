# Changelog

## 2026-12-04

### Added

- Added optional diagnostic logging, disabled by default and when the INI is missing. It reports the loaded file path, invalid line numbers, standard-format tables, and missing 24-hour data.
- Added a Mod Loader plugin that selects `timecyc_24h.dat` according to the active profile and mod priorities. Changes to the selected file take effect after restarting the game.

### Fixed

- Show the plugin author in the Mod Loader startup log.

- Search for `timecyc_24h.dat` in the mod folder before checking the game's `data` directory when Mod Loader does not provide a usable replacement.
- Fall back to the game's standard `timecyc.dat` loader when no usable 24-hour file is available. This preserves Mod Loader replacements for the standard file and prevents their eight-slot data from reaching the 24-hour parser.
