# The ocarina: its screen, its notes and its songs

USA 1.0 layout under Project Restoration. "Live" is the z3d-mods harness on a new file at South
Clock Town's owl statue with the ocarina and every song's quest bit written into the save; the
rest is read from the disassembly and marked so.

## The screen
`gUiScreens[UI_SCREEN_OCARINA]` (`OcarinaScreen`, 0x6F72F4): `playPage` (+0x40) reads 1 on "Play
your instrument" and 0 on the song list; `songCursor` (+0x44) is the list's entry, five to a
row (live, run ctl-mm4: 5 after a move down, 6 after a move right, the Goron Lullaby). A touch on
the staff button (290, 215) opens the list; B closes the ocarina from either page.

`playPage` is a byte and `turning` (+0x41) the one after it. To turn from the list the game sets
`turning` and calls `OcarinaListLayout_Close` (0x5F7DC8) on `listLayout`; the page changes when that
animation ends (read).

`OcarinaScreen_Update` (0x5A7B90) keeps the screen up only while play's halfword at +0x8366 is
neither 0 nor 4 and the ocarina's state (0x60647C) reports it out; otherwise it writes the screen
at +0x3C, the one it came from, into `nextScreen`. So the screen asked for from a pause screen
goes straight back: from Masks it returned to Masks the next frame (z3d-mods run tabs4, a watch on
`nextScreen`: 0x5A7E40 wrote Masks). Read from the disassembly besides that run.


`OcarinaScreen_Draw` (0x5A74CC, `gOcarinaUiScreen`) queues `touchBackground` on 4, then on 5
`playLayout` on "Play your instrument" (the prompt bar 12 to 308 by 4 to 44, the notes' buttons,
the list's button `btn_music_g` at 262 to 320 by 202 to 240, Cancel `btn_quit_g` at 0 to 58 by 202
to 240) or `listLayout` (the staff 12 to 308 by 4 to 90, the songs' cells from (22, 107), 62 apart
and 46 down, the instrument's button and Cancel) and then, while the list's animations are done,
`cursor`, whose root the game moves to the song's cell by its translate alone. Cancel's group sits
at the page's origin with its art and touch areas at their own touch pixels. Queued on the top
screen at 0.55 from (4, 4) with Cancel's group at full size, the list's button, a song's cell and
Cancel were hit-tested where drawn (z3d-mods oc4 to oc6).

The instrument behind the notes is the form's: `MenuOcarina.mfl` in `layout/Joker.Main.Play.Ocarina.gar` has the
groups `img_ocarina_g`, `img_drum_g`, `img_guitar_g` and `img_trumpet_g`, each a few panes (`img_*_pane00` on) cut from
`menu_ocarina_parts01` (512x256). A picture pane's record is a u16 type (6), a u16 length (0x2C), then floats: x, y, z,
width and height on the 320x240 page, and the texture's left, top, width and height as shares of the sheet; a negative
width is a mirrored pane, whose left is then its right edge (read from the file; put together that way, the four
instruments come out whole).

| Instrument | On the page (x, y, w, h) |
|---|---|
| ocarina | 34, 56, 252, 148 |
| drums | 24, 56, 272, 136 |
| guitar | 32, 40, 252, 164 |
| pipes | 40, 44, 240, 172 |

The list's fourteen entries are Time, Healing, Epona's, Soaring, Storms; the Sonata, the Goron
Lullaby, its intro, the New Wave, the Elegy; the Oath, the Inverted Song of Time, the Song of
Double Time and the scarecrow's. `gOcarinaListSongs` (0x620D64) holds each entry's row of the
song table plus `OCARINA_LIST_SONG_BASE` (live dump: 18 19 1A 1B 1C 12 13 20 14 15 16 1E 1F 21).

Learned songs are bits of `SaveData.questItems` from `QUEST_SONG_FIRST` (6) in the song table's
order; the Goron Lullaby's intro is bit 24, and the two other ways to play the Song of Time come
with its bit (read from 0x1E145C).

## Notes
The message object (`gMessageObject`, a pointer at 0x6B3724) holds the ocarina mode at
`MESSAGE_OCARINA_MODE` (+0x42C): 0xD in free play (live, ctl-mm4). In a lesson it is 0x19 as the
teacher is about to play and 0x1A while they play; from 0x1B on the player repeats it.

The pad update (0x116658) ORs `gPadInjected` (0x72A0DC) into the pad's held word and clears it,
then maps the held word to notes (read). Live (ctl-mm7): a note's pad button written there once a
frame from `Play_Update` sounds that note. Low to high the notes are L, R, Y, X, A, numbered 0 to
4 in the song table.

## Songs
`gOcarinaSongButtons` (0x6A2AF6, 9 bytes a row): a count, then the notes. Rows 0 to 11 are the
Sonata, the Goron Lullaby, the New Wave, the Elegy, the Oath, Saria's, Time, Healing, Epona's,
Soaring, Storms and the Sun's (the names from the N64 game's order; the bytes are a live dump);
12 the Inverted Song of Time, 13 Double Time, 14 the Lullaby's intro.

Live: the Song of Time's six notes, each held four frames with four empty ones between, are
recognised ("You played the Song of Time!") and the game returns to the first day (ctl-mm8). The
same song played by hand on the buttons in the same file does the same, with no question asked
first (ctl-mm9). After the return the game asks "Do you want to save?" with Yes and No
(ctl-pad2).

## Not done
- No other song was played this way.
- No question before the return was seen in this file, played either way; a file further into
  the game was not tried.
