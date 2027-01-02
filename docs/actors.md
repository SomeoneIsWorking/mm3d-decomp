# Actors

USA 1.0 layout. Structures are in `include/z3D.h`.

- The actor context is `PlayState.actorCtx` (+0x20B0). Its twelve category lists start at +0x10,
  12 bytes each: a count, then the first actor. `Actor.next` (+0x134) links a list.
  `Actor_UpdateAll` (0x174640) walks them as `*(ctx + 0x14 + category * 0xC)` and follows +0x134.
- The player is the first actor of category 2: `Actor_UpdateAll` reads it from `PlayState` +0x20DC
  before the walk. Its `id` is 0 and `category` 2.
- `Actor.home` is at +0x08 and `Actor.world` at +0x24 (OoT3D's is +0x28). `Actor_UpdateAll` copies
  `world.pos` to `prevPos` (+0x10C) before each actor's update, then stores the XZ distance to the
  player's `world.pos` at +0x9C and the height difference at +0xA0.
- Seen in memory in South Clock Town (entrance 0xD800): home and world both (-281, 0, -700) on
  arrival; scale 0.01 at +0x58, gravity -1 at +0x74, terminal velocity -24 at +0x78.
- Writing a position into `home.pos`, `world.pos` and `prevPos` together moves the player: written
  200 above the ground, he reads 185.3 twelve frames later and lands.
- `Actor.textId` (+0x11A, u16) is the message A opens when the actor is checked or spoken to, with
  the N64 game's ids: South Clock Town's owl statue (actor id 0x1B2, category 7) holds 0xC01, its
  save prompt. Written to 0x22 before the check, the statue shows "You got the Hero's Bow!".

## The view
`PlayState` +0x220 is the eye the frame is drawn from and +0x22C the point it looks at, three
floats each. Seen in the Astral Observatory (entrance 0x4C10): with Link at (-6, -129, 103) the
look-at is (-6, -97.2, 103), 31.8 above his feet, and the eye (-6, -80, 166.3) behind him; both
follow him as he walks. The same two vectors are also at +0x458/+0x464 and +0x920/+0x92C (camera
structures, not laid out yet). The circle pad moves Link relative to this view: up is away from
the eye.

The ocarina's camera faces Link from the front, and the view picks up from there once he puts
it away: in South Clock Town with Link at (-277, 100, -1630) facing -z the eye is 154 behind him
before, at (-261, 110, -1673) while he plays, and then eases out along that line to
(-229, 114, -1756), 126 in front of him, where it stays until he walks; then it swings behind.
Link's position and yaw do not change. Seen with Project Restoration alone and with our patch
on it; the vanilla 1.1 code was not run (our addresses are for Project Restoration's bake).

## The model's place in the draw
`Actor.shape.rot` (+0xC0, three s16) is the model's rotation: the player's yaw there follows
`world.rot`'s (-16117 against -16118 standing in South Clock Town). The draw places each actor's
model by `world.pos` and `shape.rot` as they stand when it runs: a replay of the draw with both
written between two ticks draws Link turned between them (z3d-mods run mm-act-on, crops
`on-vs-off-link-36-47.png`). The function is
`Actor_Draw` (0x1829A4): it adds `shape.yOffset` (+0xC8) times `scale.y` to the height, as OoT3D's.

## The player's drawn height
Two floats in the model's units say how far the player is drawn from where he stands: +0x11E18 (N64's
`unk_ABC`) for his model alone, and +0x11E1C (`unk_AC0`), which `Actor_GetWorldPosShapeRot` (0x1883A4)
adds times `scale.y` to the place `Camera_Update` takes from him too. `Player_Update` ends (0x20794C) by
setting `shape.yOffset` to their sum.

The second eases him over steps in the floor. His collision step (0x1ED164) takes each tick's change of
`world.pos.y` from it, within 1000 either way, so he is drawn where he was; the next `Player_Update`
starts (+0xBC) by stepping it back to 0 with `Math_StepToF`, by his speed times 100 to 900 and at least
300. The end of the update clears it unless he stands on the scene's own ground (`bgCheckFlags` has 0x1
and not 0x2, `floorBgId` is 0x32). Running at 5.5 over steps 8 high, one each third tick, he is drawn
rising 0, 3.7 and 3.7, and 0.7 with the next. `Player_Update` updates Kafei too, who has his own two.

## Fading
`Actor_Draw` (0x1829A4) draws an actor see-through while bit 3 of its draw flags (`ACTOR_DRAW_FLAGS`, +0x20) is set and its
count (`ACTOR_FADE`) is under its length (`ACTOR_FADE_LENGTH`, 0 for 10): in the actor's draw state (`ACTOR_DRAW_STATE`) it puts
count / length as the alpha of colour 3 (0x1E4C9C, 0x1E4F64), turns blending on for all its materials (+6, 0x1B670C) and +0x4F6
off (0x1B6740), and its shadow gets the same alpha. At the full length it turns blending off again. Flag 0x20 of `Actor.flags`
draws it whole whatever the count.

Turning blending on leaves each material its own factors: `MaterialDraw_Apply` (0x5E35CC) and `MaterialQueue_Apply` (0x5EA0E0)
only write 1 over the material's own "on" (`MATERIAL_BLEND_ON`) for the call of 0x167AB8 and put it back. So an actor fades only
where its materials multiply colour 3 in and blend by their alpha, which those of people do; those of a shop's door and the
carnival's balloon do not, and stay whole.

`Actor_DrawAll` (0x1751F0) keeps the count: one more each draw after an actor came into view, one less while it goes out, whole
at once for one in view before unless `ACTOR_FADE_HELD` is set. Read from the code.

## Skeletons
`SkelAnime_DrawOpa` (0x1FEB14, 315 call sites) is OoT3D's: it queues the skeleton's model in a
deferred list through 0x20AB34, called at +0x48 (`SKELANIME_DRAW_OPA_QUEUE_CALL`) with the
`SkelAnime` in r1, its model matrix in r2 and the limb callbacks after. 0x20AB34 has one other
caller, `SkelAnime_DrawOpaEx` (0x3780B0, its call at +0x40), which passes one stack word from its
own caller where `SkelAnime_DrawOpa` passes 0 (one call site, 0x394CD4, with an actor's
`SkelAnime` at +0x1F8). 0x20AB34 reads the model at `SkelAnime` +0x34 (OoT3D's +0x28).

The player's `SkelAnime` is at player + 0x334: `Player_Draw` (0x1F9038) reaches
`SkelAnime_DrawOpa` through 0x201074 with player + 0x334 and the model matrix at player + 0x14C.
In South Clock Town it holds the model at +0x34, the limb count 0x1A at +0x7C, the joint table at
+0x80 (player + 0xE18) and a second table at +0x84. The joint table's entries are 0x34 bytes, a 3x4
matrix relative to the parent limb first, as OoT3D's `SkelJoint`.

The pose is set in the update and read in the draw: in a tick, `Player_Update` (0x1F9E80) writes
the second table (0x1FD3EC, reached from the `SkelAnime` method 0x22D5A8) and 0x23F0FC copies one
table into the other, limb by limb up to the limb count, all before `Player_Draw`. The model's
deferred draw (0x5EDC40) walks the limbs: the player's limb controller (vtable 0x63A798, at
`SkelAnime` +0x2C; +0x4 the actor, +0x10 the override callback) copies each limb's matrix from
the actor's joint table (0x5BF8FC, `player + 0x3B4`, the `SkelAnime`'s +0x80), runs the override,
and 0x5EB6A8 multiplies it onto the parent's. A replay of the draw with the joint table written
between two ticks draws the pose between them (z3d-mods run mm-skel-on).

## The target arrow
The spinning green arrow over South Clock Town's owl statue is the Z-target arrow, not an actor
of its own: `Target_Draw` (0x18F488, the N64 game's) draws it from `func_001707CC` (+0x50) with
`actorCtx` +0x120 (`PlayState` +0x21D0) and the play state. It builds the arrow's matrix in the
draw: a turn about Y of `gameplayFrames` (`PlayState` +0xC4BC, one a tick) times 3000 binary
angles (0x177 * 8 at 0x18FC80), then writes it into each of its two models (+0xAC, +0xB0) and
queues them (0x20AAA8). Moving the owl statue moves it; nothing in the statue's actor or models
steps, and holding the vblank counters only changes it by stalling ticks (z3d-mods runs
mm-rupee-*, mm-rupee-mtx: write watches on the arrow model's matrix stop at 0x18FD0C).
The angle, `(gameplayFrames * 0x177 << 3) & 0xFFFF` in r0, is made a float and scaled by the
unit in s1 (2 pi / 65536) for `Matrix_RotateY` (0x226330), called at +0x828
(`TARGET_DRAW_ARROW_TURN_CALL`).

## Bosses
Read from the disassembly beside the N64 game's own source; the health and the timers were not watched
live unless a line says so. The offsets are in `include/z3D.h`.

- Odolwa: `Boss01_Init` (0x34902C), health 15. `Boss01_Guard` (0x2A4748) is his guard: it lasts as long as he is
  attacked, and a hit is taken on the shield while +0x35B is not 0.
- Goht: `BossHakugin_Init` (0x44EE70), health 20.
- Gyorg: `Boss03_Init` (0x34B9B0), health 18, and `Boss03_Update` (0x292360). `Boss03_Intro` (0x25436C),
  `Boss03_SecondPhaseScene` (0x276D60), `Boss03_MineScene` (0x2A8E60) and `Boss03_Death` (0x539428) are his scenes,
  `Boss03_StunnedAtSurface` (0x2802C8) his stun, `Boss03_LeapBack` (0x553328) the leap from the platform,
  `Boss03_PlayerSwallowed` (0x557900) and `Boss03_StartRoaming` (0x309EDC) what they are called.
  `Boss03_CheckHits` (0x2A04B8) also runs in the stun's scene, so a hit there changes his action with the
  scene's camera still up; `Boss03_EndCamera` (0x46F40C) takes it down.
- Twinmold: three `Boss_02` actors, Red, Blue and the battle's handler. `Boss02_WaitObjects` (0x34B050) waits
  for the object of its slot, which was looked up once at the init; `Boss02_IntroScene` (0x263410) is the
  handler's and waits in its first state for Link to land; `Boss02_Step` (0x28AC0C) counts the hits to a stun
  at +0x9100 and starts them again whenever the worm burrows. `gBoss02Values` + 0x120 is the most
  one stun takes.
- The eyeballs this game gave Odolwa, Goht and Gyorg are meshes of their own models, `BOSS*_MESH_*`.
  `Model_HideMesh` (0x21AC24) and `Model_ShowMesh` (0x21AC14) take the model of the actor's `SkelAnime` and a mesh's id.

## Other actors read
- `EnBombers_PickHint` (0x30A10C) gives a Bomber something to tell, and with it `EnBombers_Idle` (0x56DD04) makes him
  run up to Link.
- `HintStone_Update` (0x49DAD0) and `HintStone_Idle` (0x58CF5C): a Sheikah stone with news shines and calls.
- `EnArrow_HitWater` (0x3185A8) makes an ice floe only in some scenes. `EnSeaIcepoint_Draw` (0x4E5E4C) draws the
  sparkles where an arrow may.
- `BgF40Block_Update` (0x495278): Stone Tower's blocks go out at 20 units a tick and back at 40.
- `ObjWarpstone_ClosedIdle` (0x58D8D4) opens an owl statue only through its prompt;
  `ObjWarpstone_BeginOpening` (0x30E86C) is what both ways would end in.
- `ObjRaillift_WaitForPlayer` (0x3113C8) holds the Deku Flower platforms until Link stands on them;
  `ObjRaillift_Move` (0x58F1F4) is the N64 game's only action.
- `EnBsb_Chase` (0x304F0C): Captain Keeta walks at 7/3 where the N64 game has 3.5.
- `EnDoor_Idle` (0x589BC0) does nothing in the Swordsman's School (scene 0x54) while `weekEventReg[82]` has bit 3,
  which a training sets, so Link cannot leave during one.

## Link
- `Player_SetAction` (0x1D30F8) takes the play state, Link, the new action and its flags. It turns the sword's
  state off when it takes him out of `Player_ActionShield` (0x21BC50); the N64 game does not.
- `Player_NockArrow` (0x226C00) puts an arrow on the string by his held item's action (9 plain, 10 fire,
  11 ice, 12 light). For the last three it takes magic, and does nothing while magic is being taken.
- `Player_ActionElegy` (0x1E9FB8) counts to 15, makes the statue, and stands until 135 or a button.
- `Player_ActionGoronRoll` (0x1F7708), `Player_ActionFastSwim` (0x1FF918), `Player_TryFastSwim` (0x220EA0) and
  `Player_AutoJump` (0x1F3DD4) are what their N64 names say. `Player_StepGetItem` (0x231038) plays the fanfare of the
  item he holds up.
- A transformation mask (South Clock Town, 1.1, watched: 398 frames, 6.6 s). The item sets `SaveData.playerForm`, stops him and
  gives him `Player_ActionFormChange` (0x1EB27C), whose animation and sounds are `Player_StepFormChange` (0x1EB078) and which starts the scene's camera, puts the mask on and changes the light. Past 83 steps for
  Link, 55 for another form, or from the 7th on A, B, X or Y for a form seen before, it fills the screen (`REG_FILL_SCREEN`); with the
  fill whole it hands his update to `Player_UpdateFormChange` (0x1F19E0) and takes his draw away. That one waits three calls, frees the old
  form's object, asks for the new one's, and once it is read has him start anew (`Player_Init`), in `Player_ActionFormChangeEnd` (0x1EC38C), which
  takes the fill away and ends the scene as its animation ends, or after 15 steps on a push of the stick.

## Day and night
One actor of a scene watches for 6:00 and 18:00: N64's En_Test4, id 0xF5 (its profile's table of the two
times is just after it). `EnTest4_Init` (0x3A8DD8) keeps the ids of its two scenes for the cutscene
manager at play + 0xCD58: nightfall's, its own `Actor.csId`, and dawn's, the one chained to that; both
are -1 where `csId` is. Its step (0x58AE88) compares the clock with the line for what comes next (+0x1F8:
0 night, 1 day to come as the init sets them) and, once over it:

- at 18:00 with a scene, starts that (0x317E30, then 0x3858D0 until the scene's length, at least
  90 ticks, is over);
- at 6:00 with a scene, makes the scene start again, whose actor then plays dawn's;
- without one (or with `actorCtx.flags` 0x2), turns the day, the sky and the people over where he stands,
  and sounds the bell. So do the scenes that were made without them;
- at 6:00 of the last day, the moon falls, whichever it is.
