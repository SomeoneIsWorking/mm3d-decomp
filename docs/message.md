# Messages: parsing and printing

USA 1.0 layout. Read from the disassembly and live memory (z3d-mods harness, runs mm-q0 to mm-q3).

## The message file
`romfs:/message/us/use.gmsg` (`GMSG`, version 1.0): a 16 byte header (magic, u16 major, u16
minor, u32 message count, u32 language bits), then one entry a message: u16 id, u16, u32, u32
flags, and an offset and length of the text per language. `MessageData_Init` is 0x15A240.
- Flag bit 0 marks a message that prints at once (1053 of the 6152 US English messages; the owl
  statue's "Save your progress up to this point?" is one).
- Text is bytes. 0x7F starts a control code: pad to an even address, a u16 code, its argument
  (none, a u16, a u32 at a multiple of four, or strings, by the table at 0x63DCCC), pad to even.

Codes seen in the US text, by what the printer does with them:

| Code | Does |
|---|---|
| 0x00 | ends the message |
| 0x01 | new line |
| 0x02 | new box (follows a 0x31) |
| 0x27 | instant text on |
| 0x28 | instant text off |
| 0x29 n | delay |
| 0x2B n | the last box waits for A |
| 0x2D n | printing speed, an index of the table at 0x61FA8C (4, 2, 1.5, 1, 0.75, 0.5, 0.25) |
| 0x2F n | a choice of n answers |
| 0x31 n | wait for A |
| 0x3A n | text colour |

0x27 and 0x28 come in pairs around a phrase (704 and 703 uses).

Messages by number, as in the N64 game: 0x1700 plus an item id is the item's name, coloured, then
a line break and its description (0x1701 the Hero's Bow, 0x1732 the Deku Mask; masks are items
0x32 to 0x49); the gear's are 0x1784 to 0x17B2 (swords, shields, quivers, bags, wallets, the
remains, the dungeon items). 0x4E39 to 0x4E46 are the songs' names alone, in the song list's
order: Song of Time, Song of Healing, Epona's Song, Song of Soaring, Song of Storms, Sonata of
Awakening, Goron Lullaby, New Wave Bossa Nova, Elegy of Emptiness, Oath to Order, Lullaby Intro,
Inverted Song of Time, Song of Double Time, Scarecrow's Song (read from use.gmsg).

Words of arguments after a code, from the table at 0x63DCCC (a byte a code, 0x00 to 0x3C): one
for 0x11, 0x15, 0x1C, 0x22, 0x25, 0x26, 0x29, 0x2A, 0x2B, 0x2D, 0x2F, 0x31 and 0x3A, two for
0x32, three for 0x3B, none for the rest. 0x20 reads 4 there: one word, then a singular and a
plural as strings in the text. With these every US English message but one reads to its end
and back byte for byte (z3d-mods `tools/z3dmods/gmsg.py`).

0x25 n draws a prompt icon, a 16 by 16 cell of `layout/<language>/Joker.Main.gar/parts.ctxb`
(256 by 128). Icons 0 to 0x1D are the cells in rows of ten from (96, 0): icon n at
x = 96 + 16 (n mod 10), y = 16 (n div 10). By the words around them in the English text and,
for those marked, seen drawn (z3d-mods runs `txt-mm-r4`, `txt-mm-w1` to `txt-mm-w3`):

| Icon | Is |
|---|---|
| 1 to 6 | A (seen), B (seen), X (seen), Y (seen), L (seen), R (seen) |
| 7 | START (seen; no message in any language uses it) |
| 8 | HOME ("press ... to return to the HOME Menu", seen) |
| 9 | POWER (no message uses it; seen drawn) |
| 0x0A to 0x10 | the +Control Pad, each direction and both axes (0x0E draws the cell at (160, 16), seen in `txt-mm-pause1`); the text in all three languages uses only 0x0C |
| 0x11 | Circle Pad (seen) |
| 0x12 to 0x15 | Circle Pad up, right, down and left (the cells' arrows; the camera options' inverted texts agree) |
| 0x16, 0x17 | Circle Pad up and down, left and right |
| 0x18, 0x1B | the I and II item buttons (seen) |
| 0x1C, 0x1E, 0x20, 0x2D, 0x2E | touch-screen icons ("Tap ... on the lower screen"); 0x1F is the ocarina's ("Take it out with ...") and 0x20 the Pictograph Box's. Past 0x1D the cells do not follow the rows of ten |
| 0x2F | a place's marker before its name (the map's list) |
| 0x33 to 0x35 | View's eye, then ZL and ZR (cells 176 and 192, 80); 0x35 is the Circle Pad Pro's ZR prompt (0x5741) and no message uses 0x34 |

Seen drawn by putting codes into a message (z3d-mods run `gap-ic3`): 0x1D and 0x22 to 0x27
draw nothing; 0x28 to 0x32 are small pictures (a sun, a moon, three numbered boxes, two touch
buttons, a clock face, a wave, a card); 0x36 is a white emblem (the credits use it).

An icon's cell is `MessageIcon_Cell(icon)` (0x6020FC in Rev 1, 0x601FA0 before it), a lookup in a table of 0x37 ints at
0x61ED78 (Rev 1); what lies past it is another table. 0x5FDEC4 makes the icon's quad (`TEXT_GLYPH_SIZE`): the sheet's
texture and its size at +0 to +0x10, its place and size at +0x14, its corner and size in the sheet at +0x28, from
0x5FE2BC: cell c is at x 96 + 16 (c mod 10), y 16 (c div 10), a row lower from cell 40 on. Icon 0x36 is 32 by 32 at (224, 96),
whatever its cell. Clear in all three languages' sheets: cells 47 to 49, 55, 56 and 65.

A message can be shown on demand through South Clock Town's owl statue (entrance 0xD890):
its `Actor.textId` (+0x11A) is written back every frame, so the number has to be written
again in the frames A is held (`txt-mm-p7`).

## Parsing
- `MessageMgr_Get` (0x1C51D0) returns the manager at 0x6B36F8; `gMessageObject` (+0x2C) is its
  message window, and its message set is at +0x38.
- `MessageSet_Parse(set, id, language, mgr)` (0x1B8BDC) looks the message up and runs
  `Message_ParseText(state, text, parser)` (0x17EC80) over it. The parser (set +4, vtable
  0x63D31C) gets each run of plain characters and, through
  `Message_DispatchControlCode` (0x1963C8), one call per control code. Most codes append an
  element to the set; the name, number and time codes append characters.
- `MessageSet_Parse` also copies the entry's flags into the manager: bit 0 to mgr +0x80.
- The window's message id is at mgr +0x70 (0x1701 with the Hero's Bow under the Items screen's
  cursor). `UiWidget_SetMessage` (docs/ui.md "Elements") parses into the same set (+0x38, the
  language from +0x28) and lays its pane out from it, so a label set while the window prints
  leaves the window's printer walking a shorter set: it fetched a null element and jumped to 0
  from 0x1D847C (z3d-mods atlas11 to atlas17). Parsing the id back alone did not mend it
  (atlas20): the window's elements also need its layout pass.
- `MessageWindow_SetText(window, id, box)` (0x1D11CC) sets the window's message: the id at
  window +0x3F4, `MessageSet_Parse` into the manager's set, a layout pass over the box's
  elements into the text state (+0x364), then its printer made again over them (0x1D83E0 on
  +0x368). The manager's update calls it with the window's own id (0x1CD0E4).
- The window's state is at +0x3DC, 0 while it is closed. Opening it (0x1CCFE4: window, id, flag)
  sets the text state (+0x364) and the id; before the first opening since the boot both hold
  whatever the heap held, so `MessageWindow_SetText` then lays out into a bad pointer and jumps
  to 0 from 0x1960FC (z3d-mods verbs-mm3d, 2026-12-23: LR 0x196100 in three runs of five, the others froze).
- An element's method at vtable +0x10 takes a visitor and calls the visitor's method for its
  code. Two visitors walk the set: the text state's layout (window +0x364, visitor at +0xC,
  vtable 0x63C8D8), which places glyphs and lines, and the printer.

## Printing
`MessagePrinter` (window +0x368, vtable 0x63D180) reveals the laid-out text.
- `MessageWindow_StartPrinter(window)` (0x1D1D9C) starts a message: `MessagePrinter_Start`
  (0x1D885C) clears the counters and flags and sets the state to printing, then `instant` is
  set from mgr +0x80.
- `MessagePrinter_Update(printer, seconds)` (0x1D85B8) runs once a frame. While printing it adds
  `speed` x the speed table's entry x seconds to `printed` and visits elements until `shown`
  catches up with 30 x `printed`. With `instant` set, or while the input object says a button
  is held, it adds 99999 instead, and each element visited raises the count again, so
  everything up to the next state change prints in that update.
- A code changes the state through its method: 0x29 to delay (the time in `delay`), 0x31 to
  wait for A, 0x2B to the last wait, 0x2F to a choice. The visiting loop stops as soon as the
  state is no longer printing, so a delay still pauses instant text.
- `MessagePrinter_InstantOn` (0x607604, vtable +0x14) and `MessagePrinter_InstantOff`
  (0x607584, +0x18) set and clear `instant`.
- Each box is printed from the start: after the A of a 0x31 the printer starts again with its
  counters at zero.

Live, the carpenter in South Clock Town (message 0x61B, 67 characters, no codes but the last
wait): the state is printing for 46 frames, `shown` rising to 67, then the last wait.

- The letters are laid out at once, a box at a time; `MessageWindow_Update` (0x606A90) ends by writing how
  many are printed to the text's +0x308, and only so many are drawn.

## Checking it
z3d-mods' Quick Text calls the printer's `instantOn` before every update in which the state is
printing (its `patch/mm3d/quick_text.cpp`). The carpenter's 67 characters are then all shown
two frames after the printer starts instead of 46 (mm-qt-on against mm-qt-off). With the
guard's message 0x516 in the carpenter's entry (three boxes, a 0x27 and 0x28 pair, a 0x29 of
ten), each box is whole in its first update and the third stops after "..." for half a second
(state 3, 32 frames) before "A sword?" (mm-qt-box).

## A question of the game's own
`Message_StartTextbox` (0x21BAFC) takes the play state, a text's id and the actor who speaks (or null). Text
0x575E is "Do you want to save?" with Yes and No, asked after the credits. While the message context's
state is the choice's and `Message_ShouldAdvance` (0x1ADB90) is true, the answer is the byte at + 0x430 of the
window the message manager keeps at + 0x2C, 0 for the first.

A text with answers has them on its last lines: the text state's +0x2D4 is the first answer's line and +0x2D8
their number. `MessageText_LineY(text, line)` (0x1C6AD4) is a line's top in the window; the window's update (0x1DA9F8 in
Rev 1) puts the cursor's widget (window +0x318) 8 below the chosen one's, and the choice's own screens (0x16F2B0) step it the same way.
