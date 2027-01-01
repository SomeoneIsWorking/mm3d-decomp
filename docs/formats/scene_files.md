# Scene and room files (`scenes/*.zsi`)

USA rev 1. A scene is `scenes/<name>_info.zsi`, its rooms `scenes/<name>_<n>_info.zsi`. Some are
wrapped in LzS (lzs.md), some are not: of the rooms with stairs, `z2_town_0`, `z2_clocktower_0`,
`z2_ichiba_0`, `z2_backtown_0`, `z2_milk_bar_0` and `z2_musichouse_0` are wrapped, the dungeon and
house rooms are plain; every scene file read so far is wrapped. The game loads a plain file in
place of a wrapped one (z3d-mods run mm-st2: East Clock Town from an unwrapped `z2_town_0`).

## Layout
- Header: `ZSI\x09`, a 12-byte name, then the Z64-style header commands at 0x10. Command words
  that are offsets count from 0x10. OoT3D's files are the same with `ZSI\x01`.
- A room's mesh command (0x0A) leads to one mesh entry whose model pointers name CMB models inside
  the file; a room without geometry has a mesh header with no entry (`z2_inisie_r_5`).
- Room CMBs are version 10 and carry their own texture data. Against OoT3D's version 6: one more
  chunk pointer in the header (qtrs, after the skeleton's), a tangent slice in `vatr` and a
  tangent attribute in each `sepd` after the normal, 0x16C bytes per material, 0x0C per mesh
  entry. (Layout from noclip.website's `cmb.ts`, MIT; read and rewritten by z3d-mods'
  `tools/z3dmods/cmb.py`.)

## Spawns, entrances and doors (scene commands 0x00, 0x06, 0x0E)
The command's second byte is the count and its word the list's offset, as in the N64 games.
- 0x00, the spawns: 16 bytes each, s16 actor id (0, the player), s16 x, y, z, three s16
  rotations, u16 params.
- 0x06, the entrances: two bytes each, the spawn and the room it loads. Woodfall Temple's
  (`z2_miturin`) are (0, 2), (1, 11), (2, 11), (3, 2).
- 0x0E, the doors between rooms: 16 bytes each, s8 room and u8 camera on one side, the same for
  the other side, s16 actor id, s16 x, y, z, s16 turn, u16 params. The ids are 0x05 (seven in
  `z2_kindan2` and `z2_hakashita`), 0x1D (Woodfall Temple's twelve between rooms), 0x17 (every
  one of `z2_danpei`'s eight, and five between Woodfall Temple's rooms 10 and 1 at one height)
  and 0xAC (four in Woodfall Temple with the same room on both sides). The actors behind the
  ids are not read; none was opened in a run. A room behind a door loads without it through
  `CommonData.respawn` (docs/save.md, "Respawn").

## Collision (scene command 0x03)
The header is OoT3D's (decomp/oot3d `docs/notes/scene_collision.md`) with two more bytes before
the bounds: the vertex count is at +0x0E and the triangle count at +0x10; the vertex list offset
stays at +0x18 and the triangle list at +0x1C. Vertices are three s16, triangles 20 bytes (u16
type, three u16 corners with flags in the top three bits, s16 normal x3, u16 0, f32 distance):
the normal comes before the zero word, where OoT3D has it after. Every triangle of every scene
fits `(vB - vA) x (vC - vA)` and `n.p == -distance` read that way, and none read OoT3D's way.
A triangle written OoT3D's way is not a floor: Link fell through the Astral Observatory's stairs
(z3d-mods run mm-st5-1) and stands on them written this way (mm-st6-1).
`z2_kindan2`: 1851 vertices from 0x220 end at 0x2D82, 2671 triangles from 0x2D84 end at 0xFE30,
where the next list starts.

The static collision context is at `PlayState +0xAB0`, laid out as OoT3D's (decomp/oot3d
`docs/notes/scene_collision.md`): the node list's length is the u16 at +0x44 (57319 in South
Clock Town), the nodes used the u16 at +0x46.

### The room a scene's collision gets (BgCheck_Allocate, 0x29B738)
Scene command 0x03 (`Scene_CommandCollisionHeader`, 0x48ABD0) calls it; the names are in
`include/z3D.h`. Every scene gets 0x40000 bytes.

| Scene | Cells x, y, z | Moving collision: nodes, triangles, vertices |
|---|---|---|
| `sBgCheckSpotScenes` (0x65C330): 53 | 32, 8, 32 | 1000, 512, 512 |
| every other | 16, 4, 16, or `sBgCheckSceneSubdiv`'s (0x65C3EC) | 1000, 600, 600, or `sBgCheckSceneDyna`'s (0x65C332) |

- `sBgCheckSceneSubdiv`: scene 45 36, 1, 36; scenes 55 and 56 40, 1, 40; each with a list
  length of -1 (none of its own). `sBgCheckSceneDyna`: scene 70 1000, 600, 512.
- The node list gets what the rest leaves:
  `(0x40000 - cells * 6 - triangles - nodes * 4 - triangles' * 20 - vertices' * 6 - 0x1600) / 4`,
  the primed counts the moving collision's: 57692 less a quarter of the scene's triangles
  with the usual grid. `BgCheck_InitializeStaticLookup` (0x2B8C64) fills it as OoT3D's does
  (cells at least 150 long, grown by 50), and `StaticLookup_AddPolyToSSList` (0x43A950) takes
  a node without looking at the length, so a scene that needs more writes past its list.
- The scene table `gSceneTable` (0x69B340) has 117 entries of 0x70 bytes, the scene file's
  path at +0x08 and its archive's at +0x3C; the index is the scene id (45 `z2_00keikoku`,
  111 `z2_clocktower`).
- These addresses are the 1.0 layout's. In the USA Rev 1 ROM the routine is at 0x29B5D4 and
  the command at 0x48AD28; the tables are at the same addresses.
- By the count of triangle and cell pairs that touch, every scene of the ROM fits: the
  fullest is `z2_hakugin`, 28971 of 55695.

Corner flags: bit 0x4000 of the first corner (the value 2 in its top three bits) lets actors
through the triangle, as the N64 games' `COLPOLY_IGNORE_ENTITY`. Shown in game: 12 upright
triangles 10 units high across the Milk Bar's stairs stop Link into a hop three steps at a time
without it; with it he runs up them and still lands on the treads between (z3d-mods run
mm-st11-mb0). The ROM sets that value alone on 119 triangles (65 walls, 29 floors, 25
ceilings). The first corner's other values are 1 (14066 triangles, mostly walls), 4, 5, 6, 7 and
3, and the second corner's 4, 1, 2 and 3; none of those is tested.

## Stairs
Ramps drawn with a stair texture, all sloped quads (15 to 45 degrees), none modelled as steps:
`clsouth_step_01` (z2_clocktower 0), `cleast_step_01` (z2_town 0), `clwest_step_01` (z2_ichiba 0),
`clnorth_en_step` (z2_backtown 0), `mil_step_01` (z2_milk_bar 0), `org_step_01` (z2_musichouse 0),
`dkh_step_01`, `dkh_step_suna_0` (z2_danpei 5, 6, 8), `hak_r02_step_01` (z2_hakashita 2),
`kindan2_kaidan` (z2_kindan2 1; `kindan2_kaidanw` is its side walls), `Z2mitu_step_00`,
`Z2mitu_step_01` (z2_miturin 3, 10), `om_step_01` (z2_omoya 1), `tenmon_step_01`, `tenmon_step_02`
(z2_tenmon_dai 0, 1), `yado_step_01` (z2_yadoya 0).

The collision under them is coarser than the drawn ramp in most scenes: in `z2_kindan2` two
triangles cover the flight and reach 14 units past the drawn ramp's side; in `z2_yadoya` no
sloped collision triangle stays within 30 units of the drawn flight. Only `z2_danpei`,
`z2_miturin` and `z2_tenmon_dai` have collision triangles that lie on the drawn ramps.

### How a room comes in (Room_Request, 0x1F5330)
`Play_Init` (0x12A7D4) only queues six steps, which run over the next frames and wait for file jobs: the scene's `_info.zsi` and `_info.gar` are
asked for first, and the fifth step asks for the spawn's room and sleeps until it is in. In play a door asks for the next room the same way:
`Room_Request` moves the room in play (`PlayState` +0xC260) to the previous one's place (+0xC2C4), makes a file job for the room's path
(0x34 bytes each, the scene's list at +0xC4D4) and returns; `Room_FinishRequest` (0x1F1318), each update, runs the file's commands once the job is done.
Until the change is finished (0x227D64) both rooms are drawn.
- A file job is `FileJob_Create` (path copied), a key at +0xC, `FileJobs_Submit`; done at +0x18, the file at +0x14, a negative +8 for none.
- The mesh command (0x50C808) gives each model to `Room_AddModel` (0x4DD3F0): a `CmbModel` is made from the CMB, `ModelScene_Add` puts it
  in the picture and the entry's centre is the translation at +0x24, +0x34 and +0x44 of what that returns.
- That alone shows nothing: `Play_Draw` calls `Room_Draw` (0x177DE4) for the room in play and the last one each frame, and two more
  loops light both. A model put into the last room's place in a scene of one room is drawn and freed by the game (seen in Clock Town, 1.1).
- A room taken out keeps its models and file for two more updates (the lists at +0xC344 on) before they are freed; `Play_Destroy` frees them at once.
- `Play_Destroy` (0x14C83C) deletes a room's job still running with `FileJob_Delete`.

### A scene put in play beside another
What a scene's start leaves in `PlayState`, and how each part can be changed while play goes on (used for Clock Town's sections):
- Its commands are run by `gSceneCommandHandlers` (0x692758), which make a command's offset an address once and mark the command, so a file's can be run
  again. Spawns (00) add Link and the kept objects and 03 makes the ground; the others only set pointers and bytes. 1C asks for the map's pictures by a job
  while `PLAY_STARTING` is raised, and reads them at once otherwise.
- The ground (`BgCheck_Allocate`) needs of `PlayState` only the scene's number and the arena at +0x114, so it can be made for a scene not in play.
  Everything about it is in the 0x1600 bytes at +0xAB0 and the memory they point to.
- `Play_SaveSceneFlags` (0x18EC98) keeps the scene's flags; `Actor_InitContext` (0x14CBF8) reads them back.
- Not every file has every command, and the start empties what may be left out: the doors' count (`PLAY_DOOR_COUNT`; North Clock Town has none), the
  cutscenes' (`PLAY_CUTSCENE_COUNT`; the Laundry Pool has none), and the marks at `PLAY_ONLY_ONES`.
- The actor update starts the whole of `PLAY_ACTOR_LIST` at once, and skips who was there in `ACTOR_CTX_HALF_DAY` already. To start the list in parts,
  0 goes there with each.
- `Actor_RemoveOutsideRooms` (0x23EAF0) ends everyone whose room is neither of the two in play; who has no room (-1) stays.
- A room's object list (0B, 0x50E4CC) keeps what both lists begin with, in order, and loads all after the first that differs.

