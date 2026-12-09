#define NS4_GAME							u8"Army Men: Sarge’s Heroes 2"
#define NS4_COMPOSERS						u8"John Baker, Brian Min, and Barry Blum"
#define NS4_YEAR							u8"2000"
#define NS4_FOLDER							u8"Army Men Sarge's Heroes 2"
#define NS4_BANK							u8"00"

#define NS4_SNG_FLAGS						(ns4::CSngDriver::NS4_SF_REST_SETS_VELOCITY | ns4::CSngDriver::NS4_SF_ENV_COUNT)
#define NS4_DRIVER_SYNTH_HZ					22050.0
#define NS4_ORIG_HZ							22047
#define NS4_REVERB_TRACKS					1
#define NS4_REVERB							ns4::CReverb::NS4_T_LIBULTRA_BIGROOM_0
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\Army Men Sarge’s Heroes 2\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"

#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0


{ u8"Army Men - Sarge's Heroes 2 (U) 00000024 00394938.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000024 00394938.mid TrackParseDebug.txt", u8"Opening Demo", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000000 00304868.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000000 00304868.mid TrackParseDebug.txt", u8"Main Menu", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000009 0033FFA0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000009 0033FFA0.mid TrackParseDebug.txt", u8"Boot Camp", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000032 003B0F08.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000032 003B0F08.mid TrackParseDebug.txt", u8"Dinner", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000022 003941D0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000022 003941D0.mid TrackParseDebug.txt", u8"Dinner (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000023 00394540.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000023 00394540.mid TrackParseDebug.txt", u8"Dinner (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000001 0030EC10.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000001 0030EC10.mid TrackParseDebug.txt", u8"Bridge", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000037 003C4FF0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000037 003C4FF0.mid TrackParseDebug.txt", u8"Bridge (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000015 00374080.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000015 00374080.mid TrackParseDebug.txt", u8"Bridge (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000014 00371E20.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000014 00371E20.mid TrackParseDebug.txt", u8"Bridge (Cutscene 3)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000006 0032B248.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000006 0032B248.mid TrackParseDebug.txt", u8"Fridge", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000007 00332AD0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000007 00332AD0.mid TrackParseDebug.txt", u8"Fridge (Act 2)", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000038 003C5988.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000038 003C5988.mid TrackParseDebug.txt", u8"Fridge (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000025 00398740.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000025 00398740.mid TrackParseDebug.txt", u8"Fridge (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000026 00398C60.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000026 00398C60.mid TrackParseDebug.txt", u8"Fridge (Cutscene 3)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000B 0034BB38.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000B 0034BB38.mid TrackParseDebug.txt", u8"Inside Wall", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000001E 00388EA8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001E 00388EA8.mid TrackParseDebug.txt", u8"Inside Wall (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000028 0039A090.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000028 0039A090.mid TrackParseDebug.txt", u8"Inside Wall (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000027 003996E0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000027 003996E0.mid TrackParseDebug.txt", u8"Inside Wall (Cutscene 3)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000E 0035BF98.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000E 0035BF98.mid TrackParseDebug.txt", u8"Graveyard", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000001B 00383028.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001B 00383028.mid TrackParseDebug.txt", u8"Graveyard (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000003A 003C8D58.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000003A 003C8D58.mid TrackParseDebug.txt", u8"Graveyard (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000D 00352638.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000D 00352638.mid TrackParseDebug.txt", u8"Castle", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000011 0036D268.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000011 0036D268.mid TrackParseDebug.txt", u8"Castle (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000010 0036C9E0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000010 0036C9E0.mid TrackParseDebug.txt", u8"Castle (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000005 00322630.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000005 00322630.mid TrackParseDebug.txt", u8"Tan Base", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000001C 00384680.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001C 00384680.mid TrackParseDebug.txt", u8"Tan Base (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000029 0039A1D0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000029 0039A1D0.mid TrackParseDebug.txt", u8"Tan Base (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000A 00345108.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000A 00345108.mid TrackParseDebug.txt", u8"Revenge", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002C 003AA2A8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002C 003AA2A8.mid TrackParseDebug.txt", u8"Revenge (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002D 003AC4B8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002D 003AC4B8.mid TrackParseDebug.txt", u8"Revenge (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000C 00350BC0.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000C 00350BC0.mid TrackParseDebug.txt", u8"Desk", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000021 00393440.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000021 00393440.mid TrackParseDebug.txt", u8"Desk (Cutscene)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000033 003B6A60.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000033 003B6A60.mid TrackParseDebug.txt", u8"Bed", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000001D 003857C8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001D 003857C8.mid TrackParseDebug.txt", u8"Bed (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000017 0037CF70.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000017 0037CF70.mid TrackParseDebug.txt", u8"Bed (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002F 003AEF38.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002F 003AEF38.mid TrackParseDebug.txt", u8"Blue Town (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000030 003AF4F8.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000030 003AF4F8.mid TrackParseDebug.txt", u8"Blue Town (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000034 003B8D08.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000034 003B8D08.mid TrackParseDebug.txt", u8"Cashier", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000036 003BE5A8.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000036 003BE5A8.mid TrackParseDebug.txt", u8"Cashier (Act 2)", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000001F 00389980.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001F 00389980.mid TrackParseDebug.txt", u8"Cashier (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000013 00370980.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000013 00370980.mid TrackParseDebug.txt", u8"Cashier (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000012 0036EDE8.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000012 0036EDE8.mid TrackParseDebug.txt", u8"Cashier (Cutscene 3)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000003 0031B128.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000003 0031B128.mid TrackParseDebug.txt", u8"Train", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000008 003380C0.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000008 003380C0.mid TrackParseDebug.txt", u8"Rockets", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002B 0039D488.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002B 0039D488.mid TrackParseDebug.txt", u8"Pool", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000031 003AFA70.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000031 003AFA70.mid TrackParseDebug.txt", u8"Pool (Cutscene 1)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002A 0039CAB8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002A 0039CAB8.mid TrackParseDebug.txt", u8"Pool (Cutscene 2)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000039 003C6E38.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000039 003C6E38.mid TrackParseDebug.txt", u8"Pinball (Cutscene)", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000020 0038C690.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000020 0038C690.mid TrackParseDebug.txt", u8"Ending", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000004 0031DA38.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000004 0031DA38.mid TrackParseDebug.txt", u8"Fridge (Multiplayer)", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000000F 00364798.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000000F 00364798.mid TrackParseDebug.txt", u8"Castle (Multiplayer)", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000002 00311A40.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000002 00311A40.mid TrackParseDebug.txt", u8"Graveyard (Multiplayer)", 0 },

{ u8"Army Men - Sarge's Heroes 2 (U) 0000001A 00380DC8.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000001A 00380DC8.mid TrackParseDebug.txt", u8"Unused 1", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 0000002E 003AE150.mid", u8"Army Men - Sarge's Heroes 2 (U) 0000002E 003AE150.mid TrackParseDebug.txt", u8"Unused 2", 0,
	1, {
		{ ns4::CMidiFile::NS4_ES_POST_SUPPLEMENTAL, ns4::CMidiFile::NS4_E_REMOVE_ALL_LOOP_POINTS, 0, 0 },
	},
},
{ u8"Army Men - Sarge's Heroes 2 (U) 00000019 00380360.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000019 00380360.mid TrackParseDebug.txt", u8"Unused 3", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000016 00374AE8.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000016 00374AE8.mid TrackParseDebug.txt", u8"Unused 4", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000018 0037E070.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000018 0037E070.mid TrackParseDebug.txt", u8"Unused 5", 0 },
{ u8"Army Men - Sarge's Heroes 2 (U) 00000035 003BD018.mid", u8"Army Men - Sarge's Heroes 2 (U) 00000035 003BD018.mid TrackParseDebug.txt", u8"Unused 6", 0 },
