# UE2 cache tools, search paths and links: research notes

Researched 2026-12-16 for the planned rewrite of UnrealCacheConverter. The rewrite would move `<game>\Cache\<GUID>.uxx` files into a new `<game>\Download\` folder and make them visible to UT2004, Red Orchestra: Ostfront 41-45 and Killing Floor.

A note on sources. Epic's UDN pages (`docs.unrealengine.com/udk/Two/...`), the BeyondUnreal wiki, unrealadmin.org, ModDB and the BeyondUnreal forums all refused automated fetches (HTTP 403 or 429) during this research. So the engine behaviour below comes mainly from source code on GitHub and from the stock ini files the games ship. Where a claim rests on a community reconstruction of engine source rather than on Epic's own release, the text says so.

## 1. Existing tools

None of the tools below do what the rewrite plans (a separate download folder made visible to the game). They all do what the 2011 tool does: rename each `.uxx` and move it into the stock content folders. There is little code worth reusing; the format is simple enough that the value is in their edge case handling.

| Tool | What it does | Language | License | State |
|---|---|---|---|---|
| [kynikos/ut2004-cachex](https://github.com/kynikos/ut2004-cachex)[^1] (UT2004 CacheX, Dario Giovannetti) | Moves `.uxx` files into the UT2004 folders under their real names, Linux. Shows a preview first, skips unknown extensions, skips files whose `.uxx` is missing, refuses to overwrite an existing target, keeps rotated backups of `cache.ini`. | Python | GPL-3.0 | Last push 2014, version 0.9 |
| [flesniak/ut2004-cache-extractor](https://github.com/flesniak/ut2004-cache-extractor)[^2] | Unfinished extractor with an extension to type table (`u`, `ut2`, `ukx`, `utx`, `usx`, `uax`, `ogg`). | C++ / Qt | GPL-3.0 | Marked WIP, last push 2014 |
| [EliotVU/UT2004-MutCacheExtractor](https://github.com/EliotVU/UT2004-MutCacheExtractor)[^3] | A mutator that adds a "Cache Manager" tab to the in game menu and moves a chosen cache file to its folder, even during online play. Warns that extracting a file the game has open can crash it. | UnrealScript | none stated | Last push 2024 |
| [crarys12/UT2004_Cache_Merge_Tool](https://github.com/crarys12/UT2004_Cache_Merge_Tool)[^4] | Finds the UT2004 Cache folder and "makes cached files permanent". | AutoIt | none stated | Last push 2016, no README |
| [crackman2/KFCacheManager](https://github.com/crackman2/KFCacheManager)[^5] | Killing Floor: lists cache files so the user can select some to delete and saves the configuration. Not a converter. | Free Pascal / Lazarus | MIT | Last push 2023 |
| [KF Linux cache gist](https://gist.github.com/simonecid/7c90f1e9146e948901991732830aabc0)[^6] | Bash: splits each `cache.ini` line on `=`, moves every entry into `System`, then resets `cache.ini` to `[Cache]`. | Bash | none stated | One off script |
| [R33D3M33R/linux-ut99-cache-manager](https://github.com/R33D3M33R/linux-ut99-cache-manager)[^7] | Same job for UT99 (UE1). | Bash | GPL-3.0 | Last push 2017 |
| [Unreal Cache Manager](https://sourceforge.net/projects/unrealcm/)[^8] | GTK+ tool that reads the standard `cache.ini` and exports packages. BSD and Linux. | Python | Public domain | 0.3rc1, last update 2014 |
| [Unreal Tournament Cache Extractor](https://sourceforge.net/projects/uncachextractor/)[^9] | Copies cache files into the right UT folders. Windows. | Delphi | GPL-2.0 | Last update 2013 |
| [Sybren Stüvel's UT2003 Cache Manager](https://stuvel.eu/software/unrealtower/linux/cache-manager/)[^10] | Renames and moves cached files, archives them to `.tar.gz`, rewrites `cache.ini`, clears the cache. Source only (binaries lost). | C++ / Qt 3 | not stated for the code | 1.1.0, page updated 2020 |
| [ButtDroid's UT2004 Cache Extractor](https://buttdroid.itch.io/unreal-tournament-2004-cache-extractor)[^11] | Closed source Windows extractor, pay what you want. | unknown | proprietary | Released, date not stated |
| [GUTS (gUnrealTools)](https://sourceforge.net/p/gunrealtools/news)[^12] | Linux UT2004 tool set that includes a cache manager, umod unpacker and uz2 tool. | not stated | not stated | Last news 2005 |

Other names from the brief: no tool called "UCacheMan" turned up. A 2005 [icculus.org mailing list thread](https://icculus.org/pipermail/ut2004/2005-June/002224.html)[^13] mentions an old `UtCacheManager.tcl` whose download had vanished, and warns that `cache.ini` values must be escaped before they reach a shell, since a crafted entry could run commands. [UE Viewer / UModel](https://github.com/gildor2/UEViewer)[^14] is an asset viewer and exporter, not a cache tool (see section 2). The FilePlanet listing for "UT2004 Cache Extractor v1.5.0" and the BeyondUnreal "UT Cache Converter" review could not be fetched. No dedicated Red Orchestra cache converter was found.

Lessons worth taking from them rather than code:

- **Do not assume the key format.** CacheX's regex expects keys of the form `<32 hex>-<number>` ([source](https://github.com/kynikos/ut2004-cachex/blob/master/src/__init__.py)[^15]). That matches the "generation level" suffix that the UE2.5 package lookup appends to the GUID (`Guid->String()` + `-` + generation, see section 3). Other scripts just split on `=`. The rewrite should split on the first `=` and treat the key as an opaque file stem.
- **Skip, don't overwrite.** CacheX leaves an entry in the cache when the target already exists or the `.uxx` is missing, and only removes lines it actually moved. That is exactly the "lost mappings" bug listed in this repo's `CLAUDE.md`.
- **The extension table differs per game.** CacheX and flesniak map `ut2` to Maps and `ogg` to Music; RO and KF use `rom`. All three games also use `umx` (Music) and `uvx` (Saves) in their `Paths` lists.
- **Files can be in use.** MutCacheExtractor's README notes crashes when moving a file the running game has open. A Windows tool should expect `MoveFile` sharing violations while the game runs.

## 2. Libraries for UE2 packages and ini files

### Package files

The rewrite mostly needs a package's GUID (to detect two different versions of the same file name). That sits in the fixed package header, so a full parser is not needed:

- The header is: tag `0x9E2A83C1` (4 bytes), file version (low 16 bits) and licensee version (high 16 bits), package flags, then name, export and import counts and offsets, then for file version 68 and later a 16 byte GUID followed by a generation count and one (export count, name count) pair per generation. Source: the `FPackageFileSummary` serializer in the UT v432 derived headers in [DarklightGames/UT2004-NativeSDK `Core/Inc/UnLinker.h`](https://github.com/DarklightGames/UT2004-NativeSDK/blob/master/Core/Inc/UnLinker.h)[^16], and the [BeyondUnreal wiki package file format page](https://beyondunrealwiki.github.io/pages/package-file-format.html)[^17] (GUID at offset 36). UT2004, RO and KF packages are versions 118 to 128, well past 68 ([UELib's compatibility table](https://github.com/EliotVU/Unreal-Library)[^18]).
- Reading those 36 + 16 bytes is a few dozen lines in any language. That is the recommended approach.

If more is needed later (listing a package's imports to find dependencies, for example):

| Library | Language | License | UE2 coverage | Notes |
|---|---|---|---|---|
| [UELib (EliotVU/Unreal-Library)](https://github.com/EliotVU/Unreal-Library)[^18], NuGet `Eliot.UELib` | C# / .NET | MIT | Lists UT2004 (3120 to 3369), RO: Ostfront (3323 to 3369) and Killing Floor (3369) | Actively maintained (pushed this month). Reads the summary, names, imports and exports. Best choice if the rewrite is .NET. |
| [UE Viewer / UModel (gildor2/UEViewer)](https://github.com/gildor2/UEViewer)[^14] | C++ | MIT | UE1 to UE4 | Large monolithic viewer and exporter. Learn from its package loader rather than link it. Last push 2024. |
| [butterwagon69/ut_parser](https://github.com/butterwagon69/ut_parser)[^19] | Python | none stated | UT package tool port | No license, so reference only. |
| [rjek/uz2](https://github.com/rjek/uz2)[^20] | C | MIT | `.uz2` compression | Only relevant if the tool ever handles redirect `.uz2` files. |
| [InsultingPros/KFRedirectTool](https://github.com/InsultingPros/KFRedirectTool)[^21] | Rust | GPL-3.0 | KF1 `.uz2` | Same, for KF1 redirects. Maintained. |

### Ini files

UE2 game inis look like ordinary ini files but have two traits most ini libraries mishandle:

- **Repeated keys.** `[Core.System]` holds many `Paths=` lines and order matters, since the engine searches them in order (see the stock files in section 3).
- **`+` and `-` prefixes** in mod inis that add or remove a value from an array, as in Darkest Hour's `Default.ini` (section 3).

A parser for the rewrite must keep every line, in order, and write the file back without reordering or dropping comments. Options: [inih](https://github.com/benhoyt/inih)[^22] (C, New BSD) calls a handler for every `name=value` pair, so it sees repeated keys, but it is read only. In practice a small line based reader and writer that edits only the lines it owns is safer than any general library, because the games rewrite their own ini on exit and the tool must not disturb anything else. `cache.ini` itself is trivial: a `[Cache]` header and `key=value` lines.

## 3. `Paths=` in `[Core.System]` as an alternative to links

**Short answer: yes, and it is the better option.** All three games read their content search paths from repeated `Paths=` lines in `[Core.System]`. Adding lines such as `Paths=../Download/*.u` makes the engine find packages in that folder with no links at all.

### The stock settings

Steam UT2004 ([`UT2004.ini` gist](https://gist.github.com/aktau/887f3c60540b1752ac9844cc5a34b9e7)[^23]):

```ini
[Core.System]
PurgeCacheDays=30
SavePath=../Save
CachePath=../Cache
CacheExt=.uxx
CacheRecordPath=../System/*.ucl
Paths=../System/*.u
Paths=../Maps/*.ut2
Paths=../Textures/*.utx
Paths=../Sounds/*.uax
Paths=../Music/*.umx
Paths=../StaticMeshes/*.usx
Paths=../Animations/*.ukx
Paths=../Saves/*.uvx
```

Killing Floor ([`kf/Default.ini`](https://github.com/GameServerManagers/Game-Server-Configs/blob/main/kf/Default.ini)[^24]) and Red Orchestra ([`ro/default.ini`](https://github.com/GameServerManagers/Game-Server-Configs/blob/main/ro/default.ini)[^25]) have the same keys with `Paths=../Maps/*.rom`, plus extra `Old2k4` subfolder paths. KF also ships an extra `Paths=../TestMaps/*.rom`, which shows that a non stock folder in `Paths` works in KF out of the box.

Red Orchestra evidence: the Darkest Hour mod for RO ships a `Default.ini` that removes the stock paths and re adds them after its own folders, with the comment "UCC loads the first file it finds, so DH's copy of a package wins over the stock one" ([Darklight-Games/DarkestHour `DarkestHourDev/System/Default.ini`](https://github.com/Darklight-Games/DarkestHour/blob/master/DarkestHourDev/System/Default.ini)[^26]):

```ini
-Paths=../Maps/*.rom
+Paths=../DarkestHourDev/Maps/*.rom
+Paths=../System/*.u
```

UT2004 evidence: the README of the [UT2004 Modernized port](https://github.com/K-Adam/UT2004)[^27] tells dedicated server owners to "add the `Paths=` lines of your content to its `UT2004.ini`". Search results also surfaced an unrealadmin.org reference stating that adding directories with the same syntax gives multiple map, texture and sound directories, and a [Steam guide](https://steamcommunity.com/sharedfiles/filedetails/?id=1167664165)[^28] using `+Paths=../Custom/Maps/*.ut2` with `-mod=Custom`, but neither page could be fetched to quote directly.

### How the lookup works

The package lookup is `appFindPackageFile`. Epic never published UE2 engine source. The best readable copy is in the [UT2004 Modernized port, `Core/Src/UnMisc.cpp`](https://github.com/K-Adam/UT2004/blob/main/Core/Src/UnMisc.cpp)[^29], which is modified from retail, so treat the details as strong evidence rather than proof. Its declaration, `appFindPackageFile( const TCHAR* In, const FGuid* Guid, TCHAR* Out, INT GenerationLevel=0 )`, matches the UT2004 era header in [10-p/engine-ut2004 `UnFile.h`](https://github.com/10-p/engine-ut2004/blob/main/Source/Core/Inc/UnFile.h)[^30]. In that code:

1. Each `Paths` entry is tried **in the order listed**. The text after `*` is the extension appended to the package name.
2. Only after all `Paths` entries, and only when a GUID is known (a package the server asked for), does it try `CachePath\<GUID><CacheExt>`, with `-<generation>` appended for later generations.
3. For a file found through `Paths`, `CheckPotentialFileGuid` reads the package header and **accepts it only if its GUID matches** the one requested, so a different version with the same name is skipped and the search continues, eventually to the cache. **`.u` files are exempt:** the code returns "found" for any `.u` by name without checking the GUID.
4. A file found in the cache gets its modification time touched (`appUpdateFileModTime`), which resets its purge clock.

Consequences for the rewrite:

- A `Download` folder listed **after** the stock folders behaves like Source's `download` folder: stock content always wins, and downloaded content fills the gaps.
- Map, texture, sound, mesh and animation packages are safe to move out of the cache even when two servers use different versions, because a GUID mismatch falls through to the cache. But only one file of a given name can live in `Download`, so the second version must stay in `Cache`.
- **`.u` (code) packages are the risk.** Once a `.u` sits in any `Paths` folder it is used by name, whatever its GUID, so a server running a different version of the same `.u` will give a version mismatch on connect. Keeping `.u` files in the cache, or at least checking the GUID before moving and never overwriting, avoids this.

### `CachePath`, `CacheExt`, `PurgeCacheDays`

- `CachePath` (default `../Cache`) and `CacheExt` (default `.uxx`) are `[Core.System]` config properties of `USystem`; the cache file path is `CachePath\<GUID>[-<generation>]<CacheExt>` (same `UnMisc.cpp`).
- `PurgeCacheDays` (default `30`): at startup the engine deletes every `CachePath\*<CacheExt>` file older than that many days ([UT2004 Modernized `Core/Src/UnAnsi.cpp`](https://github.com/K-Adam/UT2004/blob/main/Core/Src/UnAnsi.cpp)[^31]). `0` disables purging. The KF community mod ScrN Balance has a client command that sets `PurgeCacheDays=0` in `KillingFloor.ini` with the comment "Never delete downloaded packages" ([poosh/KF-ScrnBalance CHANGELOG](https://github.com/poosh/KF-ScrnBalance/blob/master/Docs/CHANGELOG.md)[^32]).
- Files moved into `Download` are outside `CachePath`, so they are never purged. That is a feature (no re downloads) and a cost (the folder only grows; the tool should offer its own cleanup).

## 4. Symbolic links, hard links and junctions

### Does the engine follow them?

No first hand reports of UE2 games and NTFS links were found. The engine side can be judged from the UE2 Windows file manager (UT v432 derived headers in [DarklightGames/UT2004-NativeSDK `Core/Inc/FFileManagerWindows.h`](https://github.com/DarklightGames/UT2004-NativeSDK/blob/master/Core/Inc/FFileManagerWindows.h)[^33]):

- `CreateFileReader` and `FileSize` call `CreateFile` with `FILE_ATTRIBUTE_NORMAL` and without `FILE_FLAG_OPEN_REPARSE_POINT`. Microsoft documents that in that case opening a symbolic link returns "a handle to the target" ([Symbolic link effects on file system functions](https://learn.microsoft.com/en-us/windows/win32/fileio/symbolic-link-effects-on-file-systems-functions)[^34]). So reads and size checks go through to the target.
- `FindFiles` uses `FindFirstFile`, which reports the link itself, not the target. A file symlink is not flagged `FILE_ATTRIBUTE_DIRECTORY`, so it is still listed as a file. The engine only uses the names from `FindFiles` (case insensitive fallback search, map lists), then opens each by path, so this should not matter.
- Hard links are ordinary directory entries for the same file, so they are indistinguishable from normal files to any program.
- Directory junctions and directory symlinks are resolved by the file system for every path that passes through them, including `FindFirstFile` patterns such as `..\Maps\*.rom`.

So all three link kinds should work for loading, but this is inferred from the code and Windows documentation; it should be tested in each game.

### Privileges on Windows 10 and 11

| Link | API | Needs | Limits |
|---|---|---|---|
| File symbolic link | `CreateSymbolicLink` | `SeCreateSymbolicLinkPrivilege`, which by default only Administrators hold ([Create symbolic links policy](https://learn.microsoft.com/en-us/windows/security/threat-protection/security-policy-settings/create-symbolic-links)[^35]), so an elevated process. The `SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE` flag (0x2) lets a non elevated process create one, but only once Developer Mode is enabled on the machine ([CreateSymbolicLinkA](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createsymboliclinka)[^36]). | Can cross volumes; the `fsutil behavior set symlinkevaluation` policy can block some kinds. |
| Hard link | `CreateHardLink` | No special privilege, only normal write access. | Files only, **same volume only** ([Hard links and junctions](https://learn.microsoft.com/en-us/windows/win32/fileio/hard-links-and-junctions)[^37]). A Steam library on another drive than `Download` would break this; here both are inside the game folder, so it is fine. |
| Junction | `mklink /J` or a `FSCTL_SET_REPARSE_POINT` call | No special privilege. | Directories only, local volumes only ([same page](https://learn.microsoft.com/en-us/windows/win32/fileio/hard-links-and-junctions)[^37]). Cannot merge one folder into an existing `Maps` folder, so it does not fit per file linking. |

### Steam and anti cheat

No documented problems were found either way. Two practical points:

- Steam's "verify integrity of game files" checks files in the depot. A link placed where a stock file lives would be at risk of being replaced; links or `Paths` entries that only add new names are not part of the depot. This is reasoning, not a documented Steam behaviour.
- Per file links double the bookkeeping: every move needs a link, every cleanup must remove dangling links, and a user copying the game folder may copy links rather than content. The `Paths` approach avoids all of that.

## 5. How the Source engine's `download` folder works

The model the owner cited is the `SearchPaths` block in a Source game's `gameinfo.txt`. Team Fortress 2's file ([SteamTracking/GameTracking-TF2 `tf/gameinfo.txt`](https://github.com/SteamTracking/GameTracking-TF2/blob/master/tf/gameinfo.txt)[^38]) shows the order and Valve's reasoning in its own comments:

1. `game+mod+custom_mod tf/custom/*`: user installed custom content, first.
2. The game's VPK archives, then loose files in the mod folder, then shared HL2 content.
3. Last: `game+download tf/download`.

Valve's comment on that last line: files downloaded from game servers "go into a seperate directory, so that it's easy to keep those files segregated from the official game files or customizations intentially installed by the user. This directory is searched LAST. If you visit a server and download a custom model, etc, we don't want that file to override the default game file indefinitely (after you have left the server)." Servers that do need to override stock files pack them into the map's `.bsp`, which is mounted at the top of the search path only while connected to that map.

Each line is a set of path IDs (`game`, `mod`, `download`, `custom_mod` and so on) and a folder or VPK; the engine searches lines in order and the first hit wins. The `download` path ID is also where the client writes new downloads.

The UE2 `Paths` list is the same mechanism: an ordered list, first match wins. Adding `Download` entries at the end of `[Core.System]` reproduces Source's layering, with one difference: UE2 also checks the GUID for non `.u` packages, which Source does not need because it has no versioned packages.

## What this means for the rewrite

- **Use `Paths=` instead of symbolic links.** Append `Paths=../Download/*.<ext>` lines (one per extension the game uses, after all stock lines) to `[Core.System]` of `UT2004.ini`, `RedOrchestra.ini` or `KillingFloor.ini`. No admin rights, no Developer Mode, no per file links, and it is the same layering Source uses. Keep links only as an optional fallback, and if so prefer hard links (no privilege, same volume).
- **Edit the game ini carefully.** Line based, preserve order and everything else, write only when the game is not running (it rewrites its ini on exit), back it up, and make the change reversible.
- **Read the package GUID before moving.** The 52 byte header gives it. Never overwrite a file in `Download` (or a stock folder) whose GUID differs; leave the second version in the cache.
- **Treat `.u` files specially.** The engine does not check the GUID of `.u` files found through `Paths`, so a moved `.u` can cause version mismatches on other servers. Either keep `.u` in the cache or only move one when no other version is known, and say so in the output.
- **Parse `cache.ini` robustly.** Split on the first `=`, treat the key (which may carry a `-<generation>` suffix) as the `.uxx` stem, skip and keep lines that cannot be handled, and only remove lines for files actually moved. Never wipe the file.
- **Map extensions per game:** `ut2` for UT2004, `rom` for RO and KF, plus `u`, `utx`, `uax`, `umx`, `usx`, `ukx`, `uvx`. Unknown extensions stay in the cache.
- **Purging:** files in `Download` escape `PurgeCacheDays`, so the tool should offer its own cleanup or reporting. Optionally tell users about `PurgeCacheDays=0`.
- **Nothing to fork.** Existing tools are small, mostly GPL, and Linux or UT2004 only. Learn from CacheX's skip and backup rules; use UELib only if the rewrite is .NET and needs more than the header.
- **Test before relying on it:** that each game picks up a package from a `Download` path; whether downloaded maps, mutators and game types then show in the menus (UT2004 lists those from `.ucl` cache record files found through `CacheRecordPath`, per the [ExportCache commandlet page](https://beyondunrealwiki.github.io/pages/exportcachecommandlet.html)[^39]; how the menus treat packages without a `.ucl` was not verified here); and that a hard link or symlink loads if links are kept as a fallback.

## References

Every source below was checked on 2026-12-16 and was reachable. GitHub repositories and files were confirmed through the GitHub API; the SourceForge projects through the SourceForge REST API, because their pages refuse automated requests. The engine source quotes (CacheX's key regex, the `.u` exemption in `CheckPotentialFileGuid`, `PurgeCacheDays`, the Darkest Hour and TF2 comments) were re-read in the cited files.

[^1]: kynikos/ut2004-cachex. <https://github.com/kynikos/ut2004-cachex>
[^2]: flesniak/ut2004-cache-extractor. <https://github.com/flesniak/ut2004-cache-extractor>
[^3]: EliotVU/UT2004-MutCacheExtractor. <https://github.com/EliotVU/UT2004-MutCacheExtractor>
[^4]: crarys12/UT2004_Cache_Merge_Tool. <https://github.com/crarys12/UT2004_Cache_Merge_Tool>
[^5]: crackman2/KFCacheManager. <https://github.com/crackman2/KFCacheManager>
[^6]: KF Linux cache gist. <https://gist.github.com/simonecid/7c90f1e9146e948901991732830aabc0>
[^7]: R33D3M33R/linux-ut99-cache-manager. <https://github.com/R33D3M33R/linux-ut99-cache-manager>
[^8]: Unreal Cache Manager. <https://sourceforge.net/projects/unrealcm/>
[^9]: Unreal Tournament Cache Extractor. <https://sourceforge.net/projects/uncachextractor/>
[^10]: Sybren Stüvel's UT2003 Cache Manager. <https://stuvel.eu/software/unrealtower/linux/cache-manager/>
[^11]: ButtDroid's UT2004 Cache Extractor. <https://buttdroid.itch.io/unreal-tournament-2004-cache-extractor>
[^12]: GUTS (gUnrealTools). <https://sourceforge.net/p/gunrealtools/news>
[^13]: icculus.org mailing list thread. <https://icculus.org/pipermail/ut2004/2005-June/002224.html>
[^14]: UE Viewer / UModel. <https://github.com/gildor2/UEViewer>
[^15]: kynikos/ut2004-cachex, `src/__init__.py`. <https://github.com/kynikos/ut2004-cachex/blob/master/src/__init__.py>
[^16]: DarklightGames/UT2004-NativeSDK `Core/Inc/UnLinker.h`. <https://github.com/DarklightGames/UT2004-NativeSDK/blob/master/Core/Inc/UnLinker.h>
[^17]: BeyondUnreal wiki package file format page. <https://beyondunrealwiki.github.io/pages/package-file-format.html>
[^18]: UELib's compatibility table. <https://github.com/EliotVU/Unreal-Library>
[^19]: butterwagon69/ut_parser. <https://github.com/butterwagon69/ut_parser>
[^20]: rjek/uz2. <https://github.com/rjek/uz2>
[^21]: InsultingPros/KFRedirectTool. <https://github.com/InsultingPros/KFRedirectTool>
[^22]: inih. <https://github.com/benhoyt/inih>
[^23]: `UT2004.ini` gist. <https://gist.github.com/aktau/887f3c60540b1752ac9844cc5a34b9e7>
[^24]: `kf/Default.ini`. <https://github.com/GameServerManagers/Game-Server-Configs/blob/main/kf/Default.ini>
[^25]: `ro/default.ini`. <https://github.com/GameServerManagers/Game-Server-Configs/blob/main/ro/default.ini>
[^26]: Darklight-Games/DarkestHour `DarkestHourDev/System/Default.ini`. <https://github.com/Darklight-Games/DarkestHour/blob/master/DarkestHourDev/System/Default.ini>
[^27]: UT2004 Modernized port. <https://github.com/K-Adam/UT2004>
[^28]: Steam guide. <https://steamcommunity.com/sharedfiles/filedetails/?id=1167664165>
[^29]: UT2004 Modernized port, `Core/Src/UnMisc.cpp`. <https://github.com/K-Adam/UT2004/blob/main/Core/Src/UnMisc.cpp>
[^30]: 10-p/engine-ut2004 `UnFile.h`. <https://github.com/10-p/engine-ut2004/blob/main/Source/Core/Inc/UnFile.h>
[^31]: UT2004 Modernized `Core/Src/UnAnsi.cpp`. <https://github.com/K-Adam/UT2004/blob/main/Core/Src/UnAnsi.cpp>
[^32]: poosh/KF-ScrnBalance CHANGELOG. <https://github.com/poosh/KF-ScrnBalance/blob/master/Docs/CHANGELOG.md>
[^33]: DarklightGames/UT2004-NativeSDK `Core/Inc/FFileManagerWindows.h`. <https://github.com/DarklightGames/UT2004-NativeSDK/blob/master/Core/Inc/FFileManagerWindows.h>
[^34]: Symbolic link effects on file system functions. <https://learn.microsoft.com/en-us/windows/win32/fileio/symbolic-link-effects-on-file-systems-functions>
[^35]: Create symbolic links policy. <https://learn.microsoft.com/en-us/windows/security/threat-protection/security-policy-settings/create-symbolic-links>
[^36]: CreateSymbolicLinkA. <https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createsymboliclinka>
[^37]: Hard links and junctions. <https://learn.microsoft.com/en-us/windows/win32/fileio/hard-links-and-junctions>
[^38]: SteamTracking/GameTracking-TF2 `tf/gameinfo.txt`. <https://github.com/SteamTracking/GameTracking-TF2/blob/master/tf/gameinfo.txt>
[^39]: ExportCache commandlet page. <https://beyondunrealwiki.github.io/pages/exportcachecommandlet.html>
