# Touch screen UI

The touch screen shows one screen object at a time. `gUiScreens` (0x656B00) holds seventeen pointers
to them, set once the game has made its UI, and `gUiScreenContext.activeScreen` (0x72F5BC + 8)
points at the one that is up.

| Index | Screen | Checked |
|---|---|---|
| 0 | Black: the touch screen is blank | live: the opening narration (`legend.jdb`) |
| 1 | Main: hearts, rupees, View, Gear, the item buttons, Masks/Map/Items tabs | live: South Clock Town, in play and during a cutscene |
| 2 | Bombers' Notebook ("Event Notes"): the list is on the top screen, the entry and its Return and Schedule buttons on the touch screen | live: Start with the notebook owned |
| 3 | Gear | live: a touch on Gear |
| 4 | Items | live: Select in South Clock Town |
| 5 | Map: the map itself is on the top screen | live: a touch on Map |
| 6 | Masks | live: a touch on Masks |
| 7 | Ocarina: "Play your instrument" | live: a touch on the ocarina button |
| 8 | Options (`gOptionsUiScreen`) | static |
| 9 to 11 | an item, a mask or the pictograph chosen for the person talked to | "Choosing for a person" |
| 12, 13 | file select, the title | static: their objects |
| 14 | the hour the Song of Double Time skips to | "Choosing the hour" |
| 15 | `Joker.Main.Play.SubMenu.ReturnToStart` (0x6F7FF0): twenty item icons and the rupees counted down, no input read in its update (0x5BF690) | static |
| 16 | 0x6F8154, its draw black over queue 2 (0x5BE23C) | static, unidentified |

Outside play `activeScreen` points at screens that are not in the table: `gTitleUiScreen`
(0x6F7FB4, vtable 0x63A330) from the opening through PRESS START, and `gFileSelectUiScreen`
(0x6F79D4, vtable 0x63A550) at file select, its list of files and Return on the touch screen under
the top screen's "Select File" bar (z3d-mods run mmprobe). `gTitleUiScreen` is up through the whole
opening, before PRESS START shows: the word at +0x1F0 steps 4, 9, 0, 2, 0xE, 7, 0 through it
(z3d-mods run tstate) and is 0 both with PRESS START up and without it, so it is not the prompt's
state. Project Restoration (GPL,
evidence only) names the table's order Black, Main, Schedule, Gear, Items, Map, Masks, Ocarina, and
the word after `activeScreen` the screen being changed to.

## The screen step

`Game_Loop` (0x104470, the game thread's loop) fills the pad (0x107254, at 0x104D74), then, while
its system's byte at +0x13C is 2, steps `gUiScreenContext` (from 0x104DCC): with `nextScreen` set
and the context's bytes at +0x10 and +0x11 both set, it runs the active screen's leave (vtable
+0x30), makes `nextScreen` active, runs its enter (+0x1C) and clears `nextScreen`; then it runs the
active screen's update (+0x20, the load of `activeScreen` at +0x9C8). The game state's main runs
after it, so a screen reads this frame's buttons before `Play_Update` does, and a screen change a
screen asks for is made at the next frame's step. A watch on `nextScreen` and play's
`buttonsPressed` showed, in one frame, the pad's fill, R's swap from `ItemScreen` (0x5C1328) and
`Play_Main`'s copy back (z3d-mods run tabs2). The context's `owner` (+4) holds the running game state at +0x16C.

A next screen is first prepared (0x10FC94, each frame before that step): its prepare (+0x10) runs
once, and the byte at +0x10 of the context is what its ready check (+0x18) returns. Items' and
Masks' prepare (`ItemScreen_Prepare`, 0x5C26E8) starts play's still background (`PauseBackground_Start`, 0x1BB320, play +
0x11010) unless Items or Masks is up already, and their check (`ItemScreen_IsReady`, 0x5C269C) waits for the halfword at
+0x186 of the block at `*0x66889C` to be 8 (`PauseBackground_IsReady`, 0x1BDF28). With Masks entered
from the Gear screen, which the game itself never does, that check never passed for Items: the
change stayed pending and the active screen took no more changes (z3d-mods runs mm-stuck and
mm-watch, a watch on the byte).

## The place name card

The card naming a place on entry is the  layout, made beside
 by 0x1357B8 into the message manager (0x1C51D0's object, 0x6B36F8 in
v1.1): the window at +0x2C, the Telop at +0x30. Its tree is , holding 
( over , the place's name, and the hidden time telop) and
 ( over , the 400 by 24 band at y 66). 
(0x161AAC) steps it with the layout's vtable +0x10 in the screen step, before the game state's main,
and  (0x17EBD8) queues it on queue 3 by falling into
 after the window. Watched entering Deku Palace (z3d-mods card-re3,
card-re4): each tick 0x1CADCC puts the plate group's animated alpha (+0xD0) back to 1, the
animation (0x1BC150) writes it, 1/16 more a tick, and the calculation (0x17A100) leaves it times its
parents' in  (+0x134); the name's group slides in by 5 pixels in its  while it
fades. The draw reads both as the calculation left them.

## Title and file select

Each screen's draw (its vtable's tenth entry) queues its layouts with `LayoutDrawManager_Draw`
(0x17EC58: manager, layout, queue, order). `TitleScreen_Draw` (0x5A81EC) queues its touch
backdrop (+0x1C) on queue 4 and PRESS START (+0x08) on 5, the latter a tail call.
`FileSelectScreen_Draw` (0x5BA0DC) queues the top screen's background (+0x28) on 0, the plate of
the file under the cursor (+0x24) and the title bar, "Select File" with the clock (+0x2C), on 2, the
touch backdrop (+0x20) on 4, and on 5 the list (+0x1C: the files, a file's Start, Copy, Erase and
Options, Return) and the prompts (+0x30: "Saving...", the yes and no windows). The list layout
(vtable 0x63C7F4) holds its groups by pointer, Return at +0x6E4; the prompts' (vtable 0x63CA00) its
window at +0x3B4 and the black that dims the touch screen behind it at +0x3F4.

Which screen a queue draws on: `Graph_DrawTopScreen` (0x110A24) draws queues 0 to 3 into the top
screen's target through `LayoutDrawManager_DrawQueue` (0x126810: manager, queue, context), 0 before
the 3D and 1 to 3 after it; `Graph_DrawFrame` draws 4 (0x106CF4) and 5 (0x106E4C). A file select
layout moved to queue 0, 1, 2 or 3 drew on the top screen and to 4 or 5 on the touch screen; 6 and 7
drew nothing there (z3d-mods runs mmmove, the queue argument rewritten live). This does not fit
docs/hud.md's minimap, whose batches show on the top screen from queue 4.

A widget's place is its `translate` (+0x3C, from its parent's origin, y down; a root's from the
screen's top left) and `scale` (+0x48), the head of the 0x50-byte block Project Restoration (GPL,
evidence only) calls the widget's position, which ends with `flags` and `activeFlags`. The game
lays a widget out again only when a field's bit is set in `flags` (`UI_WIDGET_TRANSLATE_X` and the
rest), `activeFlags` holding the same bit while the field is at its default: written alone, a
translate moved nothing; with the bits, the list moved (mmroot). Touches are hit-tested through the
same matrices: with the list moved 40 to the right, a touch at (250, 100) chose the file drawn there
(fs7).

The top screen's target is 480x400, twice the screen's 240 lines: its framebuffer register
(0x11E) reads 0x118F200, and `Graph_DrawTopScreen` sets the viewport to 480 by 400 and the scissor
to (0, 0) to (479, 399), mode 3; the touch screen's pass sets 240 by 320 (the command list read
live, mmcmd). The game writes PICA registers itself as a value and a header at
`gPicaCommandNext` (0x6A3A88, bounded by `gPicaCommandEnd`), as at 0x146F04 and in the GL state
flush at 0x10BD30; a scissor written there around a queue's draw clips it (z3d-mods fs2, fs12).

File select builds its layouts in `FileSelectScreen_Init` (0x5BA3BC, its vtable's eighth entry at
0x63A56C), finding their widgets by name with `UiLayout_FindWidget` (0x13BE78: layout, name).
`FileSelectScreen_Update` (0x5BB448) runs the page that is up; its call at +0x580 runs the Start
page's, `FileSelectScreen_UpdateStart` (0x5B821C). `page` (+0x5BC) is the page shown, 0 the files,
1 the file's Start page, 2 Copy's target list, 3 Erase's prompt; `nextPage` (+0x5BD) changes first
and `page` follows when the slide ends, about 12 frames later (mmpage). On the Start page
`startChoice` (+0x5C8) is the button under the cursor: 0 Start, 1 Copy, 2 Options, 3 Erase, set by
the pad or a touch, and the cursor animation (the player at +0x5AC, its frame the choice plus one)
lights the button's glow in `cursor_g`. Copy and Erase share one, `cursor_copy_del_g`, which the
animation moves 104 to the right for Erase, the distance between the two buttons; its x does not
follow its translate, its y and scale do (mmmove). Each button's group (`btn_start_g` and the rest)
holds its touch rect on screen in its `bb_*` panes at +0x2C (left, top, right, bottom floats),
updated as it is drawn: natively Start 46..274 by 66..110, Copy 66..150 and Erase 170..254 by
118..156, Options 94..226 by 162..200, Return 0..58 by 202..240 in the list's 320 pixels. Moving a
group by its translate and scale moved its touch area with it (z3d-mods fs14, a click on Options).
The slide to the Start page moves the file rows (`plate_x_n`, `plate_y_n`, `plate_z_n` in
`null_plate_g`) by animation from x 14 to -306, and `start_g`'s matrix from 360 to 40; a widget's
matrix (+0xE0) is the one it was last drawn with, so a hidden group's is stale.

An empty file chosen sets `naming` (+0x5D2), and the files page's update (0x5B8964) calls
`FileSelectScreen_AskName` (0x5B8EA4) every update from the end of the row's animation until it clears it. That
fills a `SwkbdState` (two buttons, 8 letters, the hint a message), starts the console's keyboard and waits for it at one
call (+0x16C), the game standing still meanwhile. With `SWKBD_RESULT_OK` it copies the letters into the file at
+0x128, dates it and slides to the page that writes it; any other result brings the row back. Read, and run with the call
answered in its place.

File select's Options screen is `gOptionsUiScreen` (0x6F7348, vtable 0x63A11C), built by
`OptionsScreen_Init` (0x5A3614, the vtable's eighth entry). `OptionsScreen_Draw` (0x5A31BC) queues
the top screen's background (+0x1C) on 0, the title bar, "Options" with the clock (+0x20), on 2
(its call at +0x140), the touch backdrop (+0x14) on 4, and on 5 the list (+0x10, its call at +0xA8:
the option plates on two pages of four, their Page 1 and Page 2 tabs, Return) and the cursor
(+0x18, its call at +0x100: the frame on the plate chosen). The hint for the plate chosen is
written into play's message box on the top screen. `choice` (+0x0A) is the plate chosen, 0 to 7
across both pages, and the cursor's root is put at `cursorPlaces[choice]` (+0x14C, a Vec3f each,
the plates' places filled by the build) by the function at 0x5A1E2C, so moving the places moves
the cursor with the plates. The list's widgets: the pages `page1_g` and `page2_g` and the tabs
`btn_page1_g` and `btn_page2_g` under `all`, beside `null_g`; Return is `btn_return_l`, a widget
with its own layout (+0x20) whose root carries it. The page change slides the pages by 320 and
swaps the tab rows between y 0 and 40 by animation, so those fields ignore writes; scaling `all`
and each of its children back by the inverse stretches the slide and keeps the parts' size
(z3d-mods opt5, opt6). Page 1 holds L-Targeting, Circle Pad Pro, Free Camera and Calibrate Circle
Pad Pro; page 2 First-Person Camera, Motion Controls, Swimming Controls and Adjust Volume.

### Options

The options live in `gCommonData`, so in the loaded file and its save: `targetHold` (+0x351F),
`motionOff` (+0x3520), `circlePadPro` (+0x3521), `firstPersonInvert` (+0x3524), `swimInvert`
(+0x352C), `freeCameraInvert` (+0x352D) and `volume` (+0x352E). The camera options step Normal,
Invert Y-Axis, Invert X-Axis, Invert Both (`CAMERA_INVERT_*`), the volume Lower, Normal, Higher;
Circle Pad Pro at Don't Use greys out Free Camera and Calibrate. `CommonData_Init` (0x15CAA4)
clears the whole of `gCommonData` for a new file, and the file's defaults that follow set
`circlePadPro` and `volume` to 1, so a new file starts on Switch, Use and Normal throughout.

File select keeps each file's data apart and copies the chosen one into `gCommonData` with
`CommonData_Copy` (0x5A4874: to, from) when Options is picked on its Start page (0x5BB8D0), after
`FileSelectScreen_Update` writes the Options screen into `gUiScreenContext.nextScreen` and marks it
as entered from there (+0x1AC). File select leaves its Start page as it writes it: with the write
skipped, the buttons slid off and the page took no more input (z3d-mods hold3). `OptionsScreen_Init` reads the seven
options into its working copies (+0x13C, `OPTIONS_SCREEN_VALUES`); a left or right on a plate
steps its copy with the hint for the new choice. `OptionsScreen_Update` (0x5A3D60, the vtable's
ninth entry) runs the screen by its state (+0x08); B or Return plays the way out and, once its
animation ends, runs `OptionsScreen_Commit` (0x5A34D0: screen, context), which writes the copies
back into `gCommonData`, applies the volume through `Audio_SetVolumeSetting` (0x14ECCC: 0 to 2,
clamped), asks file select to write the file (its +0x5D1) and writes file select
(`gUiScreens[12]`) into `nextScreen` while the context's bytes at +0x10 and +0x11 are both set. Each choice's value was read
off the screen against the byte while stepping every plate through its choices (z3d-mods gopt1).

The stylus is read by `Input_ReadTouch` (0x1161B4), whose call at +0x14 of
`TouchPanelReader_ReadLatest` (0x122678) fills a `TouchPanelStatus` (x, y, touched) on the stack
that it keeps in its input at +0x14; every touch the menus test comes from there (a touch's x,
scaled there, chose Options drawn past the touch screen's width; z3d-mods fs14).

`gUiScreenContext.nextScreen` (+0xC) is the screen to change to, null once the change is made.
Leaving the Map screen writes Main there (0x5932BC); Start in play writes the notebook's
(under Project Restoration, from its own code). The same write while the Map screen is up opens
the notebook from it, and B on the notebook then goes back to play (z3d-mods runs `gap-nb3`,
`gap-nb4`, a watch on the word). The Map screen itself does nothing with Start or Select (`gap-nb1`).

The notebook is owned when bit 18 of the quest word at `SaveData` + 0x1F0 is set (the N64 game's
`QUEST_BOMBERS_NOTEBOOK`): set by hand in a fresh file, Start opens the screen.

Live values (USA 1.0 layout under Project Restoration): the table reads 0x656AFC, 0x6F694C,
0x6F6B3C, 0x6F4130, 0x6F42D8, 0x6F45B8, 0x6F660C, 0x6F72F4; `activeScreen` is 0x6F694C in play and
0x6F42D8 with the Items screen open.

## Gear

`GearScreen_Draw` (0x5A5EDC, `gGearUiScreen` 0x6F4130) queues `titleBar` ("Gear" and the clock) and
`picture` (the top screen's pictograph, its two panes hidden without one) on queue 2,
`touchBackground` on 4, `page` on 5 and, while `cursorShown`, `cursor` on 5. `page` holds the
gear and its panel `left_base_g` (4 to 258 by 0 to 200: the Pictograph Box, the remains, the
sword, the shield, the instruments, the wallet, quiver and bomb bag), the four event items
`right_base_g` (262 to 318), the arrow `btn_return_top_l` with its touch area (0 to 40 by 100 to
140), Options `btn_option_l` with its touch area `bb_btn_option` (94 to 226 by 202 to 240) and
Return `btn_return_l` at (0, 202). The icons are the page's own widgets, so they move with it;
`cursor`'s root carries its place in touch pixels (33, 29 on the Pictograph Box). Queued on the top
screen at 0.86 with Return and Options kept at full size, the game hit-tested Options where it was
drawn (the Options screen opened) and Return (back to play) (z3d-mods gear4 to gear6).

The cells are `ItemIconButton`s in `GearScreen.cells` (`GEAR_CELL_*`), an `ItemIcon` in each whose
frame `GearScreen_Init` (0x5A6158) and its fill (`GearScreen_Fill`, 0x5A5B58: `GEAR_FRAME_*`) set, `ITEM_ICON_FRAME_EMPTY` where the
save has nothing; the heart pieces' has none. `cursorCell` steps by the table at 0x620364 (up, down,
left, right for each cell). The cursor's description (0x5A52D8) is message 0x1700 + the icon's item
(`ItemIcon_ItemOf`, 0x6120E4) for the event items, the box and the ocarina, 0x1737 + it for the
sword, shield, quiver and bomb bag, 0x1793 + the level for the wallet, and 0x1798 on (the remains),
0x1796 (the notebook), 0x1790 on (pipes, drums, guitar), 0x1751 (the pass) and 0x17AA (the heart
pieces) for the rest. The screen gives nothing and equips nothing: A does something only on the
Pictograph Box, whose picture it shows and hides on the top screen (`PictogramLayout`) while
`QUEST_PICTOGRAPH` is set, and B leaves. All read from the disassembly.

## Choosing for a person

A talk that asks for an item opens one of three screens by writing `nextScreen` (0x2B2DC4, 0x2ABE00
and 0x2D1968 among others): `gPresentItemUiScreen`, `gPresentMaskUiScreen` or
`gPresentPhotoUiScreen`. Each waits for the talk's box (`state`), slides its page in on the touch
screen and then takes the d-pad, A and B; A keeps the choice in `chosen` and goes back to Main, B
goes back with 0xFF there. The item screen's grid is the Items screen's (`itemGrid`) and its sixth
column the event items' slots 5, 17, 59 and 58 (0x65694C); an item whose ammo is out is refused.
The mask screen refuses the transformation masks, the mask worn and the masks given away. Read from
the disassembly.

## Choosing the hour

`gLapTimeUiScreen` is the Song of Double Time's choice: Left, Right, the stick or a touch steps the
hour, A takes it, B leaves (0x5B5C58). Read from the disassembly.

## Bombers' Notebook

`ScheduleScreen_Draw` (0x5B3FF8, `gScheduleUiScreen` 0x6F6B3C, its vtable 0x63A3BC's tenth entry)
draws only while its context's +4 points at an object whose +0x16C points at one with 4 at +0x13D.
It queues `topBackground` on 2 and `touchBackground` on 4, runs `drawTop` and `drawTouch` (each a
pointer to member function: the function, then the adjustment to `this` times two, odd for a
vtable offset), then queues `titleBar` on 2 and, while `prompt` is not 0xFF or `promptState`'s
byte at +8 is set, `promptLayout` on 2 at order 1. The update (0x5B475C) runs the same pairs at
+0x790 and +0x798. The modes install them from the tables at 0x620E14 and 0x620F00:

| Draw | Queues | Installed by | Seen |
|---|---|---|---|
| `ScheduleScreen_DrawList` (0x5AA1F8) | `list` on 2; `listCursor` on 2 at order 1 while `listCount` is set and `cursorsActive` is 1 | 0x5AA610 | Event Notes, the list |
| `ScheduleScreen_DrawEntry` (0x5AB8C4) | `entryPage` on 5; `entryRows[6]` at 1, `entryIcons[6]` at 2, `entryCursor` at 3 while `cursorsActive` is 1 | 0x5ACEF0 | Event Notes, the entry with Return and Schedule |
| `ScheduleScreen_DrawTopB` (0x5AB96C) | `topB` on 2; while `topOverlayShown` and not `topOverlay2Hidden`, `topOverlay2` (with `unk_59C`) and `topOverlay`; the black | 0x5AD038 | Schedule, the days' table |
| `ScheduleScreen_DrawTouchA` (0x5AB864) | `touchA` on 5; `touchOverlay` while `topOverlayShown`, `touchOverlayShown` and `unk_59C` | 0x5ACCB4 | Schedule, Return and Events |
| `ScheduleScreen_DrawTopA` (0x5A9EA8) | `topA` on 2; `topOverlay` while `topOverlayShown`; the black | 0x5AA25C | not seen |
| `ScheduleScreen_DrawTouchB` (0x5AAD50) | `touchB` on 5 | 0x5ABA24 | not seen |

`topA` and `topB` are one layout, as are `touchA` and `touchB`. The black is
`func_00179AE8(func_00175BE4(), 4, {0, 0, 0, alpha}, 0)` while `dim`'s float at +0xD0 is above 0.
The list's rows run past the top screen's bottom edge and scroll up under the title bar; the
entry page parks a stamp below the touch screen's bottom edge. In an empty notebook the entry's
update takes B alone: a touch on Return does nothing there with or without our patch (nbtouch);
with the event flags at `SaveData` + 0x124C filled, Return and Schedule take touches.

`ScheduleScreen_Update` (0x5B475C, the vtable's ninth entry) runs while the gate's object (play)
is set: it moves `latch` to `latched` (and the new bits to `latchedNew`) and clears it, runs
`UiLayout_Calc` on `topBackground` and `touchBackground` with the owner's step (+0x170), runs the
pairs at +0x790 and +0x798, then `ScheduleScreen_UpdateCommon` (0x5AAF8C). While play's +0x13D
is 4 it writes the title bar's day and time with `UiTitleBar_SetDay` (0x192AD0) and
`UiTitleBar_SetTime` (0x125D7C) from `gCommonData`'s `save.day` and `save.time` (day 0 at 6:00 while
`day` is below 1 or `Play_ClockStopped` (0x613C44) is nonzero), runs `UiLayout_Calc` on it and
`Play_UiUpdated` (0x161AAC, play). Last, while `topOverlay2Hidden` is set, `overlayTimer` goes down
by the step until it is 0. The Events list's update (0x5AB08C) reads play's `buttonsPressed`
(+0x34) ORed with its word at +0x8C. The pad is filled before the screen step, so the screens and
a hook at `Play_Update`'s entry see the same frame's buttons, the screens first ("The screen step");
`Play_Main` keeps play's 0x6C bytes from +0x28 aside around `Play_Draw` and puts them back.

The Events list holds `listCount` items at `listItems` (+0x68), headings among them (0x2040 is
"Ongoing Events"), an event with `SCHEDULE_ITEM_EVENT` and its id in the low byte. `listIndex`
(+0x255) is the item under the cursor, from 1, and `listTop` (+0x254) the item in the first row
place, -2 with the list at its top: item i's row is at y -25 + 38 * (i - `listTop`) (jr12: top -2
and index 1 at the top, the cursor's row at 89; five Downs later top 1 and index 6). The list's
update (0x5AB08C) turns the pad into `listMove` (+0x257) and `ScheduleScreen_ListMove` (0x5B109C)
steps `listIndex`, scrolling `listTop` past the fifth row, or for a page move runs
`ScheduleScreen_ListJump` (0x5B3894: `listIndex` set within 1 to `listCount` - 1, `listTop` four
above it, nonzero if it moved) and `ScheduleScreen_ListShow` (0x5B36F0, screen, context, parts,
animation name or NULL) with every part (0xFF): the scroll bar (1), the rows (2), the entry (0x10)
and the move's sound (0x20).

The game animates some widgets' translate, so a move written there is undone by the next
`UiLayout_Calc`: a list row's `e_quest_title_g` (it slides with the cursor) and `char_seal`, and
the pages' button groups (`btn_return_l`, `bb_btn_schedule_g`); their panes (`e_quest_title_pane`,
`char_seal_pane`) and the groups' parents (`under_tub_g`) keep a move (z3d-mods jr8, jr9, jr4).
The game hit-tests the touch pages only; the list on the top screen takes no touch.

`view` (+0x0C) is 0 in Event Notes and 1 in Schedule. The pad (nbfocus, nbxy): in Event Notes A
on an event opens Schedule at its person with the event's entry up, and B closes the notebook; Y
switches between the views; in Schedule L and R move the cursor between the people's column and
the days' table, Right steps through the person's events, and B goes back to Event Notes. X does
nothing in either view.

The layouts' widgets, by name (the z3d-mods harness's `widgets` step, nbw): `list` holds the
rows' places `null_plate00` to `null_plate08` (x 212, y 13 + 38 per row, 07 and 08 parked above
and below), the arrows `direct_up` and `direct_down` and `slide_pad_g`; a row is 342 pixels wide.
`entryPage` holds the event's box `quest_list_detail` (at 156, 136: `pictogram`, `e_title_g`,
`e_contents_g`, the place in `qld_window00`), `btn_return_l` (0, 202), `bb_btn_schedule_g` and the
steps' line `line_base_g`; the rows `entryRows` sit along the line at y 35. `touchA` holds the
person's box `sche_quest_detail` (150, 139), the times `event_time_g`, the popup
`popup_window00_g` and the buttons under `under_tub_g` (`btn_alarm_g`, `btn_map_g`,
`btn_return_l`, `btn_ev_list`, `btn_set_g`, `btn_release_g`); `topA` the days' table under
`sche_base_g` (`null_chr_set00` to `07`, 40 apart) with `current_time` and the day icons.

`LayoutDrawManager_Get` (0x169824) returns the manager the screens queue on, and
`LayoutDrawManager_Draw` adds the layout to the list at +8 + queue * 4 and counts at +0x20, so
there are six queues, 0 to 5: a queue past 5 lands on the counter or past it. A queue's list
(`LayoutDrawList`, filled by 0x1B89D4) keeps 16 orders of 32 layouts each, the order the last
argument: its layouts at +4 + order * 0x80, its count at +0x804 + order * 4, the list's total at
+0x844. Nothing checks either bound; an order past 15 or a 33rd layout in one writes past its
place (z3d-mods atlas1, which crashed in the GPU's command writes). `UiLayout_Calc`
(0x161AE8: layout, and a float step in s0 that advances its animations) runs the layout's vtable
entry at +0x10 with identity matrices and flags 7, working out its matrices from its widgets'
places; the screens' updates run it, so a root placed after it is
drawn at its old place until the next frame unless it is run again.

## The notebook's data

What the notebook shows is `rom:/layout/schedule/schedule.scd`, read by `ScheduleData_Load`
(0x5B4CB4, from the screen's init 0x5A9C24) into `gScheduleData` (0x72F060, returned by
0x18F12C), and the save's state of each event, step and person. The file: "scd", version 1,
then the counts of events (64), steps (122) and people (28), then the three tables
(`ScheduleEvent`, `ScheduleStep`, `SchedulePerson` in include/z3D.h). `ScheduleData_Link`
(0x14FE1C) then notes for each step the events (index + 1) and the people (whose entry for it
has part 1) it belongs to.

- An event: its steps, its title message (0x4F4D "A Stay at Stock Pot Inn" is event 0), and a
  flag: with bit 0 it is done with its last step, without with every step
  (`ScheduleScreen_CompleteEvent`, 0x5B3470, which then sets the event's done-shown bit 0x400).
- A step: its person's code (0x6C Anju, one per person, the face's frame less 0x6C), its title,
  place, description, the description while only heard of, the title and description when it
  failed, two reward items (0xFF none; 0x27 the Room Key), and its times by day: hour << 8 |
  minute, the start at +0x1C and the end at +0x22 for days 1 to 3, 0 when not that day
  (step 0, the Inn's check-in: day 1 13:50 to 16:10; step 3, the pendant: day 1 16:10 to 21:00
  and day 2 6:00 to 12:00). 6:00 to 5:59 is the whole day.
- A person: the code, name and description messages, and eight entries (step, part; 0xFF ends):
  a step in two parts is two bars, the pendant's on days 1 and 2.

The state lives in `SaveData` (include/z3D.h), set through `ScheduleData_Event` (0x1C11B8:
data, kind, operation, step), which for kind 0 runs operation 0 `ScheduleData_StepKnown`
(0x1CA7C8), 1 `ScheduleData_StepHeard` (0x1C10A8) and 3 `ScheduleData_StepDone` (0x1CA9C4);
`ScheduleData_StepFailed` (0x1C0ED0) and the cycle's reset (0x1C0DC4) are called directly.
- `scheduleSteps[122]`: 0x01 known (StepKnown, which also clears 0x80), 0x80 heard of
  (StepHeard, while not known), the outcome in 0x30 (0x10 done by StepDone, 0x20 failed by
  StepFailed), 0x04 and 0x02 set by 0x1C1188 and 0x1C1158 once the notebook has shown the stamp
  and the heard-of text, 0x08 the failure's mark shown, 0x40 done in an earlier cycle (the reset
  turns 0x10 into it, and clears the outcome unless the step's flag bit 0 keeps it). The entry
  (0x5AC138) shows a step with 0x44 by its title, place and description; with outcome 0x20 and 0x08
  by its failed title and description; with 0x80 and 0x02 as "???" (0x5207) with its heard-of
  description (and its place when the step's flag bit 1 is set); else "???" alone. Its row shows
  the person's face with 0x4C set, else frame 0x46 (no face), and the stamp (outcome 0x10 with
  0x04) or the failure's mark (outcome 0x20 with 0x08).
- `scheduleEvents[64]`: the byte at +0 is the furthest step done (StepDone); the word at +2 has
  bits 0 and 1 a step known (StepKnown sets bit 0 for the first and bit 2 after), 0x80 heard of
  with no step known (StepHeard), 0x10 done (StepDone, with its last step or every step done as
  its flag says) and 0x40 a step done short of that, 0x400 the done shown
  (`ScheduleScreen_CompleteEvent`) and 0x100 done in an earlier cycle (the reset turns 0x10 into
  it). The list (0x5B2D2C) holds the events with bit 0, 1 or 0x80 under three headings, sorted by
  item: 0x2040 "Ongoing Events" (message 0x5202) with the events started (item 0x3000 | event),
  0x4041 "Rumored Events" (0x5203) with those only heard of (0x5000 | event), 0x8042 "Completed
  Events" (0x5204) with those done (0x400 or 0x100: 0x9000 | event). Each item's record at
  `ScheduleScreen` + 0x6C (0x12 bytes: the step count, the step shown, then the steps two bytes
  apart) gives the row's face: the shown step's person.
- `schedulePeople[28]`: bit 0 named (the Schedule page shows the name and description only then,
  0x5AF5A4); StepKnown and StepFailed set bit 1 for the step's people, and the days' table lists a
  person with bit 1 or 2 set, or 0x8 (0x5AD038).
- `scheduleAlarm` (+0x1A24): a person (0xFF none), a day and a time. Schedule's alarm mode
  (0x5ADD0C) picks an hour from the table at 0x620F90 (0x0000 to 0xF555, 0xAAA apart) and a day,
  1 to 3, stepping past midnight; A sets the alarm for the cursor's person with
  `ScheduleData_SetAlarm` (0x5B4E84: data, person, day, time) and shows message 0x5201, X clears it
  with `ScheduleData_ClearAlarm` (0x5B4EFC) and shows 0x5200. Play (0x109F40) rings it while
  `save.day` is the alarm's day and `save.time` has reached its time. The table marks the alarm's
  person's row (0x5ABBF8).

## Elements

A pane's `element` (+0x28) is what it draws, and `bounds` (+0x2C) its screen rect as last drawn
(left, top, right, bottom). A text element (vtable 0x63C844) holds its offset from the pane's
origin at +0x10 (x, y, z), its box at +0x1C (width, height: the notebook entry's title 302 by
24, its description 288 by 72), a pointer at +0x24 (0x72F7F0 in both), its font at +0x28 (0
for the message manager's, manager + 0x84, 0x6B377C), its shadow's offset at +0x34 (x, y; no
shadow at 0, 0), its lines' alignment at +0x3C (0 centred, 1 left, 2 right in its box), their
vertical place at +0x40 (0 and 3 centred in the box, 2 and 5 at its bottom, else its top:
0x1BDD14), its default colour index at +0x44, the gap after each glyph at +0x48, and 0.9 at
+0x64, then its ten colours, RGBA floats, 16 bytes each, by colour index: 0, the messages' body,
at +0x78, 1 (1, 0.247, 0) at +0x88; flags follow at +0x118. It is built from its
descriptor (in the layout file a pane record `03 00 28 00`, then the offset, the box, the
shadow, a u16 of flags, alignment in bits 0 and 1, the vertical place in bits 4 to 6 and the
colour index in bits 8 to 11, then the glyph room as a u16 at +0x26). `UiWidget_SetMessage` (0,
pane, message, a, b, c, d) sets +0x44 to a, +0x54 to b, +0x40 to 3 when c is 0 (else 0) and the
alignment to d, and lays the glyphs out then, so a colour written after it shows only at the next
message, and its lines are always centred in the box. The US messages pick colour indices 0 to 8
with code 0x3A (7 only in message boxes: the Silver Rupee, Garo's; 8 the Scarecrow's Song and
the Stray Fairies); 9 is never picked. A made `QuestPlate`'s `e_quest_title_pane` box is
208 by 24 at (-122, -13) from the plate's root (z3d-mods atlas8, atlas9). A picture element (vtable 0x63CE98, 0x7C bytes each) holds its offset at
+0x14 and size at +0x20, its texture at +0x10 (the `ctxb` file as loaded, a 0x63BABC object
holding the file from +4), then its texture rect at +0x28 as (u, v, width, height) in texture
units, its top left first: `QuestCategoryPlate`'s fill `category_plate_pane01` holds (0, 0, 0.0625,
0.3125) of `plate.ctxb` (Joker.Main.gar, 256 by 256). The element is built by 0x603554 from its
0x68-byte descriptor, copied to +0x14: offset, size, then the rect, (0, 0, 1, 1) by default
(0x603374), read when it draws. The offset is the quad's top left from its pane, y down, and the
size runs right and down from it: offset (0, 0) puts the top left on the pane's place. A rect
written as (u0, v0, u1, v1) drew from (u0, v0) across u1 by v1 of the texture (z3d-mods atlas6). A texture object (0x58 bytes, vtable 0x63BABC) is made from a
`ctxb` file's bytes anywhere in memory by 0x124D94 (object, bytes, 0, 0), which copies the
0x48-byte header and makes the GPU texture through 0x1406F4; the HOME sign's
`rom:/os_home_nix_sign.ctxb` is made so (0x11F50C). Pointed at a texture made so from a 256 by
256 RGBA4 `ctxb` in the patch, with (0, 0, 1, 1), both an `ItemIcon`'s `item_icon_pane` and a
`QuestCategoryPlate`'s fill drew the whole image in its own colours, written after `UiLayout_Calc`
(z3d-mods art10). The plate's own fill draws `plate.ctxb`'s navy as grey and see-through, its
colour animation's doing, not the texture's (pic6, art9); a window such as `qld_window00` is its
picture quads side by side (a 20-wide end, the 272-wide middle, the other end, 132 high). A text
is laid out when it is set: a new width or +0x64 written while it is up changes nothing on screen
(z3d-mods pane5). `UiWidget_SetMessage` (0x1692B8: _, the widget, a message id, then four
more) sets a text: -1 hides it; otherwise it reads the message and lays it out into the element
through 0x195FD4, whose glyphs `TextElement_AddGlyph` (0x5FDB70) writes as quads at +0x2FC (count
+0x300, room +0x304) from the pen at +0x1B8 and +0x1BC; `TextElement_Print` (0x5FE358, the text
vtable's seventh entry) runs it over a string. A quad (`TEXT_GLYPH_SIZE`) holds the glyph's
record pointer, its cell's width and height (+0x0C, +0x10, from the glyph record's +4 and +6), its
pen x and y (+0x14, +0x18, floats in the element's units) and the scale it was laid out at
(+0x1C), the sheet's size, the UVs and the colour index (+0x38), read from the disassembly: the
laid-out line runs from the first quad's x to the furthest x + width × scale. The element's +0x1C width does not wrap: the
notebook's descriptions break where their messages break, the same at a width of 180 (pane9). A
text is made larger or smaller by its pane's scale. A message longer than the room lays out no
glyph at all: the print stops at the room and sets +0x2F9, and 0x195FD4 then empties the text.
The rooms are 64 glyphs (spaces count) in most of the layouts' texts (`QuestPlate`'s title, the
lists' titles), 128 in `Telop`'s `e_time_telop_text` (128 by 72, in a group
`e_time_telop_text_anim` that starts hidden) and 256 in `MessageWindow`, `PopupWindow`, the
notebook's descriptions, `MenuMapDungeon`'s and `LapTimeSong`'s.

The glyphs draw through 0x134DC0, a quad each by 0x144CB8, which colours a quad by its colour
index: the first glyph of an index uploads that text's colour for it into a slot and keeps the
slot at the renderer's +0xD04 + index × 4, and every later glyph of that index takes the kept
colour, from whichever text, until the batch flushes (0x144BB4, when its constant slots run
out). Two texts drawn together that give one index two colours show the first's on both, up to
the next flush, partway through a word (z3d-mods atlas25: tabs drawn after a light one were light
for 13 glyphs). A text that needs its own colour takes an index no other text drawn with it uses.

## The layouts' camera

`LayoutDrawManager_DrawQueue` sets a flat projection (0x1266F4, its last row 0, 0, 0, 1) and a view
that looks straight at the screen (0x1265A0, its third row's last value the eye's distance), then
draws each layout by `LayoutRenderer_DrawLayout`. A widget's `world` reaches the GPU whole, its
third row too, from a picture (0x144F2C) as from a glyph (0x144CB8); a depth written there moves
nothing, for the projection does not divide by it. Given a last row of 0, 0, 1 and one more than the
eye's distance, it divides by 1 and the depth, and a view times a wall's matrix, set before a layout,
stands all of that layout on the wall in perspective (z3d-mods `patch/mm3d/menu_room.cpp`).

## Making layouts

`gLayoutManager` (0x7CDC9C, `LayoutManager.cpp`) holds the layout project `rom:/layout/Joker.mfpj`:
its archives (`Joker.Main.Play.SubMenu.gar` and the rest), then its 152 layouts by name, from
`Joker.Throbber` to `Joker.Main.Ending.EndingPressStart`. Besides each screen's own, the project
has parts made to be used many times: `Joker.Main.Button`, `BtnReturn`, `MessageWindow`,
`Character`, `ItemIcon`, `OcarinaNote`, `Pictogram`, `NumAll`, `PopupWindow`, `EdgeText`,
`SubMenuTitle`, `Play.ItemIconButton`, `Play.SubMenu.ChrIconButton`, `EventIconButton`,
`QuestPlate` and `TextNew`. `LayoutManager_FindId` (0x16A014: `gLayoutManager` + 4, a name)
returns a layout's id, `LAYOUT_ID_NONE` for a name it lacks. `LayoutManager_Create` (0x16962C:
`gLayoutManager`, the id, `LAYOUT_CREATE_FLAGS`) makes a new layout from the id and returns it, or
0. Every caller finds the id by name first, and a screen makes as many layouts from one id as it
needs: file select's three `FilePlate` rows, the item screen's 20 `ItemIconButton`s
(`ItemScreen_InitLayouts`, 0x59E5C4), the pause screens' four slot buttons (0x5C0E04). The
layout's class comes from its name: `LayoutFactory_Init` (0x145244) matches each of the
project's layouts against 51 class entries at 0x61DD40, 0x50 bytes each, a name and at +0x4C a
flag whose bit 0 makes the name a prefix (`Joker.Main.Play.SubMenu.ScheCharUp.ScheChr`).
`UiWidget_SetLayout` (0x151354: widget, layout) makes a widget stand for a layout (its `layout`,
+0x20); file select hangs each row on its `null_plate` place this way. A layout made so and
queued with `LayoutDrawManager_Draw` after `UiLayout_Calc` draws at its root's translate like the
screens' own: an `ItemIconButton` and an `ItemIcon` made in the notebook's draw showed their
icons on the top screen, while an `EdgeText` and a `Button` with nothing set drew nothing
(z3d-mods probe1). `UiWidget_SetMessage` (0, a text pane, a message id, 0, 1, 0, 0) on a made
`QuestPlate`'s `e_quest_title_pane` printed the message there in the game's font (probe3).
A made `QuestCategoryPlate` starts with its text group
`e_category_text_g` hidden; shown with `UiWidget_SetVisible` (docs/hud.md) and its
`e_category_text_pane` set, it draws the message centred on the root over `category_plate_g`,
whose `plate_g` is the fill and `light_frame_pane00` to `02` the gold frame (z3d-mods menu2 to
menu5). A title bar's title shows through `title_text_pane`: `title_text` reads hidden (flags 0xE)
while it draws, and hiding the pane hides the title (menu5).
A layout's animation players are found by name with `UiLayout_FindPlayer` (0x1513b8) and its
animations with `UiLayout_FindAnim` (0x169E50); `AnimPlayer_SetAnim` (0x1C135C) binds an
animation to a player (its speed at +0x14) and `AnimPlayer_SetFrame` (0x192ae0: the player, the
frame in s0) holds it at a frame, clamped to the animation's length. The notebook's
`ChrIconButton`, one per step on the entry page (0x13A968), shows the person's face through its
player `change` on `char_change_anim` (the frame is the person's code less 0x6C, 0x46 no face) and
the stamp through `frame` on `switch_chr_frame_anim` (0 none, 1 the stamp, 2 the failure's mark).
Its group `icon_clock_g` is the alarm's clock, shown by default (a made one shows it on every
face until hidden; seen in z3d-mods nbl2); `disp_a_icon_g`/`disp_a_icon_n` hold the A prompt.
`EdgeText`'s `text` is a group whose element is not a text: set on it, the layout at 0x195FD4
called through the element's +0x124, which held nothing, and jumped to 0 (probe2).

An `ItemIconButton` holds its `ItemIcon` at `ITEM_ICON_BUTTON_ICON`. `ItemIcon_SetFrame`
(0x601A1C: icon, frame; 0xFF hides it) shows a frame of the item sheet through the icon's frame
player (+0x184), and `ItemIcon_FrameOf` (0x601E18) reads an item's frame from `sItemIconFrames`.
`ItemIcon_SetCount` (0x601E98) sets the count's two digits, which show as two empty boxes until
it is set (probe1), `ItemIcon_ShowCount` (0x601A94) shows or hides them, and `ItemIcon_SetCountColor` (0x6019F8) colours them 0 normal, 1 full or 2 empty.
`ItemScreen_CountColor` (0x5A15C8) picks the colour from the item's ammo and its upgrade's
capacity. `ItemScreen_FillSlots` (0x59ECF8) sets each of the item screen's slots this way: a
cell's inventory slot from `itemGrid`, its item from `Inventory_GetSlotItem`; an empty slot shows
frame 0xB4 without a count; else the item's frame, `Inventory_GetAmmo` (0x224EF8) as its count,
shown while `Inventory_SlotAmmoIndex` (0x1DB048, the slot's ammo entry) is not 0xFF, and the
button dimmed while `ItemScreen_SlotUsable` (0x5A1738: the slot against the player's form) is 0.

`ItemScreen_Update` (0x5C1328, the Items screen's, read from the disassembly) steps the cursor
with the pad: Left and Right call `ItemScreen_StepColumn` (0x5A1468: the screen, the input, the
step, the first column, the last; it wraps from one end to the other) with the last column
`buttonColumn`, so one Right past the grid's fifth column puts the cursor on the item buttons'
column (z3d-mods bcol2: a write watch on `cursorColumn` sees 1 to 5 from it). The other two
callers of the step pass 5 as the last column. Up and Down call `ItemScreen_StepRow` (0x5A0E58, the
same arguments, rows 0 to 3). After any step `ItemScreen_ShowText` (0x5C0C50: the screen, the
input) puts the text of the item under the cursor up, and its model, turning large on the top screen
(`UiModel_Set`, 0x5A1AAC: `UI_MODEL_NONE` for a cell that holds nothing).

## Map screen

`MenuMapState.cpp` (0x594000 to 0x598000): 0x5975AC opens the screen, 0x594400 reads its input.
The screen keeps its touch-screen map at +0x18, the loupe's pane at +0x30 and the loupe's position
at +0x75C/+0x760 (floats), which the Circle Pad moves. The loupe shows only while the current
region's map is owned (+0x78C): bit n of `weekEventReg[0x23]` (`WEEK_EVENT_REGION_MAPS`), n from
the region's entry in the table at 0x620C18 (0x2301 to 0x2320, six regions). Seen: X zooms the top
screen into the player's region ("Zoom In", then "Zoom Out"), A switches the touch-screen map
between the loupe and its panning arrows, B leaves (z3d-mods runs `gap-zm2`, `gap-zm3`). Without the
region's map there is no loupe and X does nothing (`gap-zm1`).

`MapScreen_Draw` (0x596C20, `gMapUiScreen` 0x6F45B8) queues the touch backdrops (+0x10, +0x14) on
queue 4, `page` (+0x18) on 5 and `info` (+0x1C: the top screen's place name and X's prompt,
`disp_text_detail` and `disp_text_whole` at (300, 220)) and `titleBar` (+0x20) on 2, and draws both maps itself. `page`
holds the loupe `cursor_loupe_g`, drawn at the touch point (`loupeX`, `loupeY`, x clamped to 244),
the panning arrows `icon_touch_direct`, the dungeon items `item_set_base_g` down the left, the
floor slider, the place name `btn_place_name_g` (64 to 260 by 200 to 240), A's two buttons
`btn_expansion_g` and `btn_reduction_g` (262 to 320 by 202 to 240, one shown at a time: A
switches the loupe and the arrows), Return `btn_return_l` at (0, 202) and the side zones
`bb_map_area_left` (0 to 64) and `bb_map_area_right` (256 to 320), shaded while the stylus is down
on the loupe. Queued on the top screen with A's buttons moved 80 to the right and the arrows 40, the
loupe followed the touch, A's button switched the mode, a drag panned and Return went back to play
(z3d-mods map5 to map8).

What A's mode is for: 0x1B2C48 writes the mode (0x7781D8 + 0x523: 3 the loupe, 1 the arrows) and
0x594400, on A, puts the point under the loupe (0x4EC57C, from the local map's scale +0x24 or +0x20
and its place +0x2C) into the local map's view (0x510EEC, on the object `*0x6890F4`). So the loupe
chooses the part of the touch screen's local map that A shows larger, the arrows or a drag then move
that view, and A goes back to the whole. The map of Termina on the top screen takes no part: over
it, with both on one screen, the loupe and the arrows move nothing (z3d-mods mm-amode in South Clock
Town, mm-wood in Woodfall Temple: the frames differ in the cursor and the local map's own size and
picture alone). In a place of several floors (`page` +0x2D0 above 1) Up and Down step the floor
shown (0x5F1180, 0x5F1094). `info` +0x170 is 0 with the whole of Termina up and 1 in a region
(0x5F339C shows `disp_text_detail` or `disp_text_whole` by it) and +0x171 whether X zooms at all
(0x5F3698). While the page is up the y of the buttons' groups and of `btn_place_name_g` and
the x of `slide_gauge_g` go back to the game's each frame, by an animation it seems; the x of the
first and the children's places of all stay as set (z3d-mods mm-map).

The Song of Soaring opens the same screen to choose an owl statue: 0x1D7B70 sets `soaring` (+0x78E)
as the song ends and 0x59A54C clears it. `MapScreen_UpdateSoaring` (0x595090: screen, context, whether the
touch screen is touched; s0 and s1 the place) moves `soarChosen` (+0x74F) among the statues woken: with the pad by
a table of eight ways a statue (0x620613), and while touched to the one nearest to the touch, their places at +0x1630,
12 bytes each. A sets `soarAsked` (+0x78F; 0x595120) and the message window asks "Soar to ...?". Read live: 0 and 0 on the ordinary map, 1
and 0 while choosing, 1 and 1 at the question (z3d-mods mm-peek). While `soaring`, `page` shows its
group `disp_wing_g`: the instructions, their text in `e_wing_message_g` and their box in
`message_window00`, over the map while the page is drawn on the top screen and still up during the
question (`in_wing_song_anim` shows the two groups each frame, so only hiding their children lasts), and `btn_decide_g` (Confirm, at the touch screen's
right edge) in place of the loupe's and the arrows' buttons (z3d-mods mm-soar). `info` shows
`disp_warp_select` (+0x18C, by 0x5F36E8: "Select", at the bottom left). `info`'s `blackboard_g` (+0x190,
in by 0x5F3668 and out by 0x5F3680) only gives the colour of the quad that dims the ordinary map.
The screen's +0x20 is its title bar, queued on 2.

## HUD visibility

`gCommonData.hudVisibility` (+0x1374C) says how much of the HUD shows, with the N64 game's
values: 50 (`HUD_VISIBILITY_ALL`) in play, 1 while the touch screen is blank (the opening
narration) and 2 while the main touch screen is dimmed (an area's title card on arrival and the
cutscene after it, South Clock Town, and all the while the Ocarina screen is up). `nextHudVisibility` (+0x1374A) holds the new value for a
frame when a change is asked for (50 on the frame the cutscene ended) and the word at +0x1374E
counts (11, then 2, then 9 in the same run). Other values have not been seen.

What each value fades and the layouts behind the HUD: docs/hud.md.

## Main screen buttons

Touch targets on the main screen, in its 320x240 pixels (read from frames and pressed live):
View around (27, 25), Gear (30, 121), the ocarina button (25, 212), Masks (95, 228), Map
(160, 228), Items around (230, 228).

## The sound's output
`gSoundSystem` + 3 is mono, stereo or surround. nnsnd's start reads it from the console's settings
(config block 0x70001); the game then sets surround with `Sound_SetOutputMode` (0x1404C8), its only call, so the
console's setting is lost.
