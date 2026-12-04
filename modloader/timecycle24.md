gta3.timecycle24
=========================================================================
 + __Author__: shchpln ([GitHub](https://github.com/shchpln), [LibertyCity](https://libertycity.ru/user/shchpln/), [Nexus Mods](https://www.nexusmods.com/profile/shchpln))
 + __Priority__: 50
 + __Game__: San Andreas

*************************************************************************

__Description__

This plugin lets Mod Loader select a replacement for `timecyc_24h.dat` using the active profile and mod priorities. The updated `timecycle24.asi` reads the selected file.

| Data File Name | Override | Merge | Readme |
|----------------|----------|-------|--------|
| timecyc_24h.dat | X        |       |        |

__Installation__

- Place `timecycle24.dll` in `modloader/.data/plugins/gta3/`.
- Replace `timecycle24.asi` in the SA-Timecycle24 mod folder with the accompanying build.
- Place each replacement `timecyc_24h.dat` in its own Mod Loader mod folder. Restart the game after changing files or priorities.

If the selected file cannot be loaded, SA-Timecycle24 searches its mod folder and the game's `data` folder. If no usable 24-hour file is available, the game loads the standard `timecyc.dat` through its normal loader.

__Removal__

Remove `timecycle24.dll` from `modloader/.data/plugins/gta3/` to disable priority-based selection.

__Distribution__

Including this plugin in free or paid modpacks, or publishing it on other sites or platforms, requires prior permission from shchpln.
