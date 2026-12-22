# Leveled List Crash Fix
## Description
Leveled List Crash Fix is an SKSE plugin that fixes a niche problem. In Skyrim, Leveled Lists can only have up to 255 entries. Any more and they cause a crash when they would be resolved. This plugin monitors additions/removals, and stops them if a list has 255 entries.

Because Leveled Lists are effectively linked lists, it is possible (and relatively easy) to accidentally create circular leveled lists. A circular leveled list looks like this:
```
[LItemsWeapons]
\__[LItemsSteel]
\__[LItemsOrcish]
...
\__[LItemsSpecial]
   \__[LItemsUniqueSteelSwords]
      \__[LItemsWeapons] !!!!
```
A player won't necessarily crash if a leveled list has a way to resolve that *doesn't* circle forever, but this is not only bad practice, but can guarantee crashes if there *isn't* an out condition. These will show up as errors in xEdit if they are statically created (within plugins), but if a mod creates them using `AddForm` it is impossible to diagnose. Leveled List Crash Fix also monitors illegal additions and prevents them.
## Building
### Requirements:
* CMake
* VCPKG
  * Add the root to an environment variable called `VCPKG_ROOT`.
  * You may also need to add it to your `Path` for the user.
* Visual Studio (with desktop C++ development)
  * Currently using Visual Studio 26 as a generator.
---
### Instructions:
```
git clone https://github.com/SeaSparrowOG/LeveledItemCrashPrevention
cd LeveledItemCrashPrevention
git submodule update --init --recursive
cmake --preset test
cmake --build --preset Debug
```
---
### Automatic deployment to MO2:
You can automatically deploy to MO2's mods folder by defining an Environment Variable named SKYRIM_MODS_FOLDER and pointing it to your MO2 mods folder. It will create a new mod with the appropriate name. After that, simply refresh MO2 and enable the mod.
---
### Actions
This repository uses Github's CI to build the 1.6 and 1.7 release builds.