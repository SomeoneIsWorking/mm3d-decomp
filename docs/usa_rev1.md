# USA Rev 1 (1.1): where the 1.0 names are

Everything in this repository is named at its USA 1.0 address. The retail 1.1 code (0x5B1000 bytes,
sha256 `6eec27b1827eab2c87744ac38066d569ffe6fe75790b1eb3300bd91f5099038d`) is the same source built
again: most functions move by a few to a few hundred bytes. `symbols/usa_rev1.csv` gives the 1.1
address of every named function and global.

## How it was made
The words of both builds were aligned with branch targets and addresses masked out: runs of six words
that occur once in each build, grown word by word. A function's place must agree with the branches and
pointers that lead to it; a global's address is what the literals of aligned words say. An address
with a disagreeing reference is left out, not guessed.

| Check | Result |
|---|---|
| Words aligned | .text 99.82 %, .rodata 87.3 %, .data 99.98 % |
| Branch targets | 73,258 agree with the place found, 197 do not, 1,215 have no place |
| Named functions, globals | 272 of 272, 60 of 60; 293 of the 332 moved |
| Function beginnings (8 words, masked) | of the first 206, 200 the same; 5 differ only in an unmasked BLX; `BgCheck_Allocate` differs a little |

The 1.0 side was not a 1.0 dump: it was a 1.1 dump rebuilt into the 1.0 layout. Structure offsets
used by the names were the same in both builds wherever they were compared.

## Found while running 1.1
- `Pad_SelectAsStart` folds SELECT into START before play reads the pad.
- `MainScreen_Update` and `MainScreen_OnButton` own the touch screen's buttons in play.
- `gScheduleNews` is the notebook's queue of news; `gScheduleNewsMade` says it was constructed.
- `SaveData.timeSpeedOffset` is added to the clock's speed (`REG_TIME_SPEED`); the Inverted Song of
  Time sets it to -1.
- `Player_ActionFastSwim` is the Zora's barrier swim, `Player_TryFastSwim` its way in;
  `Player_AutoJump` launches the Deku's hops.
- `Message_UpdateOcarina` steps the ocarina's modes; the play-back of a learned song is a mode of its own.
