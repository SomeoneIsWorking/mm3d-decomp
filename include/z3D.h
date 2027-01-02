// Structures and globals of the USA 1.0 layout, as far as they are named. Offsets in the
// `/* 0x.. */` comments are what symbols users generate their constants from.
#ifndef MM3D_Z3D_H
#define MM3D_Z3D_H

#include <stdint.h>

// Item buttons, in this order in both arrays (docs/items.md).
#define EQUIP_BUTTON_B 0
#define EQUIP_BUTTON_Y 1
#define EQUIP_BUTTON_X 2
#define EQUIP_BUTTON_I 3
#define EQUIP_BUTTON_II 4
#define ITEM_OCARINA 0x00
#define ITEM_BOW 0x01
#define ITEM_ARROW_FIRE 0x02
#define ITEM_ARROW_ICE 0x03
#define ITEM_ARROW_LIGHT 0x04
#define ITEM_BOMB 0x06
#define ITEM_BOMBCHU 0x07
#define ITEM_DEKU_STICK 0x08
#define ITEM_DEKU_NUT 0x09
#define ITEM_MAGIC_BEANS 0x0A
#define ITEM_POWDER_KEG 0x0C
#define ITEM_PICTOGRAPH_BOX 0x0D
#define ITEM_BOTTLE 0x12 // empty
// The transformation masks, the masks' first four: Deku, Goron, Zora, Fierce Deity.
#define ITEM_LENS 0x0E
#define ITEM_HOOKSHOT 0x0F
#define ITEM_GREAT_FAIRY_SWORD 0x10
#define ITEM_MASK_DEKU 0x32
#define ITEM_MASK_GORON 0x33
#define ITEM_MASK_ZORA 0x34
#define ITEM_MASK_FIERCE_DEITY 0x35
#define ITEM_MASK_TRUTH 0x36
#define ITEM_MASK_KAFEI 0x37
#define ITEM_MASK_ALL_NIGHT 0x38
#define ITEM_MASK_BUNNY 0x39
#define ITEM_MASK_KEATON 0x3A
#define ITEM_MASK_GARO 0x3B
#define ITEM_MASK_ROMANI 0x3C
#define ITEM_MASK_CIRCUS_LEADER 0x3D
#define ITEM_MASK_POSTMAN 0x3E
#define ITEM_MASK_COUPLE 0x3F
#define ITEM_MASK_GREAT_FAIRY 0x40
#define ITEM_MASK_GIBDO 0x41
#define ITEM_MASK_DON_GERO 0x42
#define ITEM_MASK_KAMARO 0x43
#define ITEM_MASK_CAPTAIN 0x44
#define ITEM_MASK_STONE 0x45
#define ITEM_MASK_BREMEN 0x46
#define ITEM_MASK_BLAST 0x47
#define ITEM_MASK_SCENTS 0x48
#define ITEM_MASK_GIANT 0x49
#define ITEM_NONE 0xFF
#define SLOT_OCARINA 0 // SaveData.items
#define SLOT_BOW 1
#define SLOT_ARROW_FIRE 2
#define SLOT_ARROW_ICE 3
#define SLOT_ARROW_LIGHT 4
#define SLOT_BOMB 6
#define SLOT_DEKU_NUT 9
#define SLOT_POWDER_KEG 12
#define SLOT_PICTOGRAPH_BOX 13
#define SLOT_LENS 14
#define SLOT_HOOKSHOT 15
#define SLOT_GREAT_FAIRY_SWORD 16
#define MASK_SLOTS_FIRST 24
#define SLOT_MASK_POSTMAN 24
#define SLOT_MASK_ALL_NIGHT 25
#define SLOT_MASK_BLAST 26
#define SLOT_MASK_STONE 27
#define SLOT_MASK_GREAT_FAIRY 28
#define SLOT_MASK_DEKU 29
#define SLOT_MASK_KEATON 30
#define SLOT_MASK_BREMEN 31
#define SLOT_MASK_BUNNY 32
#define SLOT_MASK_DON_GERO 33
#define SLOT_MASK_SCENTS 34
#define SLOT_MASK_GORON 35
#define SLOT_MASK_ROMANI 36
#define SLOT_MASK_CIRCUS_LEADER 37
#define SLOT_MASK_KAFEI 38
#define SLOT_MASK_COUPLE 39
#define SLOT_MASK_TRUTH 40
#define SLOT_MASK_ZORA 41
#define SLOT_MASK_KAMARO 42
#define SLOT_MASK_GIBDO 43
#define SLOT_MASK_GARO 44
#define SLOT_MASK_CAPTAIN 45
#define SLOT_MASK_GIANT 46
#define SLOT_MASK_FIERCE_DEITY 47
#define BOTTLE_SLOTS_FIRST 48
#define INVENTORY_SLOTS 55 // items, masks, then seven bottles (docs/items.md)
// PlayState.buttonsHeld: the HID module's debug bit, which no 3DS button sets.
#define PAD_DEBUG 0x1000
// The item buttons the pad has, and with them the ocarina's five notes from low to high: L, R, Y,
// X, A (docs/ocarina.md).
#define PAD_A 0x1
// The 3DS HID pad's B, Start (the notebook's back and close, docs/ui.md).
#define PAD_B 0x2
#define PAD_SELECT 0x4
// Tatl's answer, and Project Restoration's View (docs/hud.md).
#define PAD_RIGHT 0x10
#define PAD_ZL 0x4000
#define PAD_ZR 0x8000
#define PAD_START 0x8
#define PAD_R 0x100
#define PAD_L 0x200
#define PAD_X 0x400
#define PAD_Y 0x800
// The item screens' cursor moves on the D-pad's or the Circle Pad's direction, each in
// buttonsPressed or buttonsPressed2 (ItemScreen's browsing update 0x5C1328).
#define PAD_MENU_UP 0x40000040
#define PAD_MENU_DOWN 0x80000080
#define PAD_MENU_LEFT 0x20000020
#define PAD_MENU_RIGHT 0x10000010
// gTouchButtonsHeld and gTouchButtonsPressed: the main touch screen's item buttons.
#define TOUCH_BUTTON_I 0x1
#define TOUCH_BUTTON_II 0x2
#define TOUCH_BUTTON_PICTOGRAPH 0x4 // the main touch screen's corner: View, the pictograph box or Return
#define TOUCH_BUTTON_OCARINA 0x8
// PlayState.tatlCalling (docs/hud.md "Tatl's call").
#define TATL_CALL_NONE 0
#define TATL_CALL_WORDS 0x2A // she has words of her own: the red fairy
#define TATL_CALL_TARGET 0x2B // she knows the target: the blue one
#define TATL_CALL_HINT 0x34 // messages 0x276 and 0x5205: the yellow one
#define PLAYER_FORM_FIERCE_DEITY 0
#define PLAYER_FORM_GORON 1
#define PLAYER_FORM_ZORA 2
#define PLAYER_FORM_DEKU 3
#define PLAYER_FORM_HUMAN 4
#define SCENES_VISIBLE_WORDS 7

typedef struct EquipmentData {
    /* 0x00 */ uint8_t buttonItems[4][5]; // item on each button; row 0 is Link's in human form
    /* 0x14 */ uint8_t buttonSlots[4][5]; // the inventory slot each item came from
    /* 0x28 */ uint16_t swordShield; // EQUIPPED_SWORD_* | EQUIPPED_SHIELD_*
} EquipmentData; // size = 0x2A

// SaveData.scheduleEvents: an event's state in the notebook (docs/ui.md "The notebook's data").
typedef struct ScheduleEventState {
    /* 0x00 */ uint8_t unk_00; // cleared by the cycle's reset
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ uint16_t flags; // SCHEDULE_EVENT_*
    /* 0x04 */ char unk_04[0x8];
} ScheduleEventState; // size = 0xC

// The notebook's alarm: play rings it on its day once the clock reaches its time.
typedef struct ScheduleAlarm {
    /* 0x0 */ uint8_t person; // SCHEDULE_ALARM_NONE when unset
    /* 0x1 */ uint8_t day; // 1 to 3, as SaveData.day
    /* 0x2 */ uint16_t time; // as SaveData.time, on the hour
} ScheduleAlarm; // size = 0x4

typedef struct SaveData {
    /* 0x0000 */ char unk_0000[0x4];
    /* 0x0004 */ uint8_t isNight;
    /* 0x0005 */ char unk_0005[0x3];
    /* 0x0008 */ int32_t timeSpeedOffset; // 0 or TIME_SPEED_INVERTED
    /* 0x000C */ int32_t day;
    /* 0x0010 */ int32_t totalDay;
    /* 0x0014 */ int32_t cutsceneIndex; // Play_Init takes nextCutsceneIndex; 0xFFF0 and up picks the scene layer, then it is 0
    /* 0x0018 */ uint16_t time; // 0x4000 is 6:00, 0xC000 is 18:00
    /* 0x001A */ char unk_001A[0x4];
    /* 0x001E */ uint8_t playerForm; // PLAYER_FORM_*
    /* 0x001F */ char unk_001F[0x113];
    /* 0x0132 */ uint16_t healthCapacity; // 0x10 a heart
    /* 0x0134 */ uint16_t health;
    /* 0x0136 */ char unk_0136[0x1];
    /* 0x0137 */ uint8_t magic; // 0x30 fills the single meter
    /* 0x0138 */ uint16_t rupees;
    /* 0x013A */ char unk_013A[0x4];
    /* 0x013E */ uint8_t magicAcquired; // the meter is drawn
    /* 0x013F */ uint8_t doubleMagicAcquired; // the meter is twice as long
    /* 0x0140 */ uint8_t doubleDefense; // the Great Fairy of Great Bay's (0x26DF70)
    /* 0x0141 */ char unk_0141[0x9];
    /* 0x014A */ EquipmentData equipment;
    /* 0x0174 */ uint8_t items[24]; // by slot; the mask slots follow
    /* 0x018C */ uint8_t masks[24];
    /* 0x01A4 */ char unk_01A4[0xC];
    /* 0x01B0 */ uint8_t ammo[11]; // by item id (docs/hud.md)
    /* 0x01BB */ char unk_01BB[0x31];
    /* 0x01EC */ uint32_t upgrades; // UPGRADE_WALLET_*
    /* 0x01F0 */ uint32_t questItems; // QUEST_*; bit 18: the Bombers' Notebook
    /* 0x01F4 */ uint8_t dungeonItems[10];
    /* 0x01FE */ int8_t dungeonKeys[9]; // by DUNGEON_INDEX_*; -1 none yet
    /* 0x0207 */ char unk_0207[0xFE1];
    /* 0x11E8 */ uint32_t scenesVisible[SCENES_VISIBLE_WORDS]; // a scene's map in play and on the Map screen: bit sceneNum % 32 of word sceneNum / 32 (Tingle's maps)
    /* 0x1204 */ char unk_1204[0x44];
    /* 0x1248 */ uint8_t weekEventReg[100]; // flag n is byte n / 8, bit n % 8
    /* 0x12AC */ char unk_12AC[0x234];
    /* 0x14E0 */ int8_t fishingPasses; // -1 before the first
    /* 0x14E1 */ char unk_14E1[0x2];
    /* 0x14E3 */ uint8_t instruments; // INSTRUMENT_*: the Gear screen shows it, with its mask held
    /* 0x14E4 */ ScheduleEventState scheduleEvents[64]; // by ScheduleEvent
    /* 0x17E4 */ char unk_17E4[0xC0];
    /* 0x18A4 */ uint16_t scheduleSteps[122]; // by ScheduleStep: SCHEDULE_STEP_*
    /* 0x1998 */ char unk_1998[0x2C];
    /* 0x19C4 */ uint16_t schedulePeople[28]; // by SchedulePerson: SCHEDULE_PERSON_*
    /* 0x19FC */ char unk_19FC[0x28];
    /* 0x1A24 */ ScheduleAlarm scheduleAlarm;
    /* 0x1A28 */ uint8_t itemGrid[20]; // the Items screen's cells, five to a row: an inventory slot
    /* 0x1A3C */ uint8_t maskGrid[24]; // the Masks screen's cells, six to a row
    /* 0x1A54 */ char unk_1A54[0x34];
} SaveData; // size = 0x1A88

// The final hours: from midnight of the last day, SaveData.day, until the moon falls at dawn.
#define FINAL_DAY 3
#define DAY_BEFORE_FIRST 0 // a cycle as it starts, until its dawn
#define CUTSCENE_NONE 0xFFEF
#define CUTSCENE_MOON_BROKEN 0xFFF7 // into Termina Field once Majora is beaten: the ending
#define SCENE_LAYER_MOON_BROKEN 8
#define ENTRANCE_TERMINA_FIELD 0x5400
#define CLOCK_TIME_DAWN 0x4000

// SaveData.instruments, which GearScreen_Fill reads with the transformation's mask.
#define INSTRUMENT_GORON_DRUMS 0x2
#define INSTRUMENT_ZORA_GUITAR 0x4
#define INSTRUMENT_DEKU_PIPES 0x8
// The frames GearScreen_Fill gives its cells' icons: the first of those with levels.
#define GEAR_FRAME_DEKU_PIPES 0x2D // then the drums and the guitar
#define GEAR_FRAME_SWORD 0x4A // plus the sword's number, from 1
#define GEAR_FRAME_SHIELD 0x4E // plus the shield's, from 1
#define GEAR_FRAME_FISHING_PASS 0x4E
#define GEAR_FRAME_QUIVER 0x50 // plus the level, from 1
#define GEAR_FRAME_BOMB_BAG 0x53
#define GEAR_FRAME_WALLET 0x56
#define GEAR_FRAME_REMAINS 0x59 // Odolwa's, then the three others'
#define GEAR_FRAME_NOTEBOOK 0x5D

// SaveData.questItems: the songs, in the song table's order from the Sonata of Awakening; the
// Song of Time is the seventh. The Goron Lullaby's intro has its own bit.
#define QUEST_REMAINS_ODOLWA 0
#define QUEST_REMAINS_GOHT 1
#define QUEST_REMAINS_GYORG 2
#define QUEST_REMAINS_TWINMOLD 3
#define QUEST_SONG_FIRST 6
#define QUEST_SONG_SONATA 6
#define QUEST_SONG_GORON_LULLABY 7
#define QUEST_SONG_NEW_WAVE 8
#define QUEST_SONG_ELEGY 9
#define QUEST_SONG_OATH 10
#define QUEST_SONG_TIME 12
#define QUEST_SONG_HEALING 13
#define QUEST_SONG_EPONA 14
#define QUEST_SONG_SOARING 15
#define QUEST_SONG_STORMS 16
#define QUEST_SONG_COUNT 12
#define QUEST_SONG_LULLABY_INTRO 24
#define QUEST_PICTOGRAPH 25 // a picture is kept in the box
#define QUEST_HEART_PIECES_SHIFT 28
#define QUEST_BOMBERS_NOTEBOOK 18
#define EQUIPPED_SWORD_MASK 0xF
#define EQUIPPED_SWORD_GILDED 0x3
#define EQUIPPED_SHIELD_MASK 0xF0
#define EQUIPPED_SHIELD_MIRROR 0x2 // shifted down by 4
#define MINIGAME_STATUS_ACTIVE 1
#define WEEK_EVENT_BOAT_ARCHERY 0x8 // weekEventReg byte, bit 0: B holds the bow (the boat's archery by 2S2H's name)
#define WEEK_EVENT_REGION_MAPS 0x23 // weekEventReg byte: bit n owns region n's map, the Map screen's loupe (docs/ui.md)
#define REGION_MAP_COUNT 6

// Where and how the player comes back into a scene (docs/save.md, "Respawn").
typedef struct RespawnData {
    /* 0x00 */ float pos[3];
    /* 0x0C */ int16_t yaw;
    /* 0x0E */ int16_t playerParams; // 0x0DFF at South Clock Town's owl statue
    /* 0x10 */ uint16_t entrance;
    /* 0x12 */ uint8_t room; // the room the scene loads first
    /* 0x13 */ uint8_t data;
    // The scene's flags that last until it is left: Play_VoidOut's (0x230EC8) copies of PLAY_TEMP_*.
    /* 0x14 */ uint32_t tempSwitchFlags;
    /* 0x18 */ uint32_t tempCollectFlags[2];
} RespawnData; // size = 0x20

#define RESPAWN_COUNT 8
#define RESPAWN_MODE_DOWN 0 // where a void out returns the player; flag 1, set by 0x230EC8
#define RESPAWN_MODE_RETURN 1 // where a grotto's exit does; flag 2
#define RESPAWN_PLAYER_PARAMS_DOWN 0x0DFF
#define PLAY_TEMP_SWITCH_FLAGS 0x22FC // u32
#define PLAY_TEMP_COLLECT_FLAGS 0x2314 // u32[2]
// The first of CommonData is the file, SaveWriter.buffer's size.
#define SAVE_FILE_SIZE 0x13618
// SaveFile_Load reads the file into the writer's buffer and copies it from there between these.
#define SAVE_FILE_LOAD_READ 0xC // ldr r0, [r0, #8], r0 and r4 the writer
#define SAVE_FILE_LOAD_READ_DONE 0x98
// PlayState.sceneNum of the bosses' rooms.
#define SCENE_LAST_BS 0x0B
#define SCENE_MITURIN_BS 0x1F
#define SCENE_INISIE_BS 0x36
#define SCENE_HAKUGIN_BS 0x44
#define SCENE_SEA_BS 0x5F
#define TIMER_COUNT 7
#define TIMER_MOON_CRASH 3

// The camera options' choices, in the order the Options screen steps through them.
#define CAMERA_INVERT_NONE 0
#define CAMERA_INVERT_Y 1
#define CAMERA_INVERT_X 2
#define CAMERA_INVERT_BOTH 3
#define VOLUME_LOWER 0
#define VOLUME_NORMAL 1
#define VOLUME_HIGHER 2

typedef struct CommonData {
    /* 0x00000 */ char unk_00000[0x8]; // start and scene
    /* 0x00008 */ SaveData save;
    /* 0x01A90 */ char unk_01A90[0x1A88];
    /* 0x03518 */ uint32_t entrance; // the scene's entrance in play; on load, where the file starts
    /* 0x0351C */ uint16_t statueEntrance; // where a statue save loads (docs/save.md)
    /* 0x0351E */ uint8_t statueSave; // the file was saved at a statue: its load resumes the cycle
    /* 0x0351F */ uint8_t targetHold; // the L-Targeting option: 1 Hold, 0 Switch (docs/ui.md "Options")
    /* 0x03520 */ uint8_t motionOff; // the Motion Controls option: 0 is on (docs/motion.md)
    /* 0x03521 */ uint8_t circlePadPro; // the Circle Pad Pro option: 1 Use; 0 also turns the free camera off
    /* 0x03522 */ char unk_03522[0x2];
    /* 0x03524 */ uint8_t firstPersonInvert; // the First-Person Camera option: CAMERA_INVERT_*
    /* 0x03525 */ char unk_03525[0x7];
    /* 0x0352C */ uint8_t swimInvert; // the Swimming Controls option: 1 inverts up and down
    /* 0x0352D */ uint8_t freeCameraInvert; // the Free Camera option: CAMERA_INVERT_*
    /* 0x0352E */ uint8_t volume; // the Adjust Volume option: VOLUME_*, applied by Audio_SetVolumeSetting
    /* 0x0352F */ char unk_0352F[0x11];
    /* 0x03540 */ uint8_t timerStates[TIMER_COUNT]; // 0 is off; a load clears them
    /* 0x03547 */ char unk_03547[0x14F];
    /* 0x03696 */ uint16_t minigameStatus; // MINIGAME_STATUS_*
    /* 0x03698 */ char unk_03698[0x6];
    /* 0x0369E */ uint16_t nextCutsceneIndex; // the next scene's SaveData.cutsceneIndex; CUTSCENE_NONE leaves it (docs/save.md "Scene layers")
    /* 0x036A0 */ char unk_036A0[0xFF78];
    /* 0x13618 */ int16_t fileNum;
    /* 0x1361A */ char unk_1361A[0x2];
    /* 0x1361C */ int32_t setup; // 1 on the title screen, 0 in play
    /* 0x13620 */ int32_t sceneLayer; // added to the entrance: 0 in ordinary play (docs/save.md "Scene layers")
    /* 0x13624 */ int32_t respawnFlag; // n > 0: the next scene load starts from respawn[n - 1], then it is 0
    /* 0x13628 */ RespawnData respawn[RESPAWN_COUNT];
    /* 0x13728 */ char unk_13728[0xD];
    /* 0x13735 */ uint8_t showTitleCard; // 0: the player's setup (0x14D5E0) names no place this time; then it is 1
    /* 0x13736 */ char unk_13736[0xA];
    /* 0x13740 */ uint8_t buttonStatus[9]; // by EQUIP_BUTTON_*: BUTTON_ENABLED or BUTTON_DISABLED, set every frame
    /* 0x13749 */ char unk_13749[0x1];
    /* 0x1374A */ uint16_t nextHudVisibility; // set for a frame when the HUD is asked to change
    /* 0x1374C */ uint16_t hudVisibility; // HUD_VISIBILITY_*
    /* 0x1374E */ uint16_t hudVisibilityTimer;
} CommonData;

typedef struct CutsceneContext {
    /* 0x000 */ char unk_000[0x20];
    /* 0x020 */ uint16_t frames;
    /* 0x022 */ char unk_022[0x23E];
    /* 0x260 */ void* script;
    /* 0x264 */ uint8_t state; // 2 while a script runs
} CutsceneContext;

// A cutscene script (.jdb), stored in its scene's _info.zsi. Its commands follow the header.
typedef struct CutsceneScript {
    /* 0x00 */ char magic[4]; // "\0BDJ"
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ char name[0x20];
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ uint8_t commandCount[4]; // s32, read a byte at a time: scripts may be unaligned
    /* 0x34 */ uint8_t endFrame[2]; // u16, read the same way
    /* 0x36 */ char unk_36[0x2];
} CutsceneScript; // size = 0x38

// Every command starts with this; its entries follow.
typedef struct CsCmdHeader {
    /* 0x0 */ uint8_t id[4]; // u32
    /* 0x4 */ uint8_t count[4]; // s32 entries; CS_CMD_CAMERA: bytes of data
} CsCmdHeader; // size = 0x8

typedef struct CsCmdText {
    /* 0x0 */ uint16_t textId; // CS_TEXT_NONE: no text
    /* 0x2 */ uint16_t startFrame;
    /* 0x4 */ uint16_t endFrame; // held here while the box is open
    /* 0x6 */ uint16_t type;
    /* 0x8 */ uint16_t altTextId1; // follows the first answer of a choice, or replaces textId (types 4 and 5)
    /* 0xA */ uint16_t altTextId2; // follows any other answer
} CsCmdText; // size = 0xC

typedef struct CsCmdActorCue {
    /* 0x00 */ uint16_t id;
    /* 0x02 */ uint16_t startFrame;
    /* 0x04 */ uint16_t endFrame;
    /* 0x06 */ char unk_06[0x2A];
} CsCmdActorCue; // size = 0x30

#define CS_CMD_TEXT 10
#define CS_CMD_CAMERA 90

// Command 90's camera (docs/cutscene.md "The camera's shots"): CutsceneCamera_UpdateSplines
// (0x1AD820) steps an interpolator for the eye and one for at through the command's points, a
// group of points (a shot) at a time.
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ int16_t curFrame;
    /* 0x06 */ int16_t waypoint; // in the group
    /* 0x08 */ int16_t groupCount; // the group's points
    /* 0x0A */ int16_t numEntries;
    /* 0x0C */ uint8_t group; // the group's first point
    /* 0x0D */ uint8_t type; // the group's interpolation; CS_CAM_GROUP_PENDING until it is read
    /* 0x0E */ char unk_0E[0xBA];
} CutsceneCameraInterp; // size = 0xC8

#define CS_CAM_GROUP_PENDING 8

typedef struct {
    /* 0x00 */ int16_t splineIndex;
    /* 0x02 */ int16_t cmdIndex; // the next spline's offset in the command's data
    /* 0x04 */ int16_t splineNeedsInit;
    /* 0x06 */ int16_t state;
    /* 0x08 */ int16_t nextSplineTimer;
    /* 0x0A */ int16_t updateSplineTimer;
    /* 0x0C */ int16_t duration;
    /* 0x0E */ char unk_0E[0x22];
    /* 0x30 */ CutsceneCameraInterp eyeInterp;
    /* 0xF8 */ CutsceneCameraInterp atInterp;
} CutsceneCamera; // size = 0x1C0 (at least)

extern CutsceneCamera sCutsceneCameraInfo; // 0x0078A8A4
// Actor cue lists: 100..149, 200 (the player), 201 and 450..599.
#define CS_CMD_ACTOR_CUE_FIRST 100
#define CS_CMD_ACTOR_CUE_COUNT 50
#define CS_CMD_PLAYER_CUE 200
#define CS_CMD_ACTOR_CUE_201 201
#define CS_CMD_ACTOR_CUE_EXTRA_FIRST 450
#define CS_CMD_ACTOR_CUE_EXTRA_COUNT 150
// Lists of 12-byte entries; every other list holds 8-byte entries.
#define CS_CMD_TRANSITION_GENERAL 155
#define CS_CMD_FADE_OUT_SEQ 156
#define CS_CMD_TIME 157
#define CS_CMD_RUMBLE 400
#define CS_CMD_601 601
#define CS_CMD_604 604
#define CS_CMD_END -1
#define CS_ENTRY_SIZE 8
#define CS_ENTRY_SIZE_WIDE 12

#define CS_TEXT_NONE 0xFFFF
#define CS_TEXT_TYPE_DEFAULT 0
#define CS_TEXT_TYPE_OCARINA_ACTION 2
#define CS_TEXT_TYPE_3 3 // a choice whose first answer shows altTextId1 and asks again
#define CS_TEXT_TYPE_BOSSES_REMAINS 4
#define CS_TEXT_TYPE_ALL_NORMAL_MASKS 5

typedef struct Vec3f {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ float z;
} Vec3f; // size = 0xC

typedef struct {
    int16_t x, y, z;
} Vec3s;

typedef struct PosRot {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ int16_t rot[3];
} PosRot; // size = 0x14
#define POS_ROT_YAW 0xE

// How an actor's model is placed (docs/actors.md); the N64 game's ActorShape, as far as it is read.
typedef struct ActorShape {
    /* 0x0 */ int16_t rot[3]; // the model's rotation; the player's yaw follows world.rot's
    /* 0x6 */ int16_t face;
    /* 0x8 */ float yOffset; // times scale.y, added to world.pos.y for the model by Actor_Draw
} ActorShape; // size = 0xC (at least)

// The start of every actor (docs/actors.md); the names are the N64 game's.
#define ACTOR_PLAYER 0 // Actor.id

typedef struct Actor {
    /* 0x000 */ int16_t id; // ACTOR_PLAYER, or the actor's own
    /* 0x002 */ uint8_t category; // ACTORCAT_*
    /* 0x003 */ int8_t room;
    /* 0x004 */ uint32_t flags;
    /* 0x008 */ PosRot home;
    /* 0x01C */ char unk_01C[0x8];
    /* 0x024 */ PosRot world;
    /* 0x038 */ int8_t csId; // its first scene of the cutscene manager's, or -1
    /* 0x039 */ char unk_039[0x3];
    /* 0x03C */ PosRot focus;
    /* 0x050 */ char unk_050[0x8];
    /* 0x058 */ Vec3f scale;
    /* 0x064 */ Vec3f velocity;
    /* 0x070 */ float speed;
    /* 0x074 */ float gravity;
    /* 0x078 */ float terminalVelocity;
    /* 0x07C */ void* wallPoly;
    /* 0x080 */ void* floorPoly; // the CollisionPoly under it
    /* 0x084 */ uint8_t wallBgId;
    /* 0x085 */ uint8_t floorBgId; // COLLISION_SCENE_BODY, or the dynamic one's
    /* 0x086 */ char unk_086[0x2];
    /* 0x088 */ float floorHeight;
    /* 0x08C */ char unk_08C[0x34];
    /* 0x0C0 */ ActorShape shape;
    /* 0x0CC */ char unk_0CC[0x40];
    /* 0x10C */ Vec3f prevPos; // world.pos before this frame's update
    /* 0x118 */ char unk_118[0x2];
    /* 0x11A */ uint16_t textId; // the message a check or a talk opens
    /* 0x11C */ char unk_11C[0x18];
    /* 0x134 */ struct Actor* next; // in its category's list
} Actor; // size = 0x138 (at least)

// One actor category's list (docs/actors.md).
typedef struct ActorListEntry {
    /* 0x0 */ int32_t length;
    /* 0x4 */ struct Actor* head;
    /* 0x8 */ char unk_8[0x4];
} ActorListEntry; // size = 0xC

// One limb's pose relative to its parent, as the update leaves it (docs/actors.md "Skeletons").
typedef struct SkelJoint {
    /* 0x00 */ float mtx[3][4];
    /* 0x30 */ uint32_t unk_30;
} SkelJoint; // size = 0x34

// An actor's skeleton (docs/actors.md "Skeletons"); the player's is at +0x334.
typedef struct SkelAnime {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ void* model; // what SkelAnime_DrawOpa queues
    /* 0x38 */ char unk_38[0x44];
    /* 0x7C */ uint8_t limbCount;
    /* 0x7D */ char unk_7D[0x3];
    /* 0x80 */ SkelJoint* jointTable; // limbCount joints, posed in the update, read by the draw
    /* 0x84 */ SkelJoint* unk_84; // a second joint table
} SkelAnime; // size = 0x88 (at least)

// The calls that queue a skeleton's model (r1 the SkelAnime), from the start of SkelAnime_DrawOpa
// and of SkelAnime_DrawOpaEx, which takes one more word from its caller.
#define SKELANIME_DRAW_OPA_QUEUE_CALL 0x48
#define SKELANIME_DRAW_OPA_EX_QUEUE_CALL 0x40

#define ACTORCAT_PLAYER 2
#define ACTORCAT_COUNT 12

// A CMAB material animation's file (docs/frame.md "Material animations"): the animation's block at
// `animOffset` from its start.
typedef struct CmabHeader {
    /* 0x00 */ char magic[4]; // "cmab"
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ uint32_t animOffset;
} CmabHeader;

typedef struct CmabAnim {
    /* 0x0 */ int32_t unk_0;
    /* 0x4 */ int32_t frameCount; // AnimPlayer_Step wraps or holds the frame here
} CmabAnim;

// A loaded CMAB, as an AnimPlayer holds it.
typedef struct CmabResource {
    /* 0x0 */ void* vtable;
    /* 0x4 */ CmabHeader* file;
} CmabResource;

// A material animation playing on a model (docs/frame.md "Material animations"), vtable 0x63BF00.
// AnimPlayer_Step adds `speed` to `frame`, wraps it at the animation's frame count when `loop` is
// set and holds it at the end otherwise; AnimPlayer_Update steps it when `autoStep` is set, then
// applies the frame to each target.
typedef struct AnimPlayer {
    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ void* model;
    /* 0x0C */ CmabResource* anim;
    /* 0x10 */ float frame;
    /* 0x14 */ float speed;
    /* 0x18 */ uint8_t loop;
    /* 0x19 */ uint8_t paused; // no step while set, nor while its group's bit is in 0x6A3A18
    /* 0x1A */ uint8_t done; // the frame reached the end
    /* 0x1B */ uint8_t autoStep;
    /* 0x1C */ uint8_t group;
    /* 0x1D */ char unk_1D[0x3];
    /* 0x20 */ void* targets[32];
    /* 0xA0 */ int32_t targetCount;
} AnimPlayer; // size = 0xA4

// A model's material animations, updated together by AnimPlayerList_Update.
typedef struct AnimPlayerList {
    /* 0x0 */ uint16_t count;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ AnimPlayer* players; // `count` of them
} AnimPlayerList;

// AnimPlayerList_Update's call of each player's AnimPlayer_Update (r0 the player), from its start.
#define ANIM_PLAYER_LIST_UPDATE_CALL 0x30
// Model_Update's call of its material animation's update through the player's vtable (r0 the
// player at the model's +0x98, r1 the method: AnimPlayer_Update for an AnimPlayer), from its start.
#define MODEL_UPDATE_MATERIAL_CALL 0x58

typedef struct ActorContext {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ ActorListEntry actorLists[ACTORCAT_COUNT];
} ActorContext; // size = 0xA0 (at least)

// A point seen from another (OLib_Vec3fDiffToVecGeo): pitch is the elevation, so positive is above.
typedef struct VecGeo {
    /* 0x0 */ float r;
    /* 0x4 */ int16_t pitch;
    /* 0x6 */ int16_t yaw;
} VecGeo; // size = 0x8

struct PlayState;

// A camera (docs/camera.md). Camera_Follow reads the eye back from eyeNext every update, so a turn
// of eyeNext around at is kept.
typedef struct Camera {
    /* 0x000 */ char unk_000[0x10];
    /* 0x010 */ float eyeRate; // Camera_Follow: the share of the way to eyeNext eye goes in x and z an update, half of it in y
    /* 0x014 */ int16_t yawRate; // Camera_Follow: the C-stick's turn this update, eased
    /* 0x016 */ int16_t pitchRate;
    /* 0x018 */ char unk_018[0x38];
    /* 0x050 */ Vec3f at;
    /* 0x05C */ Vec3f eye; // after collision
    /* 0x068 */ char unk_068[0xC];
    /* 0x074 */ Vec3f eyeNext; // before collision
    /* 0x080 */ char unk_080[0x20];
    /* 0x0A0 */ struct PlayState* play;
    /* 0x0A4 */ char unk_0A4[0xA4];
    /* 0x148 */ Vec3s inputDir; // the stick is read against its yaw
    /* 0x14E */ Vec3s camDir; // Camera_GetCamDirYaw (0x22DF84) reads its yaw
    /* 0x154 */ char unk_154[2];
    /* 0x156 */ int16_t setting; // an index of sCameraSettings
    /* 0x158 */ int16_t mode; // an index of the setting's cameraModes
    /* 0x15A */ char unk_15A[0x18];
    /* 0x172 */ int16_t animState; // the camera function's step
    /* 0x174 */ char unk_174[0x24];
} Camera; // size = 0x198

// Camera_Follow's eyeRate: 0.2 in its first update, then CAMERA_FOLLOW_RATE_STEP of the way on to
// CAMERA_FOLLOW_RATE_MOST after each.
#define CAM_MODE_NORMAL 0
#define CAM_MODE_TARGET_FRIEND 7
#define CAM_MODE_TARGET 9
#define CAM_MODE_TALK 11
#define CAM_MODE_TARGET_FOE 14
#define CAM_MODE_DEKU_FLOWER 15
#define CAM_MODE_FREE 31 // the C-stick's: Camera_Follow
#define CAMERA_FOLLOW_RATE_STEP 0.2f
#define CAMERA_FOLLOW_RATE_MOST 0.5f
// Camera_CheckCollision's (0x2BE010) in and out: the point, then what it hit.
#define CAMERA_COLLISION_SIZE 0x28
#define CAMERA_COLLISION_RADIUS 14.8f // Camera_Follow's

// Indices into sCameraFunctions (0x667D38), in the N64 order.
#define CAM_FUNC_SPEC9 70 // Camera_Special9 (0x470818), the room door camera

// Camera_Special9's animState when it has moved the eye to the door's far side.
#define CAM_SPEC9_ANIM_FAR_SIDE 2

// Camera_Update (0x180CC4) runs sCameraFunctions[sCameraSettings[setting].cameraModes[mode].funcIdx].
typedef struct {
    /* 0x00 */ int16_t funcIdx;
    /* 0x02 */ int16_t valueCnt;
    /* 0x04 */ void* values;
} CameraMode; // size = 0x8

typedef struct {
    /* 0x00 */ uint32_t validModes; // a bit a mode; one not here runs mode 0
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ CameraMode* cameraModes;
} CameraSetting; // size = 0xC

extern CameraSetting sCameraSettings[]; // 0x00667894

// The view the frame is drawn from (docs/camera.md "The view"), the N64 game's layout as far as
// it is known. Camera_Update ends with View_LookAt (0x184618) writing eye, at and up.
typedef struct View {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ float fovy; // degrees
    /* 0x1C */ float zNear;
    /* 0x20 */ float zFar;
    /* 0x24 */ float scale;
    /* 0x28 */ Vec3f eye;
    /* 0x34 */ Vec3f at;
    /* 0x40 */ Vec3f up;
} View; // size = 0x4C (at least)

#define CAMERA_COUNT 4

// Writes a built file to save<n>.bin as a job; SaveFile_UpdateWrite frees the job once done.
typedef struct SaveWriter {
    /* 0x00 */ void* job;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ void* buffer; // the file's 0x13618 bytes
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ int16_t state; // SAVE_WRITER_*
    /* 0x12 */ char unk_12[0x2];
} SaveWriter; // size = 0x14

#define SAVE_WRITER_IDLE 0
#define SAVE_WRITER_WRITING 2
// An entrance is scene << 9 | spawn << 4 | layer; a statue's entrance has layer 0.
#define ENTRANCE_LAYER_MASK 0xF
#define ENTRANCE_SCENE_SHIFT 9
// Clock Town's sections: East, West, North, South, the Laundry Pool.
#define ENTRANCE_SCENE_TOWN_FIRST 0x69
#define ENTRANCE_SCENE_TOWN_LAST 0x6D
#define ENTRANCE_SPAWN_SHIFT 4
#define ENTRANCE_SPAWN_MASK 0x1F // after the shift

// Where an entrance leads: the scene (gSceneTable's index; negative for some, whose absolute
// value is the scene) and its spawn (docs/save.md "Entrances").
typedef struct EntranceInfo {
    /* 0x0 */ int8_t scene;
    /* 0x1 */ int8_t spawn;
    /* 0x2 */ uint16_t flags;
} EntranceInfo; // size = 0x4

// An entrance's scene (entrance >> ENTRANCE_SCENE_SHIFT): its spawns, each a list by layer, and
// the scene's name (the N64's, "Z2_00KEIKOKU"); an unused one has no spawns and no name.
typedef struct SceneEntranceTableEntry {
    /* 0x0 */ int32_t spawnCount;
    /* 0x4 */ EntranceInfo** spawns;
    /* 0x8 */ const char* name;
} SceneEntranceTableEntry; // size = 0xC

#define ENTRANCE_SCENE_COUNT 0x70

// A screen fill faded in or out (docs/frame.md "Fades"), OoT3D's layout.
typedef struct {
    /* 0x0 */ uint8_t type;
    /* 0x1 */ uint8_t isDone;
    /* 0x2 */ uint8_t direction;
    /* 0x3 */ char unk_3;
    /* 0x4 */ uint8_t a; // the fill's colour, alpha first; TransitionFade_Draw skips a fill with alpha 0
    /* 0x5 */ uint8_t b;
    /* 0x6 */ uint8_t g;
    /* 0x7 */ uint8_t r;
    /* 0x8 */ uint16_t timer;
    /* 0xA */ char unk_A[0x2];
} TransitionFade; // size = 0xC

// The scene transition (docs/frame.md "Fades"): its instance, a TransitionFade while `draw` is
// TransitionFade_Draw.
typedef struct {
    /* 0x000 */ union {
        TransitionFade fade;
        char data[0x228];
    } instanceData;
    /* 0x228 */ void* init;
    /* 0x22C */ void* destroy;
    /* 0x230 */ void* update; // void (*)(void* instance, int32_t rate)
    /* 0x234 */ void* draw; // void (*)(void* instance)
    /* 0x238 */ void* start;
    /* 0x23C */ void* setType;
    /* 0x240 */ void* setColor;
    /* 0x244 */ void* setEnvColor; // null in some
    /* 0x248 */ void* isDone; // int32_t (*)(void* instance)
} TransitionContext; // size = 0x24C
#define TRANSITION_MODE_RUNNING 3 // PlayState.transitionMode while the instance runs

// One loaded object (the N64 game's ObjectEntry): Object_UpdateEntries (0x175A00) makes the id
// positive once its file read is done (docs/camera.md "Loads inside the scene skip").
typedef struct ObjectEntry {
    /* 0x00 */ int16_t id; // negative while its file loads
    /* 0x02 */ char unk_02[0xAA];
} ObjectEntry; // size = 0xAC

typedef struct ObjectContext {
    /* 0x0 */ uint8_t num;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ ObjectEntry slots[1]; // num of them
} ObjectContext; // size = 0xB0 (at least)

// File select's own game state, as far as FileSelect_LoadGame reads it. The beginning is every
// game state's (PlayState's).
typedef struct FileSelectState {
    /* 0x000 */ char unk_000[0x358];
    /* 0x358 */ SaveWriter saveWriter;
    /* 0x36C */ char unk_36C[0x5C];
    /* 0x3C8 */ int16_t fileNum; // the save<n>.bin to load
    /* 0x3CA */ char unk_3CA[0x2];
} FileSelectState; // size = 0x3CC (at least)

typedef struct PlayState {
    /* 0x0000 */ char unk_0000[0x30];
    /* 0x0030 */ uint32_t buttonsHeld; // pad bits; bit 12 passes through from the pad
    /* 0x0034 */ uint32_t buttonsPressed; // pressed this frame; bit 3 is Start
    /* 0x0038 */ char unk_0038[0x54];
    /* 0x008C */ uint32_t buttonsPressed2; // the notebook's list reads it ORed with buttonsPressed (docs/ui.md)
    /* 0x0090 */ char unk_0090[0x7C];
    /* 0x010C */ void* nextInit; // the game state that follows once running is 0, and its size
    /* 0x0110 */ uint32_t nextSize;
    /* 0x0114 */ char unk_0114[0x24];
    /* 0x0138 */ uint32_t frames; // the game state's ticks (counted by 0x10676C), from 0 again in a new scene
    /* 0x013C */ uint8_t running; // 0 ends this game state
    /* 0x013D */ char unk_013D[0xB];
    /* 0x0148 */ int16_t sceneNum;
    /* 0x014A */ char unk_014A[0xAE];
    /* 0x01F8 */ View view; // the eye is where the frame is drawn from (docs/actors.md)
    /* 0x0244 */ char unk_0244[0x1C0];
    /* 0x0404 */ int8_t viewUpdateCamera; // set: Play_Draw updates the active camera again, applies the view, clears it (0x15F5A8)
    /* 0x0405 */ char unk_0405[0x3];
    /* 0x0408 */ Camera mainCamera;
    /* 0x05A0 */ char unk_05A0[0x4C8];
    /* 0x0A68 */ Camera* cameraPtrs[CAMERA_COUNT]; // the main camera first
    /* 0x0A78 */ int16_t activeCamera; // the index of the camera the view follows
    /* 0x0A7A */ char unk_0A7A[0x32];
    /* 0x0AAC */ uint16_t paused; // PLAY_PAUSED_*: 1 a touch screen is up, the world drawn behind it
    /* 0x0AAE */ char unk_0AAE[0x1602];
    /* 0x20B0 */ ActorContext actorCtx;
    /* 0x2150 */ char unk_2150[0x2D8];
    /* 0x2428 */ CutsceneContext csCtx;
    /* 0x2690 */ char unk_2690[0x155C];
    /* 0x3BEC */ SaveWriter saveWriter; // a statue's save (docs/save.md)
    /* 0x3C00 */ char unk_3C00[0x4420];
    /* 0x8020 */ char msgCtx[0x62A];
    /* 0x864A */ uint16_t aButtonDoAction; // DO_ACTION_*: the A button's word (docs/hud.md)
    /* 0x864C */ char unk_864C[0x8];
    /* 0x8654 */ uint16_t bButtonDoActionActive; // the B button has a word (docs/hud.md)
    /* 0x8656 */ int16_t bButtonDoAction; // DO_ACTION_*: the B button's word
    /* 0x8658 */ int16_t tatlCalling; // TATL_CALL_*: her prompt is up (docs/hud.md "Tatl's call")
    /* 0x865A */ int16_t unk_865A; // nonzero: B's word and count are not drawn
    /* 0x865C */ char unk_865C[0x10];
    /* 0x866C */ uint16_t minigameAmmo; // B's count while CommonData.minigameStatus is active
    /* 0x866E */ char unk_866E[0x4];
    /* 0x8672 */ int16_t aButtonAlpha; // PlayActionIcon_Update fades the A button toward it; not run
    /* 0x8674 */ int16_t bButtonAlpha; // the B button's
    /* 0x8676 */ char unk_8676[0xDC2];
    /* 0x9438 */ ObjectContext objectCtx;
    /* 0x94E8 */ char unk_94E8[0x2D78];
    /* 0xC260 */ int8_t roomNum; // the room in play
    /* 0xC261 */ char unk_C261[0x287];
    /* 0xC4E8 */ uint16_t* exitList; // the scene's exits' entrances, by BgCheck_GetExitIndex less 1
    /* 0xC4EC */ char unk_C4EC[0x3D];
    /* 0xC529 */ int8_t transitionTrigger; // 20 requests a scene transition
    /* 0xC52A */ char unk_C52A[0x4];
    /* 0xC52E */ int16_t nextEntrance;
    /* 0xC530 */ char unk_C530[0x1];
    /* 0xC531 */ int8_t bButtonAmmoPlusOne; // from 2 on: the B button's count in a minigame, one more than are left
    /* 0xC532 */ char unk_C532[0x328];
    /* 0xC85A */ uint8_t transitionMode; // Play_Draw draws transitionCtx in 3 and 0xB
    /* 0xC85B */ char unk_C85B[0x5];
    /* 0xC860 */ TransitionContext transitionCtx;
    /* 0xCAAC */ TransitionFade transitionFadeFlash; // drawn by TransitionFade_Draw after the transition
} PlayState;

// PlayState.paused under Items, Masks and a Map screen with a map to show, which set it as they open: Play_Draw leaves the world out
// from 3 to 6 (0x15F574), and the screens' topDim shows the still picture in its place.
#define PLAY_PAUSED_WORLD 1
#define PLAY_PAUSED_STILL 3

// Play's still picture behind the Items and Masks screens (docs/ui.md "The screen step"), which
// PauseBackground_Start and PauseBackground_IsReady take.
#define PLAY_PAUSE_BACKGROUND 0x11010

// Play_Main's call of Play_Draw (docs/frame.md), from the function's start.
#define PLAY_MAIN_DRAW_CALL 0x160
// Graph_DrawFrame's call of the frame end (Graph_FrameEnd, docs/frame.md), from its start.
#define GRAPH_DRAW_FRAME_END_CALL 0xA04
// Player_Update's camera mode for flags3 PLAYER_STATE3_DEKU_FLOWER, from its start: the store that
// puts CAM_MODE_DEKU_FLOWER over the free camera (docs/camera.md "The mode the player asks for").
#define PLAYER_UPDATE_FLOWER_OVER_FREE 0x273C
// Its Math_StepToF of PLAYER_STEP_HEIGHT to 0 (docs/actors.md "The player's drawn height").
#define PLAYER_UPDATE_STEP_HEIGHT_FADE 0xBC
// Target_Draw's turn of the arrow (docs/actors.md "The target arrow"), from its start: its call of
// Matrix_RotateY with the angle in radians.
#define TARGET_DRAW_ARROW_TURN_CALL 0x828
// The arrow's turn each tick, in binary angles.
#define TARGET_ARROW_TURN_STEP 3000

// nn::gx's command list (docs/frame.md), OoT3D's layout: a buffer of PICA commands and the
// requests the frame end hands the GSP in order.
typedef struct {
    /* 0x00 */ uint32_t type; // the GSP GX command it becomes (docs/frame.md "Requests"), in the low byte
    /* 0x04 */ uint32_t args[6]; // nngx's encoding of its parameters, not the GSP command's
} GxRequest; // size = 0x1C

typedef struct {
    /* 0x00 */ uint32_t unk_00;
    /* 0x04 */ uint32_t buffer;
    /* 0x08 */ uint32_t bufferSize;
    /* 0x0C */ uint32_t usedBytes;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ GxRequest* requests;
    /* 0x1C */ uint32_t requestCapacity;
    /* 0x20 */ uint32_t requestCount;
    /* 0x24 */ char unk_24[0x20];
} GxCmdlist; // size = 0x44

typedef struct {
    /* 0x00 */ char unk_00[0x9C];
    /* 0x9C */ GxCmdlist* boundCmdlist; // the list nngxBindCmdlist (0x136A1C) bound, which draws append to
} NngxState;
extern NngxState gNngxState; // 0x007B2700

// nn::os::CriticalSection (docs/frame.md "The GSP interrupt lock"): enter 0x192D3C, leave 0x192D9C.
typedef struct {
    /* 0x00 */ int32_t event; // a light event: 1 free, -1 held, one lower for each thread waiting
    /* 0x04 */ uint32_t ownerTls; // the holding thread's TLS address
    /* 0x08 */ uint32_t count; // the holder's nested entries
} OsCriticalSection; // size = 0xC

// nngx's GSP interrupt dispatcher's lock, which its interrupt thread holds while it runs a callback.
extern OsCriticalSection gGspInterruptLock; // 0x007C0F50

// A soft sprite effect (docs/frame.md "Effects"), the N64 game's EffectSs in a 0x7C-byte record:
// dust, splashes, ripples, sparkles. Records sit in one table (sEffectSsInfo, 0x795B74: the table,
// a search index and the count) and on one of three circular lists through prev and next, each
// with a sentinel record: those in use, the free ones, and those waiting to release a model.
typedef struct EffectSs {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity; // EffectSs_UpdateAll adds accel to it, then it to pos, each tick
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ void* update; // run each tick by EffectSs_UpdateAll, in the update
    /* 0x28 */ void* draw; // void (*)(PlayState*, int32_t index), run by EffectSs_DrawAll
    /* 0x2C */ Vec3f vec;
    /* 0x38 */ char unk_38[0x8];
    /* 0x40 */ int16_t regs[13]; // the type's own, as the N64 game's rXxx names
    /* 0x5A */ uint16_t flags;
    /* 0x5C */ int16_t life; // counted down each tick; -1 free
    /* 0x5E */ uint8_t priority;
    /* 0x5F */ uint8_t type; // the N64 game's EffectSsType, EFFECT_SS_TYPE_MAX (0x27) free
    /* 0x60 */ char unk_60[0x10];
    /* 0x70 */ struct EffectSs* prev;
    /* 0x74 */ struct EffectSs* next;
    /* 0x78 */ int32_t index; // its place in the table
} EffectSs; // size = 0x7C

#define EFFECT_SS_TYPE_MAX 0x27
// Dust (the N64 game's EffectSsDust, type 0, update 0x4B5718): the torches' smoke, the steam over
// Snowhead's path, footstep dust. Its update works out the regs its draw reads each tick.
#define EFFECT_SS_DUST 0
#define EFFECT_SS_DUST_ALPHA (3 * 2) // rPrimColorA: up or down 64 a tick
#define EFFECT_SS_DUST_SCALE (9 * 2) // rScale, a step a tick

// The sentinels of the effects in use (EffectSs_Spawn links a new one before it, at the end;
// EffectSs_DrawAll draws from its next round to it), of the free records, and of those released
// in the update whose model is let go in the next.
extern EffectSs gEffectSsActive; // 0x00796244
extern EffectSs gEffectSsFree; // 0x007962C0
extern EffectSs gEffectSsReleased; // 0x0079633C

// The game's clock: the system tick count, set once a tick before the draw (0x120BE4,
// called from 0x129F7C) and returned by GameClock_Get (0x219D54). The countdowns' update in the HUD's
// draw (0x1B6E34, docs/frame.md "The countdowns") works out their time from it.
typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ uint64_t ticks; // 268111856 a second, about 8937062 a tick
} GameClock;
extern GameClock gGameClock; // 0x006B1E40

// CommonData.hudVisibility (docs/ui.md); the names are the N64 game's.
#define HUD_VISIBILITY_NONE 1
#define HUD_VISIBILITY_NONE_ALT 2
#define HUD_VISIBILITY_ALL 50

// The touch screen's screens (docs/ui.md); the values index gUiScreens.
#define UI_SCREEN_BLACK 0
#define UI_SCREEN_MAIN 1
#define UI_SCREEN_SCHEDULE 2 // the Bombers' Notebook
#define UI_SCREEN_GEAR 3
#define UI_SCREEN_ITEMS 4
#define UI_SCREEN_MAP 5
#define UI_SCREEN_MASKS 6
#define UI_SCREEN_OCARINA 7
#define UI_SCREEN_OPTIONS 8
#define UI_SCREEN_PRESENT_ITEM 9 // an item chosen for the person talked to
#define UI_SCREEN_PRESENT_MASK 10
#define UI_SCREEN_PRESENT_PHOTO 11
#define UI_SCREEN_FILE_SELECT 12
#define UI_SCREEN_TITLE 13
#define UI_SCREEN_LAP_TIME 14 // the Song of Double Time's hour
#define UI_SCREEN_RETURN_TO_START 15
#define UI_SCREEN_DROP_SPOT 16
#define UI_SCREEN_COUNT 17

// A screen's prompts over the touch screen (vtable 0x63CA00): the window, its buttons, and the
// black that dims the screen behind it (docs/ui.md "Title and file select").
typedef struct UiDialogLayout {
    /* 0x000 */ char unk_000[0x3B4];
    /* 0x3B4 */ struct UiWidget* window; // window_g
    /* 0x3B8 */ char unk_3B8[0x3C];
    /* 0x3F4 */ struct UiWidget* blackScreen; // black_screen_g, the touch screen's 320x240 from its top left
} UiDialogLayout; // size = 0x3F8 (at least)

// File select's list on the touch screen (vtable 0x63C7F4). Its groups and panes are found by name
// (UiLayout_FindWidget): start_g holds the Start page's btn_start_g, btn_copy_g, btn_delete_g and
// btn_option_g, each with bb_* panes holding its touch rect on screen as last drawn (left, top,
// right, bottom floats at +0x2C), what the game hit-tests; cursor_g holds
// their glows, cursor_start_g, cursor_copy_del_g (Copy's and Erase's) and cursor_option_g.
typedef struct FileSelectList {
    /* 0x000 */ char unk_000[0x6E4];
    /* 0x6E4 */ struct UiWidget* returnButton; // btn_return_l, at (0, 202)
} FileSelectList; // size = 0x6E8 (at least)

// The title's screen (docs/ui.md "Title and file select"): TitleScreen_Draw queues pressStart.
typedef struct TitleScreen {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ struct UiLayout* pressStart; // PRESS START, queue 5
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ struct UiLayout* touchBackground; // queue 4
} TitleScreen; // size = 0x20 (at least)

// File select's screen: FileSelectScreen_Draw queues each layout it holds.
typedef struct FileSelectScreen {
    /* 0x000 */ char unk_00[0x1C];
    /* 0x1C */ FileSelectList* files; // the touch screen's list, the file's Start, Copy and Erase, Return; queue 5
    /* 0x20 */ struct UiLayout* touchBackground; // queue 4
    /* 0x24 */ struct UiLayout* details; // the top screen's plate of the file under the cursor; queue 2
    /* 0x28 */ struct UiLayout* topBackground; // queue 0
    /* 0x2C */ struct UiLayout* titleBar; // "Select File" and the clock; queue 2
    /* 0x30 */ UiDialogLayout* dialogs; // the touch screen's prompts ("Saving...", yes and no); queue 5
    /* 0x34 */ char unk_34[0x588];
    /* 0x5BC */ uint8_t page; // FILE_SELECT_PAGE_*, set once the slide to it ends
    /* 0x5BD */ uint8_t nextPage; // the page being slid to, or page
    /* 0x5BE */ char unk_5BE[0x2];
    /* 0x5C0 */ int32_t file; // under the cursor, from 0
    /* 0x5C4 */ char unk_5C4[0x4];
    /* 0x5C8 */ int32_t startChoice; // FILE_START_CHOICE_*: the Start page's button under the cursor
    /* 0x5CC */ char unk_5CC[0x6];
    /* 0x5D2 */ uint8_t naming; // an empty file was chosen: FileSelectScreen_AskName comes next, and clears it
} FileSelectScreen; // size = 0x5D3 (at least)
#define FILE_SELECT_PAGE_FILES 0
#define FILE_SELECT_PAGE_START 1 // the file's Start, Copy, Erase and Options
#define FILE_SELECT_PAGE_COPY 2
// FileSelectScreen_AskName's call of the console's keyboard (Swkbd_Launch: started, SwkbdState, letters, its size), from
// its start, and what it reads of the answer.
#define FILE_SELECT_ASK_NAME_KEYBOARD_CALL 0x16C
#define SWKBD_STATE_RESULT 0x138 // SWKBD_RESULT_OK takes the name, any other goes back
#define SWKBD_STATE_TEXT_OFFSET 0x144 // of the text in the shared letters, in letters
#define SWKBD_RESULT_OK 2
#define FILE_NAME_LETTERS 8
#define FILE_START_CHOICE_START 0
#define FILE_START_CHOICE_COPY 1
#define FILE_START_CHOICE_OPTIONS 2
#define FILE_START_CHOICE_ERASE 3
// How far the cursor animation moves cursor_copy_del_g from Copy to Erase: their distance.
#define FILE_START_ERASE_CURSOR_SHIFT 104
// File select's Options screen: OptionsScreen_Draw queues each layout it holds; the function at
// 0x5A1E2C puts the cursor's root at its place for the plate chosen.
#define OPTIONS_CURSOR_PLACES 8
typedef struct OptionsScreen {
    /* 0x000 */ char unk_00[0xA];
    /* 0x00A */ uint8_t choice; // the plate chosen, an index of cursorPlaces
    /* 0x00B */ char unk_0B[0x5];
    /* 0x10 */ struct UiLayout* list; // the touch screen's option plates on two pages, their tabs, Return; queue 5
    /* 0x14 */ struct UiLayout* touchBackground; // queue 4
    /* 0x18 */ struct UiLayout* cursor; // the frame on the plate chosen, its root moved there; queue 5
    /* 0x1C */ struct UiLayout* topBackground; // queue 0
    /* 0x20 */ struct UiLayout* titleBar; // "Options" with the clock; queue 2
    /* 0x24 */ char unk_24[0x128];
    /* 0x14C */ Vec3f cursorPlaces[OPTIONS_CURSOR_PLACES]; // the cursor's root on each plate, both pages
} OptionsScreen; // size = 0x1AC (at least)
// The options' working copies, by plate: L-Targeting, First-Person Camera, Motion Controls,
// Swimming Controls, Adjust Volume, Circle Pad Pro, Free Camera; OptionsScreen_Init reads them from
// gCommonData and OptionsScreen_Commit writes them back.
#define OPTIONS_SCREEN_VALUES 0x13C
#define OPTIONS_SCREEN_VALUE_COUNT 7
// OptionsScreen_Draw's calls of LayoutDrawManager_Draw for the list and the cursor.
#define OPTIONS_SCREEN_DRAW_LIST_CALL 0xA8
#define OPTIONS_SCREEN_DRAW_CURSOR_CALL 0x100
#define OPTIONS_SCREEN_DRAW_TITLE_BAR_CALL 0x140
#define OPTIONS_SCREEN_VTABLE 0x0063A11C
#define OPTIONS_SCREEN_INIT_SLOT 7
#define OPTIONS_SCREEN_UPDATE_SLOT 8 // OptionsScreen_Update
// FileSelectScreen's vtable: its build (FileSelectScreen_Init) and its update.
#define FILE_SELECT_SCREEN_VTABLE 0x0063A550
#define FILE_SELECT_SCREEN_INIT_SLOT 7
// FileSelectScreen_Update's call of FileSelectScreen_UpdateStart, from its start.
#define FILE_SELECT_UPDATE_START_CALL 0x580

// PICA registers the game writes itself (gPicaCommandNext): a command is the value, then the
// header, the register in its low 16 bits and the bytes to write above.
#define PICA_COMMAND_ALL_BYTES 0x000F0000
#define PICA_REG_VIEWPORT_HALF_WIDTH 0x41 // a float of 7 bits' exponent and 16 of mantissa
#define PICA_REG_VIEWPORT_WIDTH_INVERSE 0x42 // of the half's; 23 bits of mantissa, from bit 1
#define PICA_REG_VIEWPORT_HALF_HEIGHT 0x43
#define PICA_REG_VIEWPORT_HEIGHT_INVERSE 0x44
#define PICA_REG_VIEWPORT_FROM 0x68 // x | y << 16
#define PICA_REG_SCISSOR_MODE 0x65 // 3 draws only inside
#define PICA_REG_SCISSOR_FROM 0x66 // x | y << 16, the framebuffer's own axes
#define PICA_REG_SCISSOR_TO 0x67
#define PICA_SCISSOR_INSIDE 3
// The target Graph_DrawTopScreen draws into: its framebuffer x runs up the top screen at two
// rows a line, its y leftwards across it; the pass sets its scissor to the whole target.
#define TOP_SCREEN_TARGET_WIDTH 480
#define TOP_SCREEN_TARGET_HEIGHT 400

typedef struct UiScreenContext {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* owner; // the game's system: the running game state at UI_OWNER_GAME_STATE
    /* 0x08 */ void* activeScreen; // the gUiScreens entry that is up
    /* 0x0C */ void* nextScreen; // the gUiScreens entry to change to, null once changed
    /* 0x10 */ uint8_t ready; // the next screen is loaded; the active one updates only with both
    /* 0x11 */ uint8_t open;
} UiScreenContext; // size = 0x12 (at least)
// A screen's vtable slots Game_Loop calls when it changes screens: the one left, the one come to.
#define UI_SCREEN_CLOSE_SLOT 12
#define UI_SCREEN_OPEN_SLOT 7
// The owner's running game state: the play state in play, whose input the screens read.
#define UI_OWNER_GAME_STATE 0x16C
// Game_Loop's load of activeScreen before the screen's update (docs/ui.md "The screen step").
#define GAME_LOOP_SCREEN_UPDATE 0x9C8

// The Items and Masks screens (gUiScreens[UI_SCREEN_ITEMS] and [UI_SCREEN_MASKS], docs/items.md).
// ItemScreen_DrawBase queues the parts both share, ItemScreen_Draw and MaskScreen_Draw the page and
// its cells.
typedef struct ItemScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ struct UiLayout* touchBackground; // queue 4
    /* 0x08 */ struct UiLayout* cursors[2]; // the frames on the cell under the cursor, queue 5
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ int8_t cursorColumn; // buttonColumn on the item buttons' column
    /* 0x19 */ int8_t cursorRow;
    /* 0x1A */ char unk_1A[0x2];
    /* 0x1C */ uint8_t cursorsShown; // bit n draws cursors[n]
    /* 0x1D */ char unk_1D[0x7];
    /* 0x24 */ struct UiLayout* titleBar; // the top screen's title and clock, queue 3
    /* 0x28 */ struct UiLayout* topDim; // over play on the top screen, queue 0
    /* 0x2C */ struct UiLayout* buttonIcons[4]; // in the item buttons' column, queue 5
    /* 0x3C */ char unk_3C[0x2C];
    /* 0x68 */ struct UiLayout* unk_68; // queue 5
    /* 0x6C */ char unk_6C[0x4];
    /* 0x70 */ struct UiLayout* unk_70; // queue 5 while unk_9E is set
    /* 0x74 */ char unk_74[0x2A];
    /* 0x9E */ uint8_t unk_9E;
    /* 0x9F */ uint8_t state; // ITEM_SCREEN_BROWSING while no item is moved
    /* 0xA0 */ char unk_A0[0x3];
    /* 0xA3 */ uint8_t buttonColumn; // 5 on Items, 6 on Masks
    /* 0xA4 */ char unk_A4[0x10];
    /* 0xB4 */ struct UiLayout* held[2]; // cells or icons being moved, drawn over the rest
    /* 0xBC */ char unk_BC[0x4];
    /* 0xC0 */ struct UiLayout* page; // grid, tabs, item buttons' column and Return, queue 5
    /* 0xC4 */ char unk_C4[0xC];
    /* 0xD0 */ struct UiLayout* cells[]; // 20 on Items, 24 on Masks, queue 5
} ItemScreen; // size = 0xD0 (at least)
// ItemScreen_Draw queues page then cells[0 to 19], MaskScreen_Draw page then cells[0 to 23], each
// after ItemScreen_DrawBase, which runs ItemScreen_DrawCursor (touchBackground, then cursors[n]
// while bit n of cursorsShown) and queues titleBar, topDim, unk_68, unk_70, buttonIcons and held.
#define ITEM_SCREEN_ITEM_CELLS 20
#define ITEM_SCREEN_MASK_CELLS 24
#define ITEM_SCREEN_BROWSING 2
// ItemScreen_ShowText's call of UiModel_Set, from its start: the large model of the item under the
// cursor, turning on the top screen (the system, a drawn item's id).
#define ITEM_SCREEN_SHOW_TEXT_MODEL_CALL 0x174
#define UI_MODEL_NONE 0x76
// ItemScreen_Update's calls of ItemScreen_StepColumn for Left and Right, from its start.
#define ITEM_SCREEN_UPDATE_LEFT_CALL 0x170
#define ITEM_SCREEN_UPDATE_RIGHT_CALL 0x1A8

// The Gear screen (gUiScreens[UI_SCREEN_GEAR], docs/ui.md "Gear"). GearScreen_Draw queues
// titleBar and picture on 2, touchBackground on 4, page on 5 and, while cursorShown, cursor on 5.
#define GEAR_CELL_EVENT_ITEM 0 // four: SLOT 5, 17, 59 and 58
#define GEAR_CELL_PICTOGRAPH 4
#define GEAR_CELL_WALLET 5 // no icon at the first wallet
#define GEAR_CELL_BOMB_BAG 6
#define GEAR_CELL_QUIVER 7
#define GEAR_CELL_SWORD 8
#define GEAR_CELL_SHIELD 9
#define GEAR_CELL_REMAINS 10 // four: Odolwa, Goht, Gyorg, Twinmold
#define GEAR_CELL_NOTEBOOK 14
#define GEAR_CELL_OCARINA 15
#define GEAR_CELL_DEKU_PIPES 16
#define GEAR_CELL_GORON_DRUMS 17
#define GEAR_CELL_ZORA_GUITAR 18
#define GEAR_CELL_FISHING_PASS 19
#define GEAR_CELL_HEART_PIECES 20
#define GEAR_CELL_COUNT 21
typedef struct GearScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ struct UiLayout* titleBar; // "Gear" and the clock
    /* 0x010 */ struct UiLayout* picture; // the top screen's pictograph
    /* 0x014 */ struct UiLayout* page; // the gear, the event items, Options and Return
    /* 0x018 */ struct UiLayout* touchBackground;
    /* 0x01C */ char unk_01C[0x114];
    /* 0x130 */ struct UiLayout* cursor; // its root carries its place
    /* 0x134 */ struct UiLayout* cells[GEAR_CELL_COUNT]; // ItemIconButtons; the heart pieces' is not one
    /* 0x188 */ char unk_188[0xC];
    /* 0x194 */ uint8_t state; // 2 once it takes input
    /* 0x195 */ uint8_t cursorCell; // GEAR_CELL_*
    /* 0x196 */ uint8_t cursorShown;
    /* 0x197 */ uint8_t openOnPictograph; // opens with the cursor on the box and its picture shown
} GearScreen; // size = 0x1A8

// Joker's Pictogram layout, the picture on the top screen: hidden while its player holds `hidden`
// (0x610FE4); 0x1B6D94 shows it and 0x1B6DD8 hides it.
typedef struct PictogramLayout {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ struct AnimPlayer* transition;
    /* 0x174 */ void* anims[4]; // shown, hidden, and the two without the slide
} PictogramLayout; // size = 0x184 (at least)

// The screens a talk opens to have an item, a mask or the pictograph chosen for a person
// (gUiScreens[UI_SCREEN_PRESENT_*], docs/ui.md "Choosing for a person"). They share ItemScreen's
// base up to cursorsShown.
#define PRESENT_ITEM_CELLS 20
#define PRESENT_ITEM_EXTRAS 4 // the column right of the grid: SLOT 5, 17, 59 and 58
#define PRESENT_MASK_CELLS 24
#define PRESENT_CHOOSING 2 // PresentItemScreen.state and PresentMaskScreen.state
#define PRESENT_PHOTO_CHOOSING 3 // PresentPhotoScreen.state
typedef struct PresentItemScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ struct UiLayout* touchBackground; // queue 4
    /* 0x008 */ struct UiLayout* cursors[2]; // queue 5
    /* 0x010 */ char unk_010[0x8];
    /* 0x018 */ int8_t cursorColumn; // 0 to 5, 5 the extras
    /* 0x019 */ int8_t cursorRow;
    /* 0x01A */ char unk_01A[0x4];
    /* 0x01E */ uint8_t chosen; // the slot chosen, 0xFF without one
    /* 0x01F */ char unk_01F[0x9];
    /* 0x028 */ struct UiLayout* page; // queue 5
    /* 0x02C */ char unk_02C[0x20];
    /* 0x04C */ struct UiLayout* extras[PRESENT_ITEM_EXTRAS]; // ItemIconButtons of the page
    /* 0x05C */ struct UiLayout* cells[PRESENT_ITEM_CELLS]; // ItemIconButtons, queue 5
    /* 0x0AC */ char unk_0AC[0x170];
    /* 0x21C */ uint8_t state; // 0 until the talk's box closes, 1 the page sliding in, 2 choosing
} PresentItemScreen; // size = 0x21D (at least)
typedef struct PresentMaskScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ struct UiLayout* touchBackground;
    /* 0x008 */ struct UiLayout* cursors[2];
    /* 0x010 */ char unk_010[0x8];
    /* 0x018 */ int8_t cursorColumn; // 0 to 5
    /* 0x019 */ int8_t cursorRow;
    /* 0x01A */ char unk_01A[0x4];
    /* 0x01E */ uint8_t chosen; // the mask's place + 0x18, 0xFF without one
    /* 0x01F */ char unk_01F[0x9];
    /* 0x028 */ struct UiLayout* page;
    /* 0x02C */ char unk_02C[0x24];
    /* 0x050 */ struct UiLayout* cells[PRESENT_MASK_CELLS]; // ItemIconButtons, queue 5
    /* 0x0B0 */ char unk_0B0[0x1B0];
    /* 0x260 */ uint8_t state; // as PresentItemScreen's
} PresentMaskScreen; // size = 0x261 (at least)
typedef struct PresentPhotoScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ struct UiLayout* touchBackground;
    /* 0x008 */ struct UiLayout* cursors[2];
    /* 0x010 */ char unk_010[0xE];
    /* 0x01E */ uint8_t chosen; // 0xD once given
    /* 0x01F */ char unk_01F[0x9];
    /* 0x028 */ struct UiLayout* page; // the picture and its buttons, queue 5
    /* 0x02C */ struct UiLayout* backdrop; // queue 4
    /* 0x030 */ char unk_030[0x18];
    /* 0x048 */ uint8_t state; // 0 the picture loading, 1 the talk's box, 2 the page, 3 choosing
} PresentPhotoScreen; // size = 0x49 (at least)

// The Song of Double Time's choice of the hour (gUiScreens[UI_SCREEN_LAP_TIME], docs/ui.md
// "Choosing the hour").
typedef struct LapTimeScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ struct UiLayout* titleBar; // the top screen's clock, queue 2
    /* 0x10 */ struct UiLayout* page; // queue 5
    /* 0x14 */ struct UiLayout* touchBackground; // queue 4
    /* 0x18 */ uint8_t stepped;
} LapTimeScreen; // size = 0x19 (at least)

// MapScreen.page beyond its widgets: the local map's floors, 0 or 1 where there is nothing to choose.
typedef struct MapPageLayout {
    /* 0x000 */ char unk_000[0x2C1];
    /* 0x2C1 */ uint8_t floorState; // 2 while the floor slider is used
    /* 0x2C2 */ char unk_2C2[0xE];
    /* 0x2D0 */ int32_t floorCount;
} MapPageLayout; // size = 0x2D4 (at least)

// MapScreen.info beyond its widgets.
typedef struct MapInfoLayout {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ uint8_t region; // a region is shown, X zooms out; 0: the whole of Termina
    /* 0x171 */ uint8_t zoomShown; // X zooms: the region's map is owned
} MapInfoLayout; // size = 0x172 (at least)

// The Map screen (gUiScreens[UI_SCREEN_MAP], docs/ui.md "Map screen"). MapScreen_Draw queues the
// touch backdrops on 4, page on 5 and info on 2, and draws the maps itself.
typedef struct MapScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x14];
    /* 0x018 */ struct UiLayout* page; // a MapPageLayout: the loupe or the arrows, A's button, the place name, Return
    /* 0x01C */ struct UiLayout* info; // a MapInfoLayout: the top screen's place name and X's prompt
    /* 0x020 */ struct UiLayout* titleBar; // the top screen's, on layout queue 2
    /* 0x024 */ char unk_024[0x72B];
    /* 0x74F */ uint8_t soarChosen; // the owl statue the Song of Soaring's arrow is at, 0 to 9
    /* 0x750 */ char unk_750[0xC];
    /* 0x75C */ float loupeX; // the touch point, x clamped to 244
    /* 0x760 */ float loupeY;
    /* 0x764 */ char unk_764[0x2A];
    /* 0x78E */ uint8_t soaring; // 1 while the Song of Soaring's choice is up, 0 on the ordinary map
    /* 0x78F */ uint8_t soarAsked; // 1 while it asks "Soar to ...?"
} MapScreen; // size = 0x79A (at least)
// Where MapScreen_UpdateSoaring has the statue nearest to a touch and compares it with soarChosen.
#define MAP_SCREEN_UPDATE_SOARING_TOUCH 0x460
#define MAP_SCREEN_UPDATE_SOARING_COLUMN 0x3F8 // where it takes the touch's column by 1.25, to the top screen's

// The Ocarina screen (gUiScreens[UI_SCREEN_OCARINA], docs/ocarina.md). OcarinaScreen_Draw queues
// touchBackground on 4, then on 5 playLayout on "Play your instrument" (a tail call), or listLayout
// and, while its animations are done, cursor (a tail call).
typedef struct OcarinaScreen {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ struct UiLayout* touchBackground;
    /* 0x10 */ struct UiLayout* playLayout; // the prompt, the notes' buttons, the list's button, Cancel
    /* 0x14 */ struct UiLayout* listLayout; // the staff, the songs, the instrument's button, Cancel
    /* 0x18 */ struct UiLayout* cursor; // on the song under it, its root carries its place
    /* 0x1C */ char unk_1C[0x24];
    /* 0x40 */ uint8_t playPage; // 1 on "Play your instrument", 0 on the song list
    /* 0x41 */ uint8_t turning; // the page's closing or the next one's opening animation runs
    /* 0x42 */ char unk_42[0x2];
    /* 0x44 */ int32_t songCursor; // the song list's entry, five to a row
} OcarinaScreen; // size = 0x48 (at least)

// The Bombers' Notebook (gUiScreens[UI_SCREEN_SCHEDULE], docs/ui.md "Bombers' Notebook").
// ScheduleScreen_Draw queues topBackground on 2, touchBackground on 4, runs drawTop and drawTouch,
// then queues titleBar on 2 and, while prompt is up, promptLayout on 2 over it. drawTop is one of
// ScheduleScreen_DrawList, _DrawTopA and _DrawTopB; drawTouch one of _DrawEntry, _DrawTouchA and
// _DrawTouchB.
typedef struct ScheduleScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ uint8_t view; // SCHEDULE_VIEW_*
    /* 0x00D */ char unk_00D[0x2];
    /* 0x00F */ uint8_t topOverlayShown; // _DrawTopA and _DrawTopB queue topOverlay
    /* 0x010 */ uint8_t touchOverlayShown; // with topOverlayShown and unk_59C, _DrawTouchA queues touchOverlay
    /* 0x011 */ char unk_011[0x4];
    /* 0x015 */ uint8_t topOverlay2Hidden; // _DrawTopB queues topOverlay2 and topOverlay while clear; the update counts overlayTimer down
    /* 0x016 */ char unk_016[0x2];
    /* 0x018 */ float overlayTimer; // down by the update's step to 0 while topOverlay2Hidden
    /* 0x01C */ uint32_t latch; // the update moves it to latched and clears it
    /* 0x020 */ uint32_t latched;
    /* 0x024 */ uint32_t latchedNew; // latched's bits not set the frame before
    /* 0x028 */ struct UiLayout* titleBar;
    /* 0x02C */ struct UiLayout* topBackground;
    /* 0x030 */ struct UiLayout* touchBackground;
    /* 0x034 */ struct UiLayout* list; // _DrawList, queue 2
    /* 0x038 */ struct UiLayout* topB; // _DrawTopB, queue 2
    /* 0x03C */ struct UiLayout* topA; // _DrawTopA, queue 2
    /* 0x040 */ struct UiLayout* entryPage; // _DrawEntry, queue 5
    /* 0x044 */ struct UiLayout* touchA; // _DrawTouchA, queue 5
    /* 0x048 */ struct UiLayout* touchB; // _DrawTouchB, queue 5
    /* 0x04C */ int32_t prompt; // 0xFF without one
    /* 0x050 */ char unk_050[0x4];
    /* 0x054 */ struct UiLayout* promptLayout;
    /* 0x058 */ uint8_t* promptState; // its byte at +8 set also keeps promptLayout queued
    /* 0x05C */ char unk_05C[0xC];
    /* 0x068 */ uint16_t* listItems; // the list's items, headings included: SCHEDULE_ITEM_*
    /* 0x06C */ char unk_06C[0x7];
    /* 0x073 */ uint8_t listCount; // listItems' count; none hides the list's cursor
    /* 0x074 */ char unk_074[0x160];
    /* 0x1D4 */ struct UiLayout* listCursor; // _DrawList, queue 2 order 1
    /* 0x1D8 */ char unk_1D8[0x7C];
    /* 0x254 */ int8_t listTop; // the item in the list's first row place, from -2
    /* 0x255 */ int8_t listIndex; // the item under the cursor, from 1
    /* 0x256 */ char unk_256[0x1];
    /* 0x257 */ uint8_t listMove; // the pad's move this frame: 1 up, 2 down, 3 a page up, 4 a page down
    /* 0x258 */ char unk_258[0x3];
    /* 0x25B */ uint8_t cursorsActive; // 1 while the list's and the entry's cursors show
    /* 0x25C */ char unk_25C[0x1C];
    /* 0x278 */ struct UiLayout* entryRows[6]; // _DrawEntry, queue 5 order 1
    /* 0x290 */ char unk_290[0x18];
    /* 0x2A8 */ struct UiLayout* entryIcons[6]; // _DrawEntry, queue 5 order 2
    /* 0x2C0 */ char unk_2C0[0x90];
    /* 0x350 */ struct UiLayout* entryCursor; // _DrawEntry, queue 5 order 3
    /* 0x354 */ char unk_354[0x1B4];
    /* 0x508 */ struct UiLayout* topOverlay; // queue 2
    /* 0x50C */ char unk_50C[0x8];
    /* 0x514 */ struct UiLayout* topOverlay2; // queue 2, while unk_59C
    /* 0x518 */ char unk_518[0x84];
    /* 0x59C */ int32_t unk_59C;
    /* 0x5A0 */ char unk_5A0[0x98];
    /* 0x638 */ uint8_t* dim; // its float at +0xD0 is _DrawTopA's and _DrawTopB's black's alpha
    /* 0x63C */ char unk_63C[0x74];
    /* 0x6B0 */ struct UiLayout* touchOverlay; // queue 5
    /* 0x6B4 */ char unk_6B4[0xDC];
    /* 0x790 */ void* updateTop[2]; // pointers to member functions, as drawTop: the update runs them
    /* 0x798 */ void* updateTouch[2];
    /* 0x7A0 */ void* drawTop[2]; // a pointer to member function: the function, then this's adjustment times 2
    /* 0x7A8 */ void* drawTouch[2];
} ScheduleScreen; // size = 0x7B0 (at least)
// ScheduleScreen_Draw draws only while its context's +4 points at an object whose +0x16C points at
// one with 4 in its byte at +0x13D.
#define SCHEDULE_DRAW_GATE_OWNER 0x4
#define SCHEDULE_DRAW_GATE_OBJECT 0x16C
#define SCHEDULE_DRAW_GATE_MODE 0x13D
#define SCHEDULE_DRAW_GATE_VALUE 4
// The gate's owner's float: the update's step, which it passes to UiLayout_Calc.
#define SCHEDULE_UPDATE_STEP 0x170
// SaveData.time the title bar shows while the clock is stopped: 6:00.
// What the notebook is to show when the game opens it (0x1B3DC0): entries of 8 bytes in the order
// shown, then the last one's index, -1 for none. Made at its first use, when gScheduleNewsMade's low bit is set.
typedef struct ScheduleNews {
    /* 0x00 */ uint8_t entries[8][8];
    /* 0x40 */ int16_t last;
} ScheduleNews; // size = 0x44
extern ScheduleNews gScheduleNews; // 0x006B7C58
extern uint8_t gScheduleNewsMade; // 0x006568B4
#define SCHEDULE_CLOCK_STOPPED_TIME 0x4000
#define SCHEDULE_SCREEN_VTABLE 0x0063A3BC
#define SCHEDULE_SCREEN_UPDATE_SLOT 8 // ScheduleScreen_Update
#define SCHEDULE_VIEW_EVENTS 0 // Event Notes: the list and the entry
#define SCHEDULE_VIEW_SCHEDULE 1 // Schedule: the days' table and the person's entry
// ScheduleScreen.listItems: an event, with its id in the low byte, or a heading.
#define SCHEDULE_ITEM_EVENT 0x1000
// Item i's row place in list is at y SCHEDULE_LIST_ROW_TOP + (i - listTop) * SCHEDULE_LIST_ROW_PITCH.
#define SCHEDULE_LIST_ROW_TOP -25
#define SCHEDULE_LIST_ROW_PITCH 38
// ScheduleScreen_ListShow's parts: everything, as a page move asks.
#define SCHEDULE_LIST_SHOW_ALL 0xFF
#define SCHEDULE_PROMPT_NONE 0xFF
#define SCHEDULE_PROMPT_CLOSING 0x8
// _DrawTopA's and _DrawTopB's black: func_00179AE8 (func_00175BE4's object, lane, rgba, order).
#define SCHEDULE_DIM_ALPHA 0xD0
#define SCHEDULE_DIM_LANE 4

// The notebook's data, rom:/layout/schedule/schedule.scd (docs/ui.md "The notebook's data").
typedef struct ScheduleEvent {
    /* 0x00 */ uint8_t stepCount;
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ uint8_t flags; // SCHEDULE_EVENT_DONE_LAST: done with its last step, else with every step
    /* 0x03 */ char unk_03[0x1];
    /* 0x04 */ uint16_t steps[8]; // ScheduleStep indices; 0xFF past stepCount
    /* 0x14 */ uint32_t title; // a message
} ScheduleEvent; // size = 0x18
typedef struct ScheduleStep {
    /* 0x00 */ uint8_t person; // SchedulePerson.code
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ uint32_t title;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ uint32_t place;
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ uint16_t start[3]; // by day: hour << 8 | minute; 0 when not that day
    /* 0x22 */ uint16_t end[3];
    /* 0x28 */ uint32_t description;
    /* 0x2C */ uint8_t flags; // SCHEDULE_STEP_DATA_*
    /* 0x2D */ char unk_2D[0x5];
    /* 0x32 */ uint8_t rewards[2]; // items; 0xFF none
    /* 0x34 */ char unk_34[0x10];
    /* 0x44 */ uint32_t heardDescription; // shown while only heard of
    /* 0x48 */ char unk_48[0xC];
    /* 0x54 */ uint32_t failedTitle;
    /* 0x58 */ uint32_t failedDescription;
} ScheduleStep; // size = 0x5C
typedef struct SchedulePersonStep {
    /* 0x00 */ uint8_t step; // 0xFF ends the list
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ uint8_t part; // 1, then 2 for a step's second bar
    /* 0x05 */ char unk_05[0x3];
} SchedulePersonStep; // size = 0x8
typedef struct SchedulePerson {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ uint8_t code; // SCHEDULE_PERSON_CODE_FIRST + the face's frame
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ uint32_t name;
    /* 0x08 */ uint32_t description;
    /* 0x0C */ SchedulePersonStep steps[8];
} SchedulePerson; // size = 0x4C
typedef struct ScheduleStepLinks {
    /* 0x00 */ uint8_t events[4]; // index + 1; 0 none
    /* 0x04 */ uint8_t people[4];
} ScheduleStepLinks; // size = 0x8
typedef struct ScheduleData {
    /* 0x00 */ void* file;
    /* 0x04 */ uint8_t* header; // "scd", version, then the three counts
    /* 0x08 */ ScheduleEvent* events;
    /* 0x0C */ ScheduleStep* steps;
    /* 0x10 */ SchedulePerson* people;
    /* 0x14 */ ScheduleStepLinks links[122]; // by step, from ScheduleData_Link
} ScheduleData;
extern ScheduleData gScheduleData; // 0x0072F060
#define SCHEDULE_EVENT_COUNT 64
#define SCHEDULE_STEP_COUNT 122
#define SCHEDULE_PERSON_COUNT 28
#define SCHEDULE_STEP_NONE 0xFF
#define SCHEDULE_EVENT_DONE_LAST 0x1
// ScheduleScreen + 0x6C: per list item, the step count, the step shown, then the steps 2 bytes apart.
#define SCHEDULE_SCREEN_ITEM_STEPS 0x6C
#define SCHEDULE_ITEM_STEPS_SIZE 0x12
#define SCHEDULE_STEP_DATA_KEPT 0x1 // stays done across cycles
#define SCHEDULE_STEP_DATA_HEARD_PLACE 0x2 // its place shows while only heard of
// SaveData.scheduleEvents[].flags
#define SCHEDULE_EVENT_STARTED 0x3
#define SCHEDULE_EVENT_DONE 0x10
#define SCHEDULE_EVENT_HEARD 0x80
#define SCHEDULE_EVENT_DONE_BEFORE 0x100
#define SCHEDULE_EVENT_DONE_SHOWN 0x400
// SaveData.scheduleSteps[]
#define SCHEDULE_STEP_KNOWN 0x1
#define SCHEDULE_STEP_HEARD_SHOWN 0x2 // with SCHEDULE_STEP_HEARD the entry shows it as heard of
#define SCHEDULE_STEP_STAMPED 0x4 // with SCHEDULE_STEP_DONE
#define SCHEDULE_STEP_FAILED_SHOWN 0x8 // with SCHEDULE_STEP_FAILED
#define SCHEDULE_STEP_OUTCOME 0x30
#define SCHEDULE_STEP_DONE 0x10
#define SCHEDULE_STEP_FAILED 0x20
#define SCHEDULE_STEP_DONE_BEFORE 0x40
#define SCHEDULE_STEP_HEARD 0x80
#define SCHEDULE_STEP_SHOWN 0x44 // the entry shows its title, place and description
#define SCHEDULE_STEP_FACE 0x4C // its row shows the person's face
// SaveData.schedulePeople[]: named, and on the days' table with bit 1 or 2 or SCHEDULE_PERSON_LISTED_TOO.
#define SCHEDULE_PERSON_NAMED 0x1
#define SCHEDULE_PERSON_LISTED 0x6
#define SCHEDULE_PERSON_LISTED_TOO 0x8
#define SCHEDULE_PERSON_CODE_FIRST 0x6C
#define SCHEDULE_FACE_NONE 0x46 // the face's frame of a step not known
#define SCHEDULE_ALARM_NONE 0xFF
// ScheduleScreen.listItems' kinds and headings, in the list's order.
#define SCHEDULE_ITEM_ONGOING 0x3000
#define SCHEDULE_ITEM_HEARD 0x5000
#define SCHEDULE_ITEM_DONE 0x9000
#define MESSAGE_SCHEDULE_ONGOING 0x5202
#define MESSAGE_SCHEDULE_HEARD 0x5203
#define MESSAGE_SCHEDULE_DONE 0x5204
#define MESSAGE_SCHEDULE_UNKNOWN 0x5207 // "???"

// gOcarinaListSongs: an entry's value less this is its row of gOcarinaSongButtons.
#define OCARINA_LIST_SONG_BASE 0x12
#define OCARINA_LIST_SONGS 14
#define OCARINA_SONG_BUTTONS_SIZE 9
// The songs' names alone, in docs/message.md's order (not the list's: the Lullaby's intro is tenth).
#define MESSAGE_ICON_CELL_TABLE 0xC // MessageIcon_Cell's literal: the table of cells, an int an icon
#define MESSAGE_SONG_NAMES 0x4E39
// A message's text is compiled into elements; the printer shows them over time (docs/message.md).
// An element calls the method of its control code on the printer.
typedef struct MessagePrinterVtbl {
    /* 0x00 */ void* character;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ void* instantOn; // code 0x27
    /* 0x18 */ void* instantOff; // code 0x28
    /* 0x1C */ void* delay; // code 0x29
} MessagePrinterVtbl; // size = 0x78

// The message window's printer (MessageWindow + 0x368).
typedef struct MessagePrinter {
    /* 0x00 */ MessagePrinterVtbl* vtable;
    /* 0x04 */ void* input; // asks the pad; null stops the update
    /* 0x08 */ void* listener;
    /* 0x0C */ void* elements; // the MessageSet being printed
    /* 0x10 */ float speed; // by language: 1 Japanese, 3 the others
    /* 0x14 */ int32_t speedIndex; // code 0x2D; 3 at the start
    /* 0x18 */ float printed; // characters due, in thirtieths
    /* 0x1C */ int32_t element; // the next element
    /* 0x20 */ int32_t character; // the next character in it
    /* 0x24 */ int32_t shown; // characters printed
    /* 0x28 */ char unk_28[0x24];
    /* 0x4C */ float delay; // seconds left of a code 0x29
    /* 0x50 */ uint8_t state; // MESSAGE_PRINTER_*
    /* 0x51 */ char unk_51[0x1];
    /* 0x52 */ uint8_t instant; // the rest of the box prints in this update
    /* 0x53 */ uint8_t choice; // code 0x2F
    /* 0x54 */ char unk_54[0x8];
} MessagePrinter; // size = 0x5C

#define MESSAGE_PRINTER_IDLE 0
#define MESSAGE_PRINTER_PRINTING 1
#define MESSAGE_PRINTER_WAIT_KEY 2 // code 0x31: A for the next box
#define MESSAGE_PRINTER_DELAY 3
#define MESSAGE_PRINTER_END_WAIT 4 // code 0x2B: the message's last box
#define MESSAGE_PRINTER_CHOICE 5
#define MESSAGE_PRINTER_DONE 12

// The message window (gMessageObject): its printer.
#define MESSAGE_WINDOW_PRINTER 0x368
// MessageMgr_Get's manager (docs/message.md): its language, its window (gMessageObject), the
// window's message set, which UiWidget_SetMessage parses every message into, and its message id.
#define MESSAGE_MGR_LANGUAGE 0x28
#define MESSAGE_MGR_WINDOW 0x2C
#define MESSAGE_MGR_SET 0x38
#define MESSAGE_MGR_TEXT_ID 0x70
// The window's state, 0 while it is closed, and its message, which MessageWindow_SetText takes. The
// message and the text state (+0x364) are not set until the window first opens (0x1CCFE4).
#define MESSAGE_WINDOW_STATE 0x3DC
#define MESSAGE_WINDOW_TEXT_ID 0x3F4

// MessageMgr_DrawWindow queues the window (MESSAGE_MGR_WINDOW), a layout whose root is the box's
// middle (200, 195 in play), on queue 3, then falls into LayoutDrawManager_Draw with the Telop.

// The message object's ocarina mode word, and its value in free play.
#define MESSAGE_OCARINA_MODE 0x42C
#define MESSAGE_OCARINA_MODE_FREE_PLAY 0xD
// Message_UpdateOcarina's modes, the N64 game's message modes by number: a played song is played back
// with its name (0x13 to 0x16), then 0x17 and 0x18 end the ocarina and let the song act.
#define MESSAGE_OCARINA_MODE_PLAY_BACK 0x13
#define MESSAGE_OCARINA_MODE_PLAYED_BACK 0x17
// A lesson: the teacher is about to play, and plays; from 0x1B on the player repeats it.
#define MESSAGE_OCARINA_MODE_TEACHER 0x19
#define MESSAGE_OCARINA_MODE_TEACHER_PLAYS 0x1A
#define MESSAGE_PLAY 0x444 // PlayState*
// Offsets in PlayState of the message part's ocarina words, u16 each.
#define PLAY_OCARINA_SONG 0x8364 // OCARINA_SONG_*, the song played
#define PLAY_OCARINA_MODE 0x8366
#define PLAY_OCARINA_ACTION 0x8368
#define PLAY_OCARINA_MODE_ACTIVE 1
#define OCARINA_ACTION_FREE_PLAY 0x1
// The player plays the song table's first song after its teacher; the others follow.
#define OCARINA_ACTION_PROMPT_FIRST 0x12
#define OCARINA_ACTION_FREE_PLAY_DONE 0x32
#define OCARINA_ACTION_38 0x38
#define OCARINA_ACTION_38_DONE 0x39
#define OCARINA_SONG_ELEGY 3
#define OCARINA_SONG_TIME 6
#define OCARINA_SONG_SOARING 9

// A scene's collision header and its polygons, as BgCheck_Allocate(context, play, header) takes them
// (docs/formats/scene_files.md).
#define COLLISION_VERTEX_COUNT 0x0E // u16
#define COLLISION_POLYGON_COUNT 0x10 // u16
#define COLLISION_VERTICES 0x18 // s16[3] each
#define COLLISION_POLYGONS 0x1C
#define COLLISION_VERTEX_MASK 0x1FFF
#define COLLISION_POLYGON_SIZE 0x14
#define COLLISION_SCENE_BODY 0x32 // N64's BGCHECK_SCENE: the scene's own polygons, by BgCheck_GetExitIndex
// SurfaceType_GetConveyorSpeed(context, polygon, body), 0 for none and up to 3, is bits 18 to 20 of a
// surface type's second word, the direction the six above. The ground of most exits pushes toward its
// exit at 3 (the player's push is the float at +0x11EEC).
#define COLLISION_POLYGON_CORNERS 0x2 // u16[3], flags over the mask
#define COLLISION_POLYGON_NORMAL 0x8 // s16[3]
#define COLLISION_POLYGON_DISTANCE 0x10 // float
// BgCheck_Allocate's budget for a scene's static collision (docs/formats/scene_files.md).
#define BGCHECK_SUBDIV_OVERLAP 50
#define BGCHECK_SUBDIV_MIN 150
#define BGCHECK_LOOKUP_SIZE 6
#define BGCHECK_SSNODE_SIZE 4
#define BGCHECK_SSNODE_NULL 0xFFFF
#define BGCHECK_POLY_ID_MAX 0x7FFF
#define BGCHECK_DYNA_POLY_SIZE 20
#define BGCHECK_DYNA_VTX_SIZE 6
#define BGCHECK_CONTEXT_SIZE 0x1600
#define BGCHECK_MEMSIZE 0x40000
// The scenes of sBgCheckSpotScenes.
#define BGCHECK_SPOT_SUBDIV_XZ 32
#define BGCHECK_SPOT_SUBDIV_Y 8
#define BGCHECK_SPOT_DYNA_NODES 1000
#define BGCHECK_SPOT_DYNA_POLYS 512
#define BGCHECK_SPOT_DYNA_VTX 512
// Every other scene; sBgCheckSceneDyna and sBgCheckSceneSubdiv name the exceptions.
#define BGCHECK_SUBDIV_XZ 16
#define BGCHECK_SUBDIV_Y 4
#define BGCHECK_DYNA_NODES 1000
#define BGCHECK_DYNA_POLYS 600
#define BGCHECK_DYNA_VTX 600

#define BGCHECK_SPOT_SCENE_COUNT 1
#define BGCHECK_SCENE_DYNA_COUNT 1
#define BGCHECK_SCENE_SUBDIV_COUNT 3

typedef struct BgCheckSceneDyna {
    /* 0x00 */ int16_t sceneId;
    /* 0x02 */ int16_t polyNodesMax;
    /* 0x04 */ int16_t polyListMax;
    /* 0x06 */ int16_t vtxListMax;
} BgCheckSceneDyna; // size = 0x8

typedef struct BgCheckSceneSubdiv {
    /* 0x00 */ int16_t sceneId;
    /* 0x02 */ int16_t subdivAmount[3];
    /* 0x08 */ int32_t nodeListMax;
} BgCheckSceneSubdiv; // size = 0xC

extern int16_t sBgCheckSpotScenes[BGCHECK_SPOT_SCENE_COUNT]; // 0x0065C330
extern BgCheckSceneDyna sBgCheckSceneDyna[BGCHECK_SCENE_DYNA_COUNT]; // 0x0065C332
extern BgCheckSceneSubdiv sBgCheckSceneSubdiv[BGCHECK_SCENE_SUBDIV_COUNT]; // 0x0065C3EC

// Scene files by scene id.
#define SCENE_TABLE_COUNT 117

typedef struct SceneTableEntry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ char infoPath[0x34];
    /* 0x3C */ char archivePath[0x34];
} SceneTableEntry; // size = 0x70

extern SceneTableEntry gSceneTable[SCENE_TABLE_COUNT]; // 0x0069B340
// Entrance scenes by entrance >> ENTRANCE_SCENE_SHIFT (docs/save.md "Entrances").
extern SceneEntranceTableEntry gSceneEntranceTable[ENTRANCE_SCENE_COUNT]; // 0x0069FB44
// The message that names each entrance scene on a file's plate (docs/save.md "Entrances").
extern const s16 gEntrancePlaceTexts[ENTRANCE_SCENE_COUNT]; // 0x00620808

// A file read in the background (docs/formats/scene_files.md "How a room comes in"): made by
// FileJob_Create(path), given to gFileJobs by FileJobs_Submit, polled at FILE_JOB_DONE, ended by
// FileJob_Delete, which leaves the file.
extern char gFileJobs[]; // 0x006F8178
extern char gGameHeap[]; // 0x0072F7F0: Heap_Alloc(heap, size, tag), Heap_Free(heap, memory)
// A freed file stays as a cache (its block's count at -0x14 is 0) until an allocation finds no
// place: then Heap_ReclaimUnused(heap, size) fills the unused ones with 0xDE one after another until
// one of `size` is free. Under the lock below.
#define HEAP_LOCK 0x58 // Lock *: Lock_Enter, Lock_Leave
#define FILE_JOB_RESULT 0x8 // s32, negative for a file not read
#define FILE_JOB_KEY 0xC // FILE_JOB_KEY_ROOM | room << 20 | scene for a room
#define FILE_JOB_KEY_ROOM 0x30000000
#define FILE_JOB_DONE 0x18 // s8
#define FILE_JOB_DATA 0x14 // the file, on gGameHeap
// What a scene's start puts in PlayState and its commands change (docs/formats/scene_files.md "A scene
// put in play beside another").
#define PLAY_ARENA 0x114 // the collision takes its memory down from PLAY_ARENA_TAIL
#define PLAY_ARENA_TAIL 0x120
#define PLAY_SCENE_FILE 0x154
#define PLAY_SCENE_ARCHIVE_FILE 0x158 // its _info.gar
#define PLAY_SCENE_ARCHIVE 0x15C // Archive_Init's
#define ARCHIVE_SIZE 0x9C
#define PLAY_ACTOR_COUNT 0xC4CC // s16: the actor update starts as many of the list and negates it
#define PLAY_ACTOR_LIST 0xC4DC // ACTOR_ENTRY_SIZE each
#define PLAY_SPAWN 0xC858 // u8
// The scene's lists, emptied as a scene starts since not every file has a command for each.
#define PLAY_CUTSCENE_COUNT 0x2428 // u8, of command 0x17; the list is at 0x2698
#define PLAY_DOOR_COUNT 0xC424 // u8, the transition actors of command 0x0E; the list is at 0xC428
#define PLAY_LINK_ENTRY 0xC4D8 // ACTOR_ENTRY_SIZE, where the scene's spawn puts Link (command 0x00)
#define PLAY_ENTRANCES 0xC4E4 // command 0x06's: u8 spawn and room by PLAY_SPAWN
#define PLAY_PATHS 0xC4EC // command 0x0D's, 8 bytes each
#define PLAY_SCENE_PATHS 0xCABC // SceneTableEntry.infoPath of the scene
#define PLAY_STARTING 0xCCA4 // s32, raised while a start runs scene commands: what they load comes in by jobs
// EnTest4_Init's read of its Actor.csId (docs/actors.md "Day and night").
#define EN_TEST4_INIT_CS_ID 0x20
// u8 each, set by an actor there is only one of as it starts: another one goes at once. Kafei
// (En_Test3) has 0xCD4E, who turns night into day (En_Test4) 0xCD5E. All 0 as a scene starts.
#define PLAY_ONLY_ONES 0xCD4C
#define PLAY_ONLY_ONES_SIZE 0x14
// u8, set as it starts by someone of South Clock Town (0x431A84) for another (0x2BA794), and 0 as a
// scene starts. Not all around it is: 0xCD86, 0xCDA2, 0xCDA6, 0xCDDA and 0xCDEA start as other values.
#define PLAY_OTHER_IS_THERE 0xCD84
// u32 each, two kinds of people who count themselves as they start (0x3624FC, 0x39DA40): a u16 number
// and a u8 that is 1 until the first. What they are as a scene starts.
#define PLAY_COUNTED_ONES 0xCD94
#define PLAY_COUNTED_ONES_START 0x00010000 // the number first
#define PLAY_COUNTED_OTHERS 0xCD98
#define PLAY_COUNTED_OTHERS_START 0x00000001 // the u8 first
// The prints people leave on sand and snow, each until it has faded: placed as they are made, in
// the matrix they are drawn with and once more as a place. Up to PlayState.saveWriter.
// The scene's lights (command 0x0F): u8 count, and a pointer to that many, one for each time of day
// and weather, which the time's light is mixed from in each update. Clock Town's sections have 29.
#define PLAY_LIGHT_COUNT 0x87F4
#define PLAY_LIGHTS 0x87F8
#define SCENE_LIGHT_SIZE 0x20
#define SCENE_LIGHT_TRIPLES 0x15 // s8 or u8 [7][3]: ambient, a second one, towards light 1 (s8), its
                                 // colour, towards light 2 (s8), its colour, the fog's colour
#define SCENE_LIGHT_FOG_NEAR 0x16 // u16: how fast lights change in the upper 6 bits, where fog begins below
#define SCENE_LIGHT_FOG_FAR 0x18 // f32
#define SCENE_LIGHT_Z_FAR 0x1C // f32
#define PLAY_FOOTPRINTS 0x27E0
#define FOOTPRINT_COUNT 64
#define FOOTPRINT_SIZE 0x50
#define FOOTPRINT_MATRIX 0x0 // 3 by 4, the place in each row's last
#define FOOTPRINT_ACTOR 0x30 // whose it is, 0 for an entry not in use
#define FOOTPRINT_PLACE 0x34
#define COLLISION_SIZE 0x1600 // the whole of PLAY_COLLISION, its lists in the arena
#define FILE_JOB_SIZE 0x10 // of the file
#define FILE_JOB_KEY_OBJECT 0x40000000 // | id
extern char gObjectTable[]; // 0x006927E4: each object's path, OBJECT_PATH_SIZE each
#define OBJECT_PATH_SIZE 0x34
#define OBJECT_ENTRY_DATA 0x4 // in ObjectEntry
#define OBJECT_ENTRY_FILE_SIZE 0x8
#define OBJECT_ENTRY_JOB 0xC // while its file loads
#define OBJECT_ENTRY_ARCHIVE 0x10 // ARCHIVE_SIZE
extern void* gSceneCommandHandlers[0x20]; // 0x00692758: int32_t (*)(char* file, PlayState*, char* command)
#define SCENE_COMMAND_COLLISION 0x03
#define SCENE_COMMAND_KEEP 0x07 // +4 the object every person of the scene may use, 0 for none
#define OBJECT_FIELD_KEEP 2
#define SCENE_COMMAND_OBJECTS 0x0B // +1 the count, +4 s16 ids
#define OBJECT_CTX_PERSISTENT 0x1 // u8: the first slots, which no room's list changes
#define ACTOR_OBJECT_SLOT 0x1E // s8
// How an actor is drawn, and its fade (docs/actors.md "Fading").
#define ACTOR_FLAG_DRAWN_WHOLE 0x20 // Actor.flags: drawn wherever the view is, and whole whatever its fade
#define ACTOR_DRAW_FLAGS 0x20 // u8
#define ACTOR_DRAW_FADES 0x08
#define ACTOR_DRAW_STATE 0x17C // what its models' materials are drawn with
#define ACTOR_FADE 0x1EE // u8: updates in view, up to the length
#define ACTOR_FADE_LENGTH 0x1EF // u8, 0 for 10
#define ACTOR_FADE_HELD 0x1F0 // u8: not 0, Actor_DrawAll does not take it as whole
// MaterialDraw_Apply's and MaterialQueue_Apply's hand-over of a material's blending (docs/actors.md "Fading"), from their
// starts: `mov r0, r2` before the call of 0x167AB8 with the command buffer and the blending.
#define MATERIAL_DRAW_BLEND 0x64
#define MATERIAL_QUEUE_BLEND 0x9C
#define MATERIAL_DRAWER_STATE 0x10 // the draw state, in the object of either
#define MATERIAL_BLEND_SIZE 0x1C
#define MATERIAL_BLEND_ON 0x4          // u8
#define MATERIAL_BLEND_SOURCE 0x6      // u8 each: the PICA's factors, colour's source and target, alpha's source and target
#define MATERIAL_BLEND_EQUATION 0xA    // u8 each: colour's, alpha's
#define MATERIAL_BLEND_COLOUR 0xC      // RGBA8, the constant of the factors 10 to 13
#define DRAW_STATE_COLOURS 0x4 // u8 in the draw state: a bit for each colour set in place of the materials' own
#define ACTOR_ENTRY_SIZE 0x10 // a room's list, command 1: s16 id and flags first
#define SCENE_COMMAND_ACTORS 0x01 // +1 the count
#define ACTOR_ENTRY_ID_MASK 0x1FFF
// ActorContext's flags of the scene in play, and where CommonData keeps each scene's.
#define ACTOR_CTX_HALF_DAY 0xC // u16: the half day the last list was started for; whoever is also there then is not started again
#define ACTOR_CTX_SWITCHES 0x244 // u32[4], the last two gone with the scene
#define ACTOR_CTX_CHESTS 0x254
#define ACTOR_CTX_CLEARED 0x258
#define ACTOR_CTX_CLEARED_TEMP 0x25C
#define ACTOR_CTX_COLLECTED 0x260 // u32[4], the last three gone with the scene
#define ACTOR_CTX_TARGET_PLACE 0x120 // Vec3f, where Tatl hovers
#define ACTOR_CTX_TATL_HOVERS 0x158 // Actor*, what she hovers over by herself (a sign, a person), or null
#define PLAY_STRAY_FAIRY_NEAR 0x20B5 // u8 in the play state; the Great Fairy's Mask's hair floats
#define STRAY_FAIRY_NEAR 0x08
#define PLAY_CHECK_HAIR_STILL 0x12 // Play_CheckPlayer: the mask's hair is not stepped
#define COMMON_SCENE_FLAGS 0x13764 // by Play_GetOriginalSceneNum
#define SCENE_FLAGS_SIZE 0x14 // u32 chests, switches[2], cleared, collected
#define CAMERA_PLAYER_PLACE 0xA8 // PosRot, where he was at the camera's last update
// PlayState's rooms, 0x64 bytes each: the one in play at +0xC260, the one gone through last after it.
// Play_Draw draws and lights both (Room_Draw), whether the second has a number or not; Room_Release
// empties one and frees it two updates on. A scene of one room leaves the second empty.
#define PLAY_PREV_ROOM 0xC2C4
#define ROOM_SIZE 0x64
#define ROOM_MESH 0xC // the mesh command's header
#define ROOM_MODEL_COUNT 0x7 // u8; there is place for one model
#define ROOM_FILE 0x10
#define ROOM_MODEL 0x14
#define ROOM_DRAWN 0x18 // ModelScene_Add's
// What a model has in its room, from ROOM_MODEL: the two above and, from +0xC, five lists of animation
// players, each a u16 count and the players. Room_Release gives all of it to PlayState's queue and
// empties only the two here; Room_InitAnims empties the players and not the counts, and in a scene
// without animations makes no lists, so a count left there is then one of no players.
#define ROOM_MODEL_SIZE 0x44
// A model file (CMB, version 10), its chunks by their offsets in it. A room in play has its offsets
// made addresses; one just read has them as they are here.
#define CMB_SKELETON_MESHES 0x34
#define CMB_VERTICES 0x3C
#define CMB_INDICES 0x40
#define CMB_COUNT 0x8 // of a chunk's entries
#define CMB_SHAPES 0xC // in the skeleton meshes, from their start
#define CMB_POSITIONS 0x10 // in the vertices, from their start
#define CMB_SHAPE_TABLE 0x10 // u16 each, from the shapes' start
#define CMB_SHAPE_SETS 0x8 // u16
#define CMB_SHAPE_POSITIONS 0x24 // in bytes, into the positions
#define CMB_SHAPE_POSITION_SCALE 0x28 // float
#define CMB_SHAPE_POSITION_TYPE 0x2C // u16, GL's
#define CMB_SHAPE_SET_TABLE 0x124 // u16 each, from the shape's start
#define CMB_SET_PRIMITIVE 0x14 // from the set's start
#define CMB_PRIMITIVE_TYPE 0x10 // u16, GL's
#define CMB_PRIMITIVE_COUNT 0x14 // u16, of indices
#define CMB_PRIMITIVE_FIRST 0x16 // u16, in pairs of bytes into the indices
#define GL_TYPE_FLOAT 0x1406
#define GL_TYPE_UNSIGNED_SHORT 0x1403
// Room files: commands from ROOM_BASE on, which their offsets count from.
#define ROOM_BASE 0x10
#define ROOM_COMMAND_SIZE 0x8
#define ROOM_COMMAND_MESH 0x0A // +4 the mesh header: u8 type, u8 entries, +4 the entries
#define ROOM_COMMAND_END 0x14
#define ROOM_MESH_PLACE 0x8
#define ROOM_MESH_PLACED 2 // entries with an s16 centre and radius before the two models; type 0 has the models alone
#define CMB_MODEL_SIZE 0x4C // CmbModel_Init's; its first virtual function takes the CMB
#define CMB_MODEL_OWNED 0x2D
// The model draws from copies of the CMB's vertices and indices (0x5E1994), made as it takes the
// file; what is written into the file later does not show.
#define CMB_MODEL_INDEX_BUFFER 0xC
#define GL_BUFFER_OBJECT_DATA 0x18 // where the copy is
#define DRAWN_MODEL_PLACE 0x24 // what ModelScene_Add returns: the translation's column of its 3x4 matrix, floats 0x10 apart

// SaveData.upgrades: the wallet, 0 holds 99 rupees and 1 holds 200.
#define UPGRADE_WALLET_SHIFT 12
#define UPGRADE_WALLET_MASK 0x3000
// SaveData.upgrades' fields, the index into gUpgradeMasks, gUpgradeShifts and gUpgradeCapacities.
#define UPGRADE_QUIVER 0
#define UPGRADE_BOMB_BAG 1
#define UPGRADE_WALLET 4
#define UPGRADE_STICKS 6
#define UPGRADE_NUTS 7
#define UPGRADE_COUNT 8

// SaveData.dungeonKeys' index, and the scenes of each dungeon (PlayState.sceneNum).
#define DUNGEON_INDEX_WOODFALL_TEMPLE 0
#define DUNGEON_INDEX_SNOWHEAD_TEMPLE 1
#define DUNGEON_INDEX_GREAT_BAY_TEMPLE 2
#define DUNGEON_INDEX_STONE_TOWER_TEMPLE 3
#define SCENE_TERMINA_FIELD 0x2D
#define SCENE_WOODFALL_TEMPLE 0x1B
#define SCENE_SNOWHEAD_TEMPLE 0x21
#define SCENE_GREAT_BAY_TEMPLE 0x49
#define SCENE_STONE_TOWER_TEMPLE 0x16
#define SCENE_STONE_TOWER_TEMPLE_INVERTED 0x18
#define UPGRADE_LEVELS 4
// PlayState.aButtonDoAction: a word cell of the action sheet, or none (docs/hud.md).
#define DO_ACTION_NONE 10 // its cell is Roll's
#define DO_ACTION_PUT_AWAY 19
#define DO_ACTION_ROLL 51 // drawn from cell 10
#define DO_ACTION_WORDS 27 // their number is their cell
#define DO_ACTION_CURL 35 // from here on cell 27 on: Curl, Surface, Swim, Punch, Pound, Hook, Shoot
#define DO_ACTION_BUBBLE 41 // Shoot: Deku Link's B with magic
#define BUTTON_ENABLED 0
#define BUTTON_DISABLED 0xFF

// A node of a layout's tree (docs/hud.md).
#define UI_WIDGET_VISIBLE 0x1 // flags
#define UI_WIDGET_VISIBLE_CHANGED 0x20000 // flags: set by a change; activeFlags: set while visible
#define UI_WIDGET_TRANSLATE_X 0x100 // flags: translate.x was set; activeFlags: it is the default, 0
#define UI_WIDGET_TRANSLATE_Y 0x200
#define UI_WIDGET_SCALE_X 0x800 // flags: scale.x was set; activeFlags: it is the default, 1
#define UI_WIDGET_SCALE_Y 0x1000
#define UI_WIDGET_FLAGS_HIDDEN 0x0FFFFF0E
#define UI_WIDGET_ACTIVE_FLAGS_HIDDEN 0x0FFDFF00

typedef struct UiWidget {
    /* 0x000 */ void* vtable;
    /* 0x004 */ struct UiLayout* owner;
    /* 0x008 */ struct UiWidget** siblings; // the parent's children, NULL for a root
    /* 0x00C */ int32_t index; // in siblings, -1 for a root
    /* 0x010 */ const char* name;
    /* 0x014 */ struct UiWidget** children;
    /* 0x018 */ uint32_t childCount;
    /* 0x01C */ char unk_01C[0x4];
    /* 0x020 */ struct UiLayout* layout; // the layout a widget stands for, or NULL
    /* 0x024 */ char unk_024[0x4];
    /* 0x028 */ void* element; // what the pane draws: a text or a picture (docs/ui.md "Elements")
    /* 0x02C */ float bounds[4]; // left, top, right, bottom on the screen, as last drawn
    /* 0x03C */ Vec3f translate; // from the parent's origin, y down; a root's from the screen's top left
    /* 0x048 */ Vec3f scale;
    /* 0x054 */ char unk_054[0x2C];
    /* 0x080 */ float alpha;
    /* 0x084 */ uint32_t flags; // UI_WIDGET_*
    /* 0x088 */ uint32_t activeFlags;
    /* 0x08C */ char unk_08C[0x54];
    /* 0x0E0 */ float world[3][4]; // the widget's screen transform as last drawn; x moves at [0][3]
    /* 0x110 */ char unk_110[0x24];
    /* 0x134 */ float worldAlpha; // its alpha times its parents', as UiLayout_Calc left it
    /* 0x138 */ char unk_138[0x4];
} UiWidget; // size = 0x13C

typedef struct UiLayout {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* layoutClass;
    /* 0x008 */ UiWidget root;
    /* 0x144 */ char unk_144[0x2C];
} UiLayout; // size = 0x170

// Joker.Main.Play.AActionIcon and BActionIcon.
typedef struct PlayActionIcon {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ char unk_170[0x20];
    /* 0x190 */ uint16_t textNum; // the label shown: PlayState.aButtonDoAction once the change has played
    /* 0x192 */ uint8_t changeState; // 0 settled, 1 the old word leaving, 2 the new one arriving
} PlayActionIcon; // size = 0x194 (at least)

// Joker.Main.Play.Hud: the top screen's clock and action buttons.
typedef struct PlayHud {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ UiWidget* chatAlert;
    /* 0x174 */ UiWidget* eventTimer;
    /* 0x178 */ UiWidget* gyroGroup;
    /* 0x17C */ UiWidget* shootingFrame;
    /* 0x180 */ UiWidget* aActionButton;
    /* 0x184 */ UiWidget* bActionButton;
    /* 0x188 */ char unk_188[0x20];
    /* 0x1A8 */ PlayActionIcon* aActionIcon;
    /* 0x1AC */ PlayActionIcon* bActionIcon;
    /* 0x1B0 */ char unk_1B0[0x54];
    /* 0x204 */ UiWidget* lastTimerGroup; // last_timer_g: the final hours' countdown
    /* 0x208 */ UiWidget* gameTimerGroup; // game_timer_g: the clock, its day bar and frame
    /* 0x20C */ char unk_20C[0x24];
    /* 0x230 */ float opacity; // set every frame; PlayHud_Draw draws nothing at 0
} PlayHud; // size = 0x234 (at least)

// The main touch screen (gUiScreens[UI_SCREEN_MAIN], docs/hud.md "The view icon").
typedef struct MainScreen {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ UiWidget* camChange; // cam_change: the eye, "View"
    /* 0x24 */ UiWidget* camPicture; // cam_picture: the pictograph box
    /* 0x28 */ UiWidget* camReturn; // cam_return: the camera, "Return"
    /* 0x2C */ char unk_2C[0x28];
    /* 0x54 */ UiWidget* itemsButton;
    /* 0x58 */ UiWidget* mapButton;
    /* 0x5C */ UiWidget* masksButton;
    /* 0x60 */ UiWidget* viewButton; // View, the pictograph box or Return
    /* 0x64 */ UiWidget* gearButton;
    /* 0x68 */ UiWidget* ocarinaButton;
} MainScreen; // size = 0x6C (at least)
// MainScreen_OnButton(screen, button, event, cancelled, context)'s event, the stylus let go of the
// button; it asks that the button is gUiPressedWidget.
#define UI_BUTTON_RELEASED 0
extern UiWidget* gUiPressedWidget; // 0x656010

// PadReader_Read(reader, pad) fills it from the HID module; Input_Update then makes ZL a second L
// and ZR a second R.
typedef struct PadStatus {
    /* 0x00 */ int16_t circlePadX;
    /* 0x02 */ int16_t circlePadY;
    /* 0x04 */ int16_t cStickX;
    /* 0x06 */ int16_t cStickY;
    /* 0x08 */ uint32_t held; // PAD_*
    /* 0x0C */ uint32_t pressed;
    /* 0x10 */ uint32_t released;
} PadStatus; // size = 0x14

// The game's settings registers, as the N64 game's gRegEditor.
extern void* gRegs; // 0x66889C
// The game's fill of the whole screen: s16, what the alpha goes up or down by an update, 0 for none; then
// red, green, blue, and its alpha to 255.
#define REG_FILL_SCREEN 0x454
#define REG_FILL_SCREEN_RED 0x456
#define REG_FILL_SCREEN_GREEN 0x458
#define REG_FILL_SCREEN_BLUE 0x45A
#define REG_FILL_SCREEN_ALPHA 0x45C
#define REG_TIME_SPEED 0x32 // the clock's units a tick, 2 in play; SaveData.timeSpeedOffset is added
#define TIME_SPEED_INVERTED -1 // SaveData.timeSpeedOffset after the Inverted Song of Time

// gUiCommonLayouts.
#define UI_LAYOUT_TOUCH_PANEL 0 // Joker.Main.Play.TouchPanel: the main touch screen's HUD
#define UI_LAYOUT_BACKGROUND 1
#define UI_LAYOUT_HUD 2 // PlayHud
#define UI_LAYOUT_COUNT 49

// LayoutManager_FindId's answer for a name the project lacks.
#define LAYOUT_ID_NONE 0xFFFF
// LayoutManager_Create's third argument, as every caller passes it.
#define LAYOUT_CREATE_FLAGS 0x30000
// Joker.Main.Play.ItemIconButton: its Joker.Main.ItemIcon.
#define ITEM_ICON_BUTTON_ICON 0x1C0
// Joker.Main.ItemIcon: the frame ItemIcon_SetFrame gave it, 0xB4 for none.
#define ITEM_ICON_FRAME 0x174
#define ITEM_ICON_FRAME_EMPTY 0xB4
// Texture_InitFromCtxb's object: a vtable, the ctxb header and the GPU texture (docs/ui.md "Elements").
#define TEXTURE_SIZE 0x58
// A picture element (vtable 0x63CE98): its texture object, offset, size and texture rect (u, v,
// width, height).
#define PICTURE_TEXTURE 0x10
#define PICTURE_OFFSET 0x14
#define PICTURE_SIZE 0x20
#define PICTURE_UV 0x28
// Its colours, four RGBA of floats, one a corner: byte 0x0D set takes the first for all of it, byte
// 0x0E set none but the first's alpha.
#define PICTURE_ONE_COLOUR 0x0D
#define PICTURE_NO_COLOUR 0x0E
#define PICTURE_COLOURS 0x3C
// A pane's element.
#define UI_PANE_ELEMENT 0x28
// A text element (vtable 0x63C844): its box's offset from the pane and size, its shadow's offset
// (none at 0, 0), its lines' alignment (TEXT_ALIGN_*) and vertical place in the box (0 and 3
// centred, 2 and 5 at the bottom, else the top), the gap after each glyph, its colours by colour
// code, RGBA floats, and its glyphs' quads, TEXT_GLYPH_SIZE bytes each, the first's top at TEXT_GLYPH_Y.
#define TEXT_OFFSET 0x10
#define TEXT_BOX 0x1C
#define TEXT_SHADOW 0x34
#define TEXT_ALIGNMENT 0x3C
#define TEXT_VERTICAL 0x40
#define TEXT_SPACING 0x48
#define TEXT_COLOURS 0x78
#define TEXT_COLOUR_SIZE 0x10
#define TEXT_COLOUR_COUNT 10
#define TEXT_GLYPHS 0x2FC
#define TEXT_GLYPH_COUNT 0x300
#define TEXT_GLYPH_ROOM 0x304
#define TEXT_SHOWN 0x308 // s32, how many of the glyphs are drawn
#define TEXT_GLYPH_SIZE 0x3C
#define TEXT_GLYPH_WIDTH 0x0C
#define TEXT_GLYPH_X 0x14
#define TEXT_GLYPH_Y 0x18
#define TEXT_GLYPH_SCALE 0x1C
#define TEXT_ALIGN_CENTRE 0
#define TEXT_ALIGN_LEFT 1
#define TEXT_ALIGN_RIGHT 2

// The frame's 2D draw queues (docs/hud.md "Minimap"): a drawable and its priority per entry, the
// queue drawn in ascending priority.
#define LAYOUT_DRAW_QUEUE_COUNT 8
#define LAYOUT_DRAW_QUEUE_CAPACITY 0x180
#define LAYOUT_DRAW_QUEUE_TOP 4 // the top screen's 2D, over the 3D
#define LAYOUT_DRAW_QUEUE_TOUCH 6 // the touch screen's map
// Graph_DrawTopScreen draws queues 0 to 3 on the top screen, 0 under the 3D and 1 to 3 over it;
// Graph_DrawFrame draws 4 and 5, where the title's, file select's and MainScreen's layouts land on
// the touch screen (docs/ui.md "Title and file select").
#define LAYOUT_DRAW_QUEUE_TOP_BACK 0
// Queue 1 is drawn by Graph_DrawTopScreen's LayoutDrawManager_DrawQueue call alone (the other five
// pass 0, 2 to 5), so a DrawQueue of queue 1 is that draw.
#define LAYOUT_DRAW_QUEUE_TOP_1 1
#define LAYOUT_DRAW_QUEUE_TOP_2 2
#define LAYOUT_DRAW_QUEUE_TOP_3 3
#define LAYOUT_DRAW_QUEUE_TOUCH_BACK 4
#define LAYOUT_DRAW_QUEUE_TOUCH_5 5
// LayoutDrawManager_Draw's call of the queue's list add (0x1B89D4, list, layout in r1, order), from
// its start: every queued layout passes it, MessageMgr_DrawWindow's Telop by falling into it.
#define LAYOUT_DRAW_MANAGER_LIST_ADD_CALL 0x14

// What LayoutDrawManager_DrawQueue draws a queue's layouts with: LayoutRenderer_DrawLayout (renderer,
// layout) one after another. Each widget's quads go to the GPU with its whole world matrix, through
// `view` (three rows of four) and `projection` (four of four), which the queue's draw sets before
// the first; either may be set between two layouts (LayoutRenderer_SetView, _SetProjection), which
// draws what is held first.
typedef struct LayoutRenderer {
    /* 0x000 */ char unk_000[0xC44];
    /* 0xC44 */ float projection[4][4];
    /* 0xC84 */ float view[3][4];
} LayoutRenderer; // size = 0xD50 (at least)

typedef struct LayoutDrawManager {
    /* 0x0000 */ char unk_0000[0x14];
    /* 0x0014 */ uint32_t queueCounts[LAYOUT_DRAW_QUEUE_COUNT];
    /* 0x0034 */ char unk_0034[0x544];
    /* 0x0578 */ void* queues[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY];
    /* 0x3578 */ uint32_t priorities[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY];
} LayoutDrawManager; // size = 0x6578 (at least)

// The models a frame draws, gathered by the actors' and the screens' draws. ModelList_Accept calls each
// model's vtable[2] with a visitor, the last model first when its third argument is 1.
#define MODEL_LIST_CAPACITY 256
typedef struct ModelList {
    /* 0x000 */ void** vtable; // [2] ModelList_Accept, [3] a sort by a comparing visitor
    /* 0x004 */ uint32_t count;
    /* 0x008 */ void* models[MODEL_LIST_CAPACITY];
} ModelList; // size = 0x408

typedef struct ModelDrawManager {
    /* 0x00 */ void** vtable;
    /* 0x04 */ ModelList* scene; // three: the scene's, sorted, with the Map screen's models among them; the last another view's
    /* 0x08 */ ModelList* over;  // drawn over layout queue 1: the menus' item model
} ModelDrawManager; // size = 0x10 (at least)

// Screen-space quads made each frame: quad i is the corners scaled by sizes[i], turned by
// rotations[i] and moved to positions[i], in its screen's pixels from the top left.
typedef struct QuadBatch {
    /* 0x000 */ char unk_000[0x2B8];
    /* 0x2B8 */ Vec3f* positions;
    /* 0x2BC */ float* rotations; // 12 a quad: three rows of four
    /* 0x2C0 */ Vec3f* sizes;
    /* 0x2C4 */ uint32_t capacity;
    /* 0x2C8 */ uint32_t count;
    /* 0x2CC */ Vec3f corners[4];
    /* 0x2FC */ char unk_2FC[0x9C];
    /* 0x398 */ float* colors; // 16 a quad: four RGBA corners, or none
} QuadBatch; // size = 0x39C (at least)

// A draw queue's layouts by order (0x1B89D4, docs/ui.md "Making layouts"); the manager
// LayoutDrawManager_Draw takes holds each queue's list at +8 + queue * 4.
#define LAYOUT_DRAW_MANAGER_LISTS 8
#define LAYOUT_DRAW_ORDERS 16
#define LAYOUT_DRAW_ORDER_CAPACITY 32
typedef struct LayoutDrawList {
    /* 0x000 */ char unk_000[4];
    /* 0x004 */ void* layouts[LAYOUT_DRAW_ORDERS][LAYOUT_DRAW_ORDER_CAPACITY];
    /* 0x804 */ uint32_t counts[LAYOUT_DRAW_ORDERS];
    /* 0x844 */ uint32_t total;
} LayoutDrawList;

// sItemIconFrames: no icon.
#define ITEM_ICON_NONE 0xFF
#define ITEM_ICON_COUNT 0xA0

// The game's view of the gyroscope (docs/motion.md). Angles are degrees since the last reset.
typedef struct MotionState {
    /* 0x00 */ void* reader; // the SDK's GyroscopeReader, GYRO_READER_*
    /* 0x04 */ float pitch;
    /* 0x08 */ float yaw;
    /* 0x0C */ float roll; // always 0
    /* 0x10 */ float direction[3]; // pitch, yaw, roll of the reader's direction matrix
    /* 0x1C */ float unwrapped[3];
    /* 0x28 */ float previous[3];
    /* 0x34 */ float reference[3];
    /* 0x40 */ float yawScale; // 2.1: view degrees per degree of the 3DS
    /* 0x44 */ float pitchScale; // 1.46
    /* 0x48 */ uint8_t reset; // asks Motion_Update for a new reference
    /* 0x49 */ uint8_t resetDone; // for the frame the reference was taken
    /* 0x4A */ uint8_t valid;
} MotionState; // size = 0x4C

// MotionState.reader. Speeds are in units of 360 degrees a second.
#define GYRO_READER_SPEED 0x7E0 // float[3]
#define GYRO_READER_ANGLE 0x7EC // float[3], turns
#define GYRO_READER_DIRECTION 0x7F8 // float[9], rows are the 3DS's axes
#define GYRO_READER_ZERO_PLAY_ON 0x854 // u8
#define GYRO_READER_ZERO_DRIFT_ON 0x855 // u8
#define GYRO_READER_REVISE_ON 0x856 // u8: the accelerometer pulls the direction toward gravity
#define GYRO_READER_ZERO_PLAY 0x858 // float
#define GYRO_READER_DRIFT_RADIUS 0x85C // float: samples this near the newest are averaged with it; negative, none is
#define GYRO_READER_SCALE 0x888 // double[3]: the HID sample times this, rounded, is the reader's raw unit
#define GYRO_READER_DRIFT_BIAS 0x8A0 // float[3], raw units
#define GYRO_READER_HISTORY_INDEX 0x8AC // u32: the next of its 256 kept samples; ReadLocal moves it by what it read

// The player's look in first person and with an aimed item (Player_UpdateLook).
#define PLAYER_FORM_NOW 0x1FF // u8, PLAYER_FORM_*
#define PLAYER_WATER_DEPTH 0x8C // float, how far under the surface he stands
// How far his model is from where he stands (docs/actors.md "The player's drawn height").
#define PLAYER_MODEL_HEIGHT 0x11E18 // float, N64's unk_ABC: the model alone
#define PLAYER_STEP_HEIGHT 0x11E1C // float, N64's unk_AC0: the model and the camera's place for him
#define PLAYER_SPEED 0x11E30 // float, along the ground
#define PLAYER_YAW 0x11E34 // s16, N64's currentYaw: the way that speed goes
#define PLAYER_DEKU_HOPS_LEFT 0x11ECF // u8, DEKU_HOPS on the ground, one less each hop over water
#define DEKU_HOPS 5
#define PLAYER_STATE1_BARRIER 0x10 // Zora Link's barrier, which spends magic (Player_ActionFastSwim)
#define PLAYER_STATE_FLAGS_1 0x11DB0 // u32
#define PLAYER_STATE1_FIRST_PERSON 0x100000
#define PLAYER_STATE1_RIDING 0x800000 // by 2S2H's name: B holds the bow
#define PLAYER_STATE1_ITEM_AIMED 0x8 // an item is aimed (the bow); clear in the plain look
#define PLAYER_STATE1_LEAVING 0x1 // set with IN_CUTSCENE as he walks through an exit (0x2106D8)
#define PLAYER_STATE1_DEAD 0x80 // Player_Update (0x204A04) takes no input while csCtx.state, PLAYER_CS_ACTION, flags1 & 0x20000080 or flags3 (0x11DB8) & 0x80
#define PLAYER_STATE1_IN_CUTSCENE 0x20000000 // N64's PLAYER_STATE1_20000000: held in a chest's opening or a door
#define PLAYER_CS_ACTION 0x92C // u8, N64's csAction: an actor or a camera look holds the player while not 0
#define PLAYER_STATE_FLAGS_3 0x11DB8 // u32
#define PLAYER_STATE3_DEKU_FLOWER 0x100 // Deku Link on a Deku Flower
#define PLAYER_STATE3_FLYING_WITH_NUTS 0x1000000 // B shows the Deku Nuts and their count (Deku flight)
#define PLAYER_VIEW_MODE 0x11DF1 // u8, PLAYER_VIEW_* (docs/hud.md "The view icon")
#define PLAYER_VIEW_NONE 0
#define PLAYER_VIEW_FIRST_PERSON 1
// The turns the player's draw adds to his skeleton's head and upper body (its limb callbacks).
#define PLAYER_HEAD_LIMB_ROT 0x11E06 // s16[3]
#define PLAYER_UPPER_LIMB_ROT 0x11E0C // s16[3]: x carries focus.rot.x while an item is aimed (0x23B1A4)
#define PLAYER_LOOK_BASE 0x125B8 // s16[3]: focus.rot at the last motion reset
#define PLAYER_LOOK_FLAGS 0x129BC // u32, PLAYER_LOOK_*
#define PLAYER_LOOK_GYRO 0x1 // the gyroscope sets focus.rot; stays set after the look ends
#define PLAYER_LOOK_FIRST_PERSON 0x2 // the player's draw sets it each frame the view is first person
#define PLAYER_PAD 0x129CC // pointer to the pad state the player reads

// Pictograph_IsOn's word: 1 while the pictograph box's view is up.
extern int16_t gPictographOn; // 0x0068D302
extern MotionState gMotionState; // 0x006B1DF4
extern UiLayout* gUiCommonLayouts[UI_LAYOUT_COUNT]; // 0x006B7B8C
extern LayoutDrawManager gLayoutDrawManager; // 0x0071B000
extern ModelDrawManager gModelDrawManager; // 0x00727598
// LayoutManager.cpp's: the layout project rom:/layout/Joker.mfpj and the layouts made from it.
extern uint8_t gLayoutManager[]; // 0x007CDC9C
// The touch screen's map in play: the room's two layers, and its markers (the player's arrow).
extern QuadBatch* gMinimapQuads[2]; // 0x006890EC
extern QuadBatch* gMinimapMarkerQuads; // 0x00728198
extern uint8_t sItemIconFrames[ITEM_ICON_COUNT]; // 0x006562F0
extern uint8_t sItemIconItems[]; // 0x006563CB: the item of each frame, 0xDB for none (ItemIcon_ItemOf)
extern uint8_t gEventItemSlots[4][8]; // 0x0065694C: byte 5 of each is an event item's slot
#define EVENT_ITEM_COUNT 4
#define EVENT_ITEM_SLOT 5
#define EVENT_ITEM_SIZE 8
extern uint8_t gUpgradeShifts[UPGRADE_COUNT]; // 0x00626C34
extern uint8_t gItemSlots[]; // 0x00626CDC
extern uint32_t gUpgradeMasks[UPGRADE_COUNT]; // 0x00626D3C
extern uint16_t gUpgradeCapacities[UPGRADE_COUNT][UPGRADE_LEVELS]; // 0x00626D60
extern CommonData gCommonData; // 0x007751D8
extern PlayState* gPlayState; // 0x00667890
extern uint8_t gPlayDrawCameraHold; // 0x0068D540: Play_Draw's second camera update runs only while 0 (0x15F5B4); otherwise unidentified
extern UiScreenContext gUiScreenContext; // 0x0072F5BC
extern void* gUiScreens[UI_SCREEN_COUNT]; // 0x00656B00
// The touch screens of the title (PRESS START) and of file select, outside gUiScreens: activeScreen
// points at one of them outside play (docs/ui.md).
extern TitleScreen gTitleUiScreen; // 0x006F7FB4
extern FileSelectScreen gFileSelectUiScreen; // 0x006F79D4
extern OptionsScreen gOptionsUiScreen; // 0x006F7348
// gUiScreens[UI_SCREEN_ITEMS] and [UI_SCREEN_MASKS].
extern ItemScreen gItemsUiScreen; // 0x006F42D8
extern ItemScreen gMasksUiScreen; // 0x006F660C
// gUiScreens[UI_SCREEN_GEAR].
extern GearScreen gGearUiScreen; // 0x006F4130
// gUiScreens[UI_SCREEN_PRESENT_ITEM], [UI_SCREEN_PRESENT_MASK] and [UI_SCREEN_PRESENT_PHOTO].
extern PresentItemScreen gPresentItemUiScreen; // 0x006F7504
extern PresentMaskScreen gPresentMaskUiScreen; // 0x006F7724
extern PresentPhotoScreen gPresentPhotoUiScreen; // 0x006F7988
// gUiScreens[UI_SCREEN_LAP_TIME].
extern LapTimeScreen gLapTimeUiScreen; // 0x006F7FD4
// gUiScreens[UI_SCREEN_MAP].
extern MapScreen gMapUiScreen; // 0x006F45B8
// gUiScreens[UI_SCREEN_OCARINA].
extern OcarinaScreen gOcarinaUiScreen; // 0x006F72F4
// gUiScreens[UI_SCREEN_SCHEDULE].
extern ScheduleScreen gScheduleUiScreen; // 0x006F6B3C
// Where the GPU driver writes its next PICA command (a value, then its header) and the end of the
// list it writes into; the game's own register writes (0x146C00, the GL state flush at 0x10BB00) go
// there too (docs/ui.md "Clipping a layout").
extern uint32_t* gPicaCommandNext; // 0x006A3A88
extern uint32_t* gPicaCommandEnd; // 0x006A3A8C
// The game's stylus read (Input_ReadTouch): it calls nn::hid::TouchPanelReader::ReadLatest at
// INPUT_READ_TOUCH_CALL into a TouchPanelStatus and keeps it in its input at +0x14.
typedef struct TouchPanelStatus {
    /* 0x0 */ uint16_t x; // the touch screen's pixel, 0 to 319
    /* 0x2 */ uint16_t y;
    /* 0x4 */ uint8_t touched;
} TouchPanelStatus; // size = 0x8
#define INPUT_READ_TOUCH_CALL 0x14
// Pad buttons ORed into the next pad update's held word, then cleared (docs/ocarina.md).
extern uint32_t gPadInjected; // 0x0072A0DC
// The touch item buttons as the pad update leaves them: held, and pressed this frame.
extern uint8_t gTouchButtonsHeld; // 0x0072A0ED
extern uint8_t gTouchButtonsPressed; // 0x0072A0EE
extern void* gMessageObject; // 0x006B3724
extern uint8_t gOcarinaSongButtons[][OCARINA_SONG_BUTTONS_SIZE]; // 0x006A2AF6
extern uint8_t gOcarinaListSongs[OCARINA_LIST_SONGS]; // 0x00620D64

// Actors by their N64 names (docs/actors.md "Bosses" and "Other actors read"); offsets in the actor.
#define ACTOR_HEALTH 0xBB // s8, N64's colChkInfo.health
#define ACTOR_BGCHECK_FLAGS 0x94 // u16
#define BGCHECK_ON_GROUND 0x1
// Boss_01, Odolwa.
#define BOSS01_HEALTH 15
#define BOSS01_MAY_BLOCK 0x35B // u8: a hit is taken on the shield while not 0
#define BOSS01_UNTOUCHABLE 0x210 // s16, ticks no hit counts
// Boss_Hakugin, Goht.
#define BOSS_HAKUGIN_HEALTH 20
// Boss_03, Gyorg.
#define BOSS03_HEALTH 18
#define BOSS03_ACTION 0x1F8
#define BOSS03_SCENE_STEP 0xA19 // u8, of Boss03_MineScene
#define BOSS03_UNTOUCHABLE 0xA25 // u8, ticks no hit counts
#define BOSS03_STUN_TIMER 0xA26 // s16
#define BOSS03_SCENE_STATE 0xEBA // s16, of the scenes in the stun and before the second phase
#define BOSS03_SCENE_CAMERA 0xEBC // s16, 0 for none
#define BOSS03_FLAGS 0xF24 // u16
#define BOSS03_SECOND_PHASE 0x2
// Boss_02, Twinmold: two actors and the battle's handler, which also runs the intro.
#define PLAY_TWINMOLD_SCALE 0xF0D8 // float, the giant's
#define BOSS02_OBJECT_SLOT 0x1F8 // s32
#define PLAY_TWINMOLD_RED 0xF0DC // Actor*
#define OBJECT_TWINMOLD_RED 0x298
#define OBJECT_TWINMOLD_BLUE 0x299
#define BOSS02_HITS_TO_STUN 0x9100 // s32, BOSS02_HITS after a stun and whenever it burrows
#define BOSS02_HITS 3
#define BOSS02_INTRO_STATE 0x67A0 // s16, of the handler
#define BOSS02_INTRO_WAIT_LANDING 1
extern int32_t gBoss02Values[]; // 0x0065EBC0
#define BOSS02_VALUE_STUN_DAMAGE 0x120 // s32, the most one stun takes
#define PLAYER_CS_ACTION_END 6
// En_Bombers, the Bombers who walk about in Clock Town.
#define EN_BOMBERS_HINT 0x974 // what it has to tell, or null; with one it runs up to Link
// The Sheikah stone.
#define HINT_STONE_NEWS 0x4D0 // u8: HINT_STONE_NEW shines and calls
#define HINT_STONE_NEW 2
#define HINT_STONE_SEEN 1
// En_Arrow.
#define ARROW_TYPE 0x1C // s16
#define ARROW_TYPE_ICE 4
#define ARROW_ACTION 0x524
#define BGCHECK_IN_WATER 0x20
#define ACTOR_BG_ICEFLOE 0x13E
#define ICEFLOE_TICKS 300
#define ENTRANCE_GYORG 0xB800
#define PLAY_COLLISION 0xAB0 // N64's colCtx
#define PLAY_INPUT 0x28 // PadStatus with the sticks after it, what Input_CStickNeutral takes
// Bg_F40_Block, Stone Tower's blocks.
#define STONE_TOWER_BLOCK_SPEED_OUT 20.0f
#define STONE_TOWER_BLOCK_SPEED_BACK 40.0f
// Obj_Warpstone, the owl statues.
#define WARPSTONE_COLLIDER_HITS 0x21D // u8
#define COLLIDER_HIT 0x2
#define WARPSTONE_ACTION 0x268
// Obj_Raillift.
#define RAILLIFT_ACTION 0x20C
// The player's item get (Player_StepGetItem).
#define PLAYER_GET_ITEM 0x91C // s16, GI_*
#define GI_HEART_PIECE 0xC
#define PLAYER_GET_ITEM_STARTED 0x11E4C // u8
#define FANFARE_HEART_CONTAINER 0x1000024
#define FANFARE_NOW 1

// Player_ActionElegy: his step counts PLAYER_ACTION_COUNTER up, makes the statue at ELEGY_STATUE_TICK
// and ends past ELEGY_LAST_TICK or on a button.
#define PLAYER_ACTION_COUNTER 0x11E4E // s16, N64's av2
#define ELEGY_STATUE_TICK 15
#define ELEGY_LAST_TICK 135
#define PLAY_ELEGY_STATUES 0x2394 // En_Torch2*, by PLAYER_FORM_NOW
#define EN_TORCH2_WAIT 0x251 // u8, ticks before its next state
#define EN_TORCH2_ALPHA 0x252 // s16; one that stands elsewhere fades out before it comes here
// The bosses' eyeballs are meshes of their own models: the ids Model_HideMesh takes, a
// mesh's third byte in the model's mshs table. Odolwa's are on the back of his head.
#define SKEL_ANIME_MODEL 0x34 // from a SkelAnime, what it draws
#define BOSS01_SKEL_ANIME 0x21C
#define BOSS01_MESH_EYE_GLOW 2
#define BOSS01_MESH_EYE 5
#define BOSS01_MESH_EYELID 6
#define BOSS_HAKUGIN_SKEL_ANIME 0x1FC
#define BOSS_HAKUGIN_MESH_EYE_SOCKET 9
#define BOSS_HAKUGIN_MESH_EYE 10
#define BOSS_HAKUGIN_MESH_EYE_LENS 11
#define BOSS03_SKEL_ANIME 0x200
#define BOSS03_MESH_EYE 4
#define BOSS03_MESH_EYE_LENS 5
// En_Bsb, Captain Keeta: EnBsb_Chase, his walk up the path. Its speed is 2/3 of the N64 game's,
// whose other speeds this game keeps as they are.
#define EN_BSB_CHASE_SPEED 2.3333333f
#define EN_BSB_CHASE_SPEED_N64 3.5f
// The Swordsman's School: EnDoor_Idle does nothing there while WEEK_EVENT_SWORD_TRAINING is set.
#define SCENE_SWORDSMAN 0x54
#define COMMON_WEEK_EVENTS 0x1250 // of gCommonData
#define WEEK_EVENT_SWORD_TRAINING 82 // weekEventReg byte, bit 3
#define WEEK_EVENT_SWORD_TRAINING_BIT 0x8
#define EN_DOOR_ACTION 0x20C
// The player's hands. ITEM_ACTION_BOW to ITEM_ACTION_BOW_LIGHT are the items ITEM_BOW on, in order.
#define PLAYER_HELD_ITEM_ACTION 0x1FB // s8, N64's heldItemAction
#define PLAYER_ITEM_ACTION 0x1FE // s8, N64's itemAction
#define PLAYER_HELD_ACTOR 0x8E4
#define ITEM_ACTION_BOW 9
#define ITEM_ACTION_BOW_LIGHT 12
#define ITEM_ACTION_HOOKSHOT 13
#define ITEM_ARROWS_FIRST 1 // ITEM_BOW, with plain arrows; then fire, ice and light, a slot each
#define ACTOR_EN_ARROW 0xF
#define COMMON_MAGIC_STATE 0x3684 // s16, N64's magicState
#define COMMON_MAGIC_COST 0x368E // s16, what the state's step takes
#define MAGIC_STATE_IDLE 0
#define MAGIC_STATE_TAKEN 3 // from here the cost has been taken off
#define MAGIC_STATE_CONSUME_LENS 7
#define PLAY_SHOTS_LEFT 0xC531 // s8, of a shooting game
// Player_SetAction clears the sword's state when it takes Link out of Player_ActionShield, in which
// he stabs; the N64 game left it (its Infinite Sword Glitch).
#define PLAYER_ACTION 0xE14
// A transformation mask put on or taken off (docs/actors.md "Link").
#define ACTOR_UPDATE 0x140 // ActorFunc; Player_UpdateFormChange while the form's object changes
#define ACTOR_DRAW 0x144
#define PLAYER_ACTION_STEP 0x11E4C // s8, N64's av1
#define PLAYER_AGE_PROPERTIES 0x11DAC // the entry of gPlayerAgeProperties for his form
extern char gPlayerAgeProperties[]; // 0x0068D988, by PLAYER_FORM_*
#define PLAYER_AGE_SIZE 0x140
#define PLAYER_AGE_SWIM 0x28 // float: how deep he lies in the water
// By PLAYER_FORM_*, whose change has been seen: the weekEventReg byte in the upper half, its bit in the
// lower. The game's own skip (A, B, X or Y from the 7th update) wants it for a mask put on.
extern unsigned short gFormSeenFlags[]; // 0x0068D8E8
#define SFX_MASK_ON_VOICE 0x10001AB
#define SFX_MASK_ON_SCREAM 0x100023F
#define SFX_MASK_OFF_VOICE 0x10001A5
#define SFX_FORM_FLASH 0x10007BB
// The cutscene manager's own state: the scene of an actor's that runs (s16, -1 for none), whose camera
// is `PlayState.activeCamera`. Made anew with a scene's cutscene list, it forgets one under way, and no
// one gives the main camera back then.
#define CUTSCENE_MANAGER_CS_ID 0x687C14
#define PLAYER_CS_ID 0x11DCE // s8, N64's csId: the scene his own action started
#define PLAYER_SWORD_STATE 0x11E3B // s8, N64's meleeWeaponState
#define PLAYER_STATE_FLAGS_2 0x11DB4 // u32
#define PLAYER_STATE2_SWORD_OUT 0x20000
#define PLAYER_STATE2_TATL_OUT 0x100000 // he called her, until he puts her away
#define PLAYER_STATE1_SWIMMING 0x8000000
// nnsnd's sound system; it starts with the console's sound setting (config block 0x70001).
extern uint8_t gSoundSystem[]; // 0x007C1704
#define SOUND_SYSTEM_OUTPUT_MODE 3 // u8: 0 mono, 1 stereo, 2 surround
#define SFX_CHOICE_MOVED 0x1000775
#define SFX_SAVED 0x100078F
// "Do you want to save?" with Yes and No, which the game asks after its credits.
#define TEXT_ASK_SAVE 0x575E
#define MESSAGE_MGR_WINDOW 0x2C
#define MESSAGE_WINDOW_ANSWER 0x430 // u8, 0 the first
#define MESSAGE_WINDOW_CURSOR 0x318 // UiWidget*, beside the answer it is on: MessageText_LineY plus 8
#define MESSAGE_WINDOW_TEXT 0x364 // the laid-out text
// Where MessageWindow_Update ends by writing how many of its text's glyphs are printed to TEXT_SHOWN.
#define MESSAGE_WINDOW_UPDATE_SHOWN 0x614
#define MESSAGE_TEXT_ANSWER_LINE 0x2D4 // s32, the first answer's line in the box
#define MESSAGE_TEXT_ANSWERS 0x2D8 // s32, how many answers the text asks for, 0 none
#endif
