# Camera: the player's camera and the C-stick

Addresses are the USA 1.0 layout (Project Restoration's output).

## Where it lives

- `PlayState.mainCamera` (play + 0x408) is the player's camera, a `Camera` of 0x198 bytes.
- `Camera.at` (+0x50) is the point looked at, `Camera.eye` (+0x5C) the eye after collision,
  `Camera.eyeNext` (+0x74) the eye before it.
- `Camera.yawRate` and `pitchRate` (+0x14, +0x16) hold the C-stick's eased turn in
  `Camera_Follow`.
- `Camera.inputDir` (+0x148) is the direction the stick is read against and `camDir` (+0x14E) the
  camera's own, each pitch, yaw and roll in the N64 order; +0x158 holds the mode.

## Which camera runs

- Standing or walking with the C-stick neutral, the player's camera runs the default follow
  function at 0x447FE8.
- `Input_CStickNeutral` (0x2185C8) takes play + 0x28 and tests the two floats at its +0x58 and
  +0x5C. When it returns false, the player's camera switches to mode 0x1F, whose function is
  `Camera_Follow` (0x46FAD4).
- `Camera_Follow` reads the floats at play + 0x80 and + 0x84 as the stick's turn. Read from the
  disassembly only; not checked live.

## The mode the player asks for

`Player_Update` (0x204640), at 0x206BE4 to 0x206FD4, picks the main camera's mode each tick:
- the free camera (`CAM_MODE_FREE`, 31) once the C-stick leaves neutral, and from then on while the
  mode is 31 and the Free Camera is on (0x1EE46C);
- a state's own mode is only the fallback for that, but some states also store theirs over it, and
  there the stick does nothing: targeting (7, 9, 14), an aimed item (4, 10, 19), and Deku Link on a
  Deku Flower (flags3 0x100, mode 15, the store at 0x206D7C). In setting 50 mode 15 runs camera
  function 7 (0x4928F8). Read in a saved state on a flower ledge: flags3 0x100, mode 15.

## How Camera_Follow places the eye

- Each update it measures eyeNext from at with `OLib_Vec3fDiffToVecGeo` (0x1BF070), adds the
  stick's turn, and writes eyeNext back with `OLib_AddVecGeoToVec3f` (0x1B049C). It then derives
  eye from eyeNext through its own distance limits and collision.
- eye is eased, not set: `Camera_CheckCollision` (0x2BE010: camera, at, the point in and out, 0, the
  radius in s0) stops eyeNext at a wall, then `Camera_LerpVec3f` (0x26ED40: target, current, the
  share in x and z in s0, in y in s1, the least step in s2) moves eye `eyeRate` (+0x10) of the way
  there, half that in y. `eyeRate` is 0.2 in the first update after another camera function ran and
  goes 0.2 of the way to 0.5 after each. So a turn put into eyeNext alone shows a fifth to a half
  each tick, and goes on after the stick or the mouse stops (z3d issue 0073).
- eyeNext's pitch is kept between -5461 and 6371 binary angles, and between -10922 and 14563 while
  one of the player's flags1 bits tested at 0x46FDD4 is set.
- `VecGeo` is { float r; s16 pitch; s16 yaw }. Pitch is the elevation, so positive puts the eye
  above at.
- So a turn written into eyeNext around at before `Camera_Follow` runs is kept, and the camera
  limits and collides it like a stick turn. Lowering yaw turns the view right, the same way as
  the C-stick's right.

## Checking it

z3d-mods' mouse camera (`patch/mm3d/mouse_camera.cpp`) does this. At South Clock Town's owl
statue the patch makes `Input_CStickNeutral` read as not neutral while a turn is pending, then
turns eyeNext at the start of `Camera_Follow`. Runs `mm-q-mouse7` and `mm-q-mouse8` measured
this. A turn of 3641 binary angles right moved the direction at +0x148 by -3626 in yaw, and
the same turn back moved it by +3642. A turn of 1820 up moved its pitch by +1789.

## The view

- `PlayState.view` (+0x1F8) is the N64 game's `View` as far as it is read: `fovy` +0x18 (45.17 in
  South Clock Town), `zNear` +0x1C (5), `zFar` +0x20 (20000), `scale` +0x24 (1), `eye` +0x28,
  `at` +0x34, `up` +0x40.
- The camera's update ends at 0x181BD0: it writes `view.scale` and `view.fovy`, then calls
  `View_LookAt` (0x184618, OoT3D's 0x2D77DC with the N64 offsets) on `camera->play->view` with
  the eye, at and up it made. Write watches on the view's eye and up stop only there.
- Standing in South Clock Town the view's eye is the main camera's `eye`, and its at the
  camera's `at` within 0.02.
- `PlayState.cameraPtrs` (+0xA68) holds the main camera (play + 0x408) first;
  `PlayState.activeCamera` (+0xA78) is the index the view follows: 0 in play, 1 during South
  Clock Town's arrival cutscene with a second camera in `cameraPtrs[1]` (run mm-cs-cams).
- `PlayState.frames` (+0x138) counts the game state's ticks (0x10676C, from the game thread's
  loop); a warp starts it from 0 again (run mm-frames-warp: 0x20E in the old scene, 0x41 three
  seconds into the new one).

## The door camera

- `Camera_Update` (0x180CC4) runs the function `sCameraSettings[setting].cameraModes[mode]
  .funcIdx` names in `sCameraFunctions` (0x667D38): `Camera.setting` (+0x156) and `Camera.mode`
  (+0x158) index the settings (0x667894, 12 bytes each, the modes at +8) and the modes (8 bytes,
  the function index first).
- A door within a scene switches the camera to setting 0x8, mode 0, whose function is 70,
  `Camera_Special9` (0x470818), the N64 game's door camera. Its step is `Camera.animState`
  (+0x172): 0, 10 or 20 starts it; 1 counts the door's timer down; when that runs out it becomes
  2 in the same update that puts the eye beyond the door (`CAM_SPEC9_ANIM_FAR_SIDE`); 3 to 5 then
  swing the eye back behind Link.
- Woodfall Temple's first door (state `mayor` in z3d-mods: Link put at 0,-1185,745, within 50 of
  the door at z 720, then A; run wf-door-4): `animState` held 1 for 15 ticks, and in tick 285 it
  became 2 and the eye went from z 974 to 569, through the door; from tick 299 the eye moved on
  by 20 to 60 a tick. Link walked against the door stops at 50.6 from it, and the door's prompt
  wants him nearer, so walking alone does not open it.

## Held scenes (z3d-mods' scene skip)
- `Player_Update` reads no input while `csCtx.state`, `PLAYER_CS_ACTION` (+0x92C),
  `PLAYER_STATE_FLAGS_1 & 0x20000080` or the byte at +0x11DB8 & 0x80 (0x204A04-0x204A2C).
- `Play_Draw` updates the active camera once more (0x15F5A8): while `PlayState.viewUpdateCamera`
  (+0x404) is set and the byte `gPlayDrawCameraHold` (0x68D540) is 0 it calls `Camera_Update`,
  `View_Apply` (0x16FCE0) on `PlayState.view` and clears the byte, as OoT3D's `Gameplay_Draw`.
- South Clock Town's chest (0x0006 params 0x5080 at (426, 220, 566), a red rupee, run
  `p-mchest-watch`): A to the item's text about 200 ticks, `PLAYER_STATE_FLAGS_1` 0x20000C00 from
  the tick A is pressed.

## The cutscene manager (the item-get camera)
- `Play_Main` (0x14F698) runs `Play_Update` (0x15F644), `Play_Draw` (0x15EB34), then
  `CutsceneManager_Update` (0x15DD1C, at 0x14F814) and `CutsceneManager_ClearWaiting`
  (0x15EA10, the waiting list's 16 bytes at 0x79BBA8), the N64 game's order. The manager's state
  is at 0x687C14 (`csId` first).
- An actor's camera scene is queued in `Play_Update` and starts only after `CutsceneManager_Update`
  has picked it: `CutsceneManager_Start` (0x203360) copies the main camera into a sub-camera
  (memcpy of 0x198 at 0x203508), gives it the scene's setting and makes it the active one
  (`PlayState.activeCamera` written at 0x203534).
- A chest's item get is one: two ticks after Link starts his turn from the chest, camera 1 becomes
  active with setting 18 (the N64 game's `CAM_SET_ITEM0`). The player then steps
  `shape.rot.y` by 4000 toward `Camera.camDir.y` (+0x150) + 0x8000 of the active camera
  (0x21D050-0x21D074, `Camera_GetCamDirYaw` 0x22E178), so he turns to face the item camera.
- Ticks run without `Play_Main`'s steps after the update (z3d-mods' scene skip before the fix)
  never start the item camera: Link turns to face the main camera, which stands behind him, and
  the item camera started after them swings round to Link's back. Run with
  `CutsceneManager_Update` and `CutsceneManager_ClearWaiting` after each tick, the skipped chest
  ends with the camera and Link's yaw of watching to the 0.1 (run `sk-chest3`: eye
  (451.4, 284.7, 514.0), `shape.rot.y` 24803 in both).
- `Play_Main` clears the two words at 0x687C2C first (0x15EA5C); `Play_Draw` sets the second to 1
  (0x15ECC0), so `Play_Update` always sees 0 there.

## Loads inside the scene skip
- `PlayState.objectCtx` (+0x9438) is the N64 game's `ObjectContext`: `num` first, then 0xAC-byte
  entries from +4 whose s16 id is negative while the object's file loads. `Object_UpdateEntries`
  (0x175A00, called from `Play_Update` at 0x15F87C) makes the id positive once the read job's done
  byte (+0x18, read at 0x1CDD0C) is set; `Object_IsLoaded` (0x1DF9A8) tests the sign.
  `Object_AllLoaded` (0x177B9C) counts only entries whose object has a flag (table byte +0x2F bit 0):
  it passes over a transformation's form.
- The read finishes only while the game thread sleeps: `Play_Main`'s wait for the scene's objects
  (0x14F6C8-0x14F77C) loops `Object_UpdateEntries` and `svcSleepThread(0)` (0x10FE54 is the game's
  `svcSleepThread`).
- A mask transformation (Deku Mask from a button, South Clock Town): the player's action 0x1EB27C
  fades out, then sets the player's pending init to 0x1F19E0, which asks for the form's object (340,
  Deku Link) and re-inits the player once `Object_IsLoaded`; watched, that takes 5 ticks. Ticks run
  back to back without sleeping never see the object loaded: the scene skip ran its 600 ticks there
  (run `sk-maskwhy`). Sleeping 1 ms between ticks while any entry is loading, the skip ends with
  Deku Link free (run `sk-mmask2`).
- Ikana Castle's floor switch at (-543, 388, -1521) (warp 0x3400): the look at the hole it opens
  (camera 1, the player's csAction 7) runs as ticks, then a scripted cutscene (the light on the
  pillar, `csCtx.state` 1 to 3) starts about 77 ticks in; the scene skip stops there.
- The Ocarina's view is a scene Link's own action starts: its id is the signed byte at the player's
  +0x11DCE (`PLAYER_CS_ID`), and `CutsceneManager_Stop` (0x20EA14, takes the id) ends it. The game's
  camera then follows Link again while he goes on playing (watched on 1.1).
