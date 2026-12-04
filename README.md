# SA-Timecycle24

SA-Timecycle24 gives Grand Theft Auto: San Andreas a timecycle with 24 hourly entries per weather instead of the stock eight time slots. The Mod Loader companion plugin lets other mods override the 24-hour data using the active profile and mod priorities.

## Differences from the original release

- **Mod-local data.** The original build looked in the game's `data/` directory. This version also loads `timecyc_24h.dat` from the mod folder.
- **Mod Loader priorities.** The companion `timecycle24.dll` lets separate mods supply competing 24-hour tables. Mod Loader selects the replacement using the active profile and mod priorities.
- **Standard timecycle fallback.** If the 24-hour table is missing or invalid, the game uses its original `timecyc.dat` loader. This keeps ordinary Mod Loader replacements usable and prevents eight-slot data from reaching the 24-hour parser.
- **Optional diagnostics.** The INI can enable a log of the selected file, the first malformed line, a standard eight-slot table, or missing 24-hour data. Logging defaults to off.

## Requirements

- Grand Theft Auto: San Andreas 1.0 US (Hoodlum), the original 32-bit PC release.
- An ASI loader for `timecycle24.asi`.
- Mod Loader 0.3.10 for loading `timecycle24.dll` and selecting data by priority.
- A compatible `timecyc_24h.dat` to enable the 24-hour timecycle.

The Win32 builds and file selection were verified on a test harness. In-game compatibility with this build remains unverified.

## Install with Mod Loader

1. Put `timecycle24.asi` in your SA-Timecycle24 mod folder under `modloader/`. If you already have an older copy of the ASI, replace it.
2. Put `timecycle24.dll` in `modloader/.data/plugins/gta3/`.
3. Put `timecyc_24h.dat` next to the ASI, in the mod folder's `data/` subfolder, or in a separate Mod Loader mod folder.
4. Restart the game after changing timecycle files or Mod Loader priorities.

Example layout relative to the game folder

```text
modloader/
  .data/plugins/gta3/timecycle24.dll
  SA-Timecycle24/timecycle24.asi
  SA-Timecycle24/timecyc_24h.dat
  Custom Timecycle/timecyc_24h.dat
```

If both folders are active and `Custom Timecycle` has higher priority, Mod Loader selects its file. The [companion plugin documentation](modloader/timecycle24.md) lists the file it handles.

## How file selection works

1. The ASI first tries the `timecyc_24h.dat` selected by Mod Loader.
2. If that file is unavailable or unreadable, the ASI looks beside itself, in the mod folder's `data/` subfolder, and then in the game's `data/` folder. These local paths also work when the ASI is loaded without the companion DLL.
3. If no usable 24-hour file is found, the game loads the standard `timecyc.dat` through its original loader. This includes any standard `timecyc.dat` replacement selected by Mod Loader.

## Diagnostic log

Place `timecycle24.ini` beside `timecycle24.asi` and set `Logging=1` under `[Diagnostics]` to write `timecycle24.log` in the same folder. Logging is disabled by default and when the INI is missing. Each enabled session overwrites the previous log.

The log reports the loaded 24-hour file's full path, the line number of the first malformed row, a standard eight-slot table supplied in place of a 24-hour table, or a missing 24-hour file.

## Uninstall

Remove `timecycle24.asi` and `modloader/.data/plugins/gta3/timecycle24.dll`. The game will use its regular timecycle loader on the next launch.

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## Author

- Author: shchpln
- [GitHub](https://github.com/shchpln)
- [LibertyCity](https://libertycity.ru/user/shchpln/)
- [Nexus Mods](https://www.nexusmods.com/profile/shchpln)