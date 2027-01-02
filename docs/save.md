# Save files

A file is the first 0x13618 bytes of `gCommonData` (0x7751D8), written whole to `data:/save<n>.bin`
(the path table at 0x6A09A4, indexed by the file number at 0x7887D8 + 0x18).

## Writing
- `Play_SaveAtStatue(play, entrance)` (0x317000) builds the file in place: the entrance to return
  to at `gCommonData` + 0x351C, a flag at + 0x351E, the clock's date and time at + 0x3526, a counter
  at + 0x3530, then `Save_Checksum` (0x1B4EE8, a CRC-16 over the 0x13618 bytes, seed 0x1017)
  into `gCommonData` + 0x1A88, and last a copy of the 0x13618 bytes into the play state's write
  buffer (`PlayState` + 0x3BF4). Its only callers are the two statue actors' update functions,
  0x43F6DC (owl statue) and 0x4BFAB4, on "Yes" of "Save your progress up to this point?".
- `SaveFile_StartWrite(writer)` (0x18DA50), called right after it with `PlayState.saveWriter`
  (+ 0x3BEC), frees a job the writer still holds, then allocates and queues the job that writes
  the buffer (`SaveWriter.buffer`) and sets `SaveWriter.state` to 2. `SaveFile_UpdateWrite`
  (0x18AD44) returns 1 once the writer is idle: when the job is done it frees it, sets the state
  to 0 and clears `CommonData.statueSave` in RAM (the file keeps its 1). The statues' wait states
  call it every update (the owl statue's is 0x48E9D4), and so does `Play_Update` while the writer
  is busy. A write takes under half a second.
- 0x188270, called from `Cutscene_ProcessCommands`, builds the file the same way with
  `CommonData.statueSave` 0 (read, not run). It also copies `SaveData` to `gCommonData` + 0x1A90.

## Loading: a statue file and a cycle file
`SaveFile_Load` reads `CommonData.statueSave` from the file:
- 1 (a statue's save): the file starts at `statueEntrance`, at the saved day and time. Two
  entrances are swapped by flags (0x84A0 to 0x0CA0, 0x9A80 to another). Nothing on the card is
  changed: the file loads the same way again, so in this game a statue save is permanent, not
  the N64 game's owl save that is deleted once loaded.
- 0 (a new file or a cycle's save): the cycle starts over, at entrance 0x1C00 on a file that has
  not left the opening (`gCommonData` + 9 is 0), else 0xD800 at the dawn of the first day.

`CommonData.entrance` (+ 0x3518) is the scene's entrance in play, the one the last scene change
went through (0xD890 at South Clock Town's owl statue, 0x5400 in Termina Field from the warp).
- `SaveFile_StartWriteSlot(writer, n)` (0x43E818) is the file select's writer (new file, copy,
  erase), fed by 0x5923B0.
- `SaveFile_Load` (0x346AB0) reads the file back over `gCommonData` and picks the entrance.

- `FileSelect_LoadGame` (0x48C730, called with file select's game state from 0x5BB740 and
  0x5BBA90) puts the state's `fileNum` in the common data, runs `SaveFile_Load` with its
  `saveWriter` (only the buffer is used, and the read is done on return), sets `Play_Init` as the
  next state, `running` 0, and clears the timers and the HUD's state. It does not look whether the
  file exists.
- File select also starts the service that reads ZL, ZR and the C-stick, `ExtraPad_Start`
  (0x17FB60, no argument that it reads): the service's state, the byte at 0x6B0843 in v1.1, goes 0, 3,
  4 within a frame or two of file select coming up. A file loaded from the title without it stays at
  0, and `PadReader_Read` then takes its other branch, which knows no ZL, ZR or C-stick and gives
  Select as Start (seen live, both ways in, v1.1).

`SaveFile_StartWrite` has no other direct caller in the image.

## Live (USA 1.0 layout under Project Restoration)
- South Clock Town's owl statue is entrance 0xD890. Its first visit plays `hj_tutorial_save.jdx`;
  after it, A in front of the statue shows "Check", then the prompt, then "Progress saved.", and
  `save0.bin` (79384 bytes) holds `SaveData.equipment` at 0x152 as RAM had it.
- Two files saved from the same steps in two runs differ only in the 20 bytes at 0x1380 (small random digits that differ from run to run), their copy at 0x2E08, the checksum at 0x1A88 and the
  clock's seconds at 0x352B.

## Respawn
`CommonData.respawn` (+ 0x13628) holds eight `RespawnData` of 0x20 bytes and
`CommonData.respawnFlag` (+ 0x13624) says which the next scene load uses: with n above 0 the
scene starts from `respawn[n - 1]`, the player at its position and yaw in its room, and the flag
is 0 again once the scene is up. Not saved: both lie past the file's 0x13618 bytes. Seen live
(z3d-mods runs mm-dg0-boot, mm-dg1), the code that reads them is not decompiled:
- At South Clock Town's owl statue (entrance 0xD890) entries 0 and 2 both hold
  (-277, 100, -1630), yaw 0x8000, `playerParams` 0x0DFF, entrance 0xD800, room 0, and the byte
  at + 0x13 is 1; the flag is 0.
- With entry 0 written to (-1406, -1485, 400), yaw 0x8000, entrance 0x3000, room 3, the flag
  to 1 and a scene transition to 0x3000 requested, Woodfall Temple loads with room 3 in place
  of the entrance's room 2, Link stands at that position facing up the flight there, and
  `PlayState.roomNum` (+ 0xC260) reads 3. Every room of the four scenes tried loads this way,
  through no door.

## Unplaced fields, seen by filling them
Not laid out yet; each was set to 0xFF throughout in a fresh file, in South Clock Town.
- `SaveData` + 0x124C, 160 bytes: with the notebook owned, its list then holds events ("A Stay
  at Stock Pot Inn", "Anju's Anguish", ...) with their schedule bars, so the notebook's event
  flags are in this range.
- `SaveData` + 0x11B0, 92 bytes: the Map screen then draws Clock Town's map on the touch screen,
  so the owned-map bits are in this range. The Map of Termina on the top screen stays blank.

## Scene layers
`Play_Init` (0x12A7D4) reads them before it loads the scene (from 0x12AC18): `nextCutsceneIndex`
(`gCommonData` + 0x369E), unless it is 0xFFEF, becomes `SaveData.cutsceneIndex` (+ 0x14) and is 0xFFEF
again; then, with `setup` 0 or 1 and a `cutsceneIndex` below 0xFFF0, `sceneLayer` (+ 0x13620) is 0 or what
0x1EACD8 made it, else it is the index's low four bits plus one and the index is 0. The scene's entry is
`entrance + sceneLayer`. Seen live (z3d-mods run mmcs): 0xFFF7 and a transition to 0x5400 play the ending in
Termina Field on layer 8, the moon breaking, then "Dawn of A New Day" and 0xFFF6's layer 7.

`SaveData.doubleDefense` (+ 0x140): the Great Fairy's update sets it to 1 (0x26DF70) beside its cases for
`magicAcquired` and `doubleMagicAcquired`.

The inventory's slots by item are the byte table at 0x626CDC (item 0 to 0x4C), the N64's `gItemSlots`: the
masks' run from 24 (the Postman's Hat) to 47 (the Fierce Deity's), the bottles share 48.

## Entrances
An entrance is `scene << 9 | spawn << 4 | layer` (`ENTRANCE_SCENE_SHIFT`, `ENTRANCE_SPAWN_SHIFT`,
`ENTRANCE_LAYER_MASK`), and its scene is an index into `gSceneEntranceTable` (0x69FB44, 0x70
entries of 0xC bytes), not `gSceneTable`. An entry holds its spawn count, a list of
`EntranceInfo*` by spawn (each an array by layer) and the scene's N64 name; the name pointer
sits at entry + 8, so Termina Field's entry (0x2A) is the one at 0x69FD3C whose name is
"Z2_00KEIKOKU". Read from the 1.0-layout code (Project Restoration's `code.bin`):
- 0x5400 is Termina Field's spawn 0 (`Z2_00KEIKOKU`, scene 0x2D `z2_00keikoku`), 0xD800 South
  Clock Town's (`Z2_CLOCKTOWER`, scene 0x6F `z2_clocktower`) and 0xD890 its spawn 9, the owl
  statue (flags 0x4A14).
- Entries 0x0B to 0x0D, 0x0F, 0x2E and 0x37 are unused: no spawns, no name.
- `EntranceInfo.scene` is negative for some scenes (Majora's lair -0x0B, Woodfall Temple -0x1B,
  the four dungeons and the boss rooms among them); its absolute value is the `gSceneTable` index.
- File select's plate names the place of a file by `gEntrancePlaceTexts` (0x620808, read by 0x593E4C, called at 0x5BA208
  with the file's `CommonData.entrance` >> 9, or 0x6C on day 0): a message number by entrance scene, 0x100 to 0x155, or
  0x1A0 ("?") for one without a name. Two are no place's: 0x0A (`KAKUSIANA`, the grottos) has 0x0A, "You got a Recovery
  Heart!", and 0x23 (`Z2_YOUSEI_IZUMI`) has 0x23, "You traded for a Large Quiver!". The game saves in neither.
- Entry 0x0E (`SPOT00`, entrance 0x1C00) is the opening's, scene -0x08.

z3d-mods' Debug menu names its warps by these entries and checks each against this table in the
installed code at install.

## A file read, and a void out
`SaveFile_Load` reads the file's `SAVE_FILE_SIZE` (0x13618) bytes from the card right after its start: the call at
`SAVE_FILE_LOAD_READ`, whose result is taken at `SAVE_FILE_LOAD_READ_DONE` (`include/z3D.h`). What follows only needs the
bytes in its buffer.

`Play_VoidOut` (0x230EC8) starts the player where the scene was entered
(`RESPAWN_MODE_DOWN`): it copies the scene's flags that last until it is left (`PLAY_TEMP_*`) into the respawn entry's
`tempSwitchFlags` and `tempCollectFlags`, and the scene entered with respawn flag 1 takes them back.
