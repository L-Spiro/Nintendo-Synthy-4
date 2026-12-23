#define NS4_GAME							u8"Indiana Jones and the Infernal Machine"
#define NS4_COMPOSERS						u8"Clint Bajakian, Chris Hülsbeck, and John Williams"
#define NS4_YEAR							u8"2000"
#define NS4_FOLDER							u8"Indiana Jones and the Infernal Machine"
#define NS4_COMMENT							u8"HD Restore by L. Spiro; Special Thanks to punk7890"
#define NS4_BANK							u8"00"
#define NS4_MUSYX							1
#define NS4_MUSYX_VOICES					32
#define NS4_ORIG_HZ							22050
#define NS4_REVERB_TRACKS					1
#define NS4_IGNORE_REVERB					true
#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\Indiana Jones and the Infernal Machine\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"

#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0

{ u8"Indiana Jones and the Infernal Machine (U) 00000001 0098FDC0 s_001.mid", u8"Indiana Jones and the Infernal Machine (U) 00000001 0098FDC0 s_001.mid TrackParseDebug.txt", u8"Logo Intro", 0x00 },
// { u8"Indiana Jones and the Infernal Machine (U) 00000086 009DD080 s_134.mid", u8"Indiana Jones and the Infernal Machine (U) 00000086 009DD080 s_134.mid TrackParseDebug.txt", u8"Opening", 0x00 }, This is duplicate with 048.
{ u8"Indiana Jones and the Infernal Machine (U) 00000083 009D8A50 s_131.mid", u8"Indiana Jones and the Infernal Machine (U) 00000083 009D8A50 s_131.mid TrackParseDebug.txt", u8"Main Title", 0x00 }, // Contains 2 and bit loops of the track; could be shortened to 3:06.950.
{ u8"Indiana Jones and the Infernal Machine (U) 00000084 009DC540 s_132.mid", u8"Indiana Jones and the Infernal Machine (U) 00000084 009DC540 s_132.mid TrackParseDebug.txt", u8"Level Selection", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000085 009DC868 s_133.mid", u8"Indiana Jones and the Infernal Machine (U) 00000085 009DC868 s_133.mid TrackParseDebug.txt", u8"Indy's Trading Post", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000002 00990730 s_002.mid", u8"Indiana Jones and the Infernal Machine (U) 00000002 00990730 s_002.mid TrackParseDebug.txt", u8"Map Screen", 0x00 }, // This is the N64 map screen theme (technically not loading screen cause the game isn't loading and the map sequence can be skipped).
{ u8"Indiana Jones and the Infernal Machine (U) 00000070 009C3DE8 s_112.mid", u8"Indiana Jones and the Infernal Machine (U) 00000070 009C3DE8 s_112.mid TrackParseDebug.txt", u8"Map (Loading Loop 1)", 0x00 }, // One of the loading screen themes on PC, unused in N64 version as far as I know.
{ u8"Indiana Jones and the Infernal Machine (U) 00000071 009C5310 s_113.mid", u8"Indiana Jones and the Infernal Machine (U) 00000071 009C5310 s_113.mid TrackParseDebug.txt", u8"Map (Loading Loop 2)", 0x00 }, // Second loading screen theme on PC, used as inventory screen background music in N64 version.
{ u8"Indiana Jones and the Infernal Machine (U) 00000080 009D14D8 s_128.mid", u8"Indiana Jones and the Infernal Machine (U) 00000080 009D14D8 s_128.mid TrackParseDebug.txt", u8"Intro (Newspaper 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000081 009D1F68 s_129.mid", u8"Indiana Jones and the Infernal Machine (U) 00000081 009D1F68 s_129.mid TrackParseDebug.txt", u8"Intro (Newspaper 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000009 00994878 s_009.mid", u8"Indiana Jones and the Infernal Machine (U) 00000009 00994878 s_009.mid TrackParseDebug.txt", u8"Canyonlands (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000006 00992978 s_006.mid", u8"Indiana Jones and the Infernal Machine (U) 00000006 00992978 s_006.mid TrackParseDebug.txt", u8"Canyonlands (Cutscene 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000007 00993630 s_007.mid", u8"Indiana Jones and the Infernal Machine (U) 00000007 00993630 s_007.mid TrackParseDebug.txt", u8"Canyonlands (Cutscene 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000008 009940B0 s_008.mid", u8"Indiana Jones and the Infernal Machine (U) 00000008 009940B0 s_008.mid TrackParseDebug.txt", u8"Canyonlands (Cutscene 3)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000003 00991358 s_003.mid", u8"Indiana Jones and the Infernal Machine (U) 00000003 00991358 s_003.mid TrackParseDebug.txt", u8"Babylon (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000005 00992478 s_005.mid", u8"Indiana Jones and the Infernal Machine (U) 00000005 00992478 s_005.mid TrackParseDebug.txt", u8"Babylon (Truck)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000004 00991BB0 s_004.mid", u8"Indiana Jones and the Infernal Machine (U) 00000004 00991BB0 s_004.mid TrackParseDebug.txt", u8"Babylon (Tablet Translation)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000003B 009A83E0 s_059.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003B 009A83E0 s_059.mid TrackParseDebug.txt", u8"Tian Shan River (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000003C 009A8E80 s_060.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003C 009A8E80 s_060.mid TrackParseDebug.txt", u8"Tian Shan River (Four Winds)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000003A 009A7680 s_058.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003A 009A7680 s_058.mid TrackParseDebug.txt", u8"Tian Shan River (Ending)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000042 009ACA40 s_066.mid", u8"Indiana Jones and the Infernal Machine (U) 00000042 009ACA40 s_066.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000047 009AF5F8 s_071.mid", u8"Indiana Jones and the Infernal Machine (U) 00000047 009AF5F8 s_071.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Monk Chant 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000048 009AFA70 s_072.mid", u8"Indiana Jones and the Infernal Machine (U) 00000048 009AFA70 s_072.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Monk Chant 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005D 009B8B08 s_093.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005D 009B8B08 s_093.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Bell Rising)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005E 009B9080 s_094.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005E 009B9080 s_094.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Ringing the Bell)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000040 009AB950 s_064.mid", u8"Indiana Jones and the Infernal Machine (U) 00000040 009AB950 s_064.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Gunfight)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000043 009AD740 s_067.mid", u8"Indiana Jones and the Infernal Machine (U) 00000043 009AD740 s_067.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Plant Descends)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000041 009AC0A8 s_065.mid", u8"Indiana Jones and the Infernal Machine (U) 00000041 009AC0A8 s_065.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Plant in the Sunlight)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000044 009AE2B8 s_068.mid", u8"Indiana Jones and the Infernal Machine (U) 00000044 009AE2B8 s_068.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Flower of Youth)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000045 009AE628 s_069.mid", u8"Indiana Jones and the Infernal Machine (U) 00000045 009AE628 s_069.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Waterworks)", 0x00 }, // I have no idea what this track is, pretty sure it's unused.
{ u8"Indiana Jones and the Infernal Machine (U) 0000004B 009B1530 s_075.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004B 009B1530 s_075.mid TrackParseDebug.txt", u8"Shambala Sanctuary (Ending)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000007F 009D00F8 s_127.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007F 009D00F8 s_127.mid TrackParseDebug.txt", u8"Palawan Lagoon (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002E 009A0E30 s_046.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002E 009A0E30 s_046.mid TrackParseDebug.txt", u8"Palawan Lagoon (Japanese Outpost)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002F 009A10F0 s_047.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002F 009A10F0 s_047.mid TrackParseDebug.txt", u8"Palawan Lagoon (Japanese Ship)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000030 009A2040 s_048.mid", u8"Indiana Jones and the Infernal Machine (U) 00000030 009A2040 s_048.mid TrackParseDebug.txt", u8"Palawan Lagoon (Inside the Wreck)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000031 009A26B0 s_049.mid", u8"Indiana Jones and the Infernal Machine (U) 00000031 009A26B0 s_049.mid TrackParseDebug.txt", u8"Palawan Lagoon (Water Door)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000032 009A2D30 s_050.mid", u8"Indiana Jones and the Infernal Machine (U) 00000032 009A2D30 s_050.mid TrackParseDebug.txt", u8"Palawan Lagoon (Water Temple)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000050 009B4070 s_080.mid", u8"Indiana Jones and the Infernal Machine (U) 00000050 009B4070 s_080.mid TrackParseDebug.txt", u8"Palawan Volcano (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000051 009B4218 s_081.mid", u8"Indiana Jones and the Infernal Machine (U) 00000051 009B4218 s_081.mid TrackParseDebug.txt", u8"Palawan Volcano (Sophia)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000060 009B9DF0 s_096.mid", u8"Indiana Jones and the Infernal Machine (U) 00000060 009B9DF0 s_096.mid TrackParseDebug.txt", u8"Palawan Temple (Bridge Maze)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000004A 009B0828 s_074.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004A 009B0828 s_074.mid TrackParseDebug.txt", u8"Palawan Temple (Monkey Temple)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002D 009A0650 s_045.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002D 009A0650 s_045.mid TrackParseDebug.txt", u8"Jeep Trek (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002B 0099F880 s_043.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002B 0099F880 s_043.mid TrackParseDebug.txt", u8"Jeep Trek (Indy Rescue 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002C 0099FF18 s_044.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002C 0099FF18 s_044.mid TrackParseDebug.txt", u8"Jeep Trek (Indy Rescue 2)", 0x00 },
// { u8"Indiana Jones and the Infernal Machine (U) 00000087 009DDEA8 s_135.mid", u8"Indiana Jones and the Infernal Machine (U) 00000087 009DDEA8 s_135.mid TrackParseDebug.txt", u8"Jeep Trek (Indy Rescue)", 0x00 }, Duplicate of s_043.mid
{ u8"Indiana Jones and the Infernal Machine (U) 0000004D 009B26A0 s_077.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004D 009B26A0 s_077.mid TrackParseDebug.txt", u8"Teotihuacan (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000061 009BA708 s_097.mid", u8"Indiana Jones and the Infernal Machine (U) 00000061 009BA708 s_097.mid TrackParseDebug.txt", u8"Teotihuacan (Statue Rises)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000004E 009B34C8 s_078.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004E 009B34C8 s_078.mid TrackParseDebug.txt", u8"Teotihuacan (Iris Sunlight)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000004F 009B3C08 s_079.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004F 009B3C08 s_079.mid TrackParseDebug.txt", u8"Teotihuacan (Volodnikov Scene)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000004C 009B1F58 s_076.mid", u8"Indiana Jones and the Infernal Machine (U) 0000004C 009B1F58 s_076.mid TrackParseDebug.txt", u8"Teotihuacan (End Mirror)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000035 009A3D80 s_053.mid", u8"Indiana Jones and the Infernal Machine (U) 00000035 009A3D80 s_053.mid TrackParseDebug.txt", u8"Olmec Valley (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000033 009A3458 s_051.mid", u8"Indiana Jones and the Infernal Machine (U) 00000033 009A3458 s_051.mid TrackParseDebug.txt", u8"Olmec Valley (Olmec Head 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000034 009A3870 s_052.mid", u8"Indiana Jones and the Infernal Machine (U) 00000034 009A3870 s_052.mid TrackParseDebug.txt", u8"Olmec Valley (Olmec Head 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000037 009A5228 s_055.mid", u8"Indiana Jones and the Infernal Machine (U) 00000037 009A5228 s_055.mid TrackParseDebug.txt", u8"Olmec Valley (Temple Vista)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000052 009B4698 s_082.mid", u8"Indiana Jones and the Infernal Machine (U) 00000052 009B4698 s_082.mid TrackParseDebug.txt", u8"Olmec Valley (End of Level)", 0x00 }, // This is the theme playing in the final cutscene of Olmec Valley when Indy is captured by Volodnikov. It doesn't play in Babylon.
{ u8"Indiana Jones and the Infernal Machine (U) 0000003D 009A9900 s_061.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003D 009A9900 s_061.mid TrackParseDebug.txt", u8"V.I. Pudovkin (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000003E 009AA610 s_062.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003E 009AA610 s_062.mid TrackParseDebug.txt", u8"V.I. Pudovkin (Topside)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000003F 009AB4A0 s_063.mid", u8"Indiana Jones and the Infernal Machine (U) 0000003F 009AB4A0 s_063.mid TrackParseDebug.txt", u8"V.I. Pudovkin (Volodnikov on the Bridge)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000038 009A5BB8 s_056.mid", u8"Indiana Jones and the Infernal Machine (U) 00000038 009A5BB8 s_056.mid TrackParseDebug.txt", u8"Meroë Pyramids (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000039 009A6B18 s_057.mid", u8"Indiana Jones and the Infernal Machine (U) 00000039 009A6B18 s_057.mid TrackParseDebug.txt", u8"Meroë Pyramids (Alternate)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005B 009B8528 s_091.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005B 009B8528 s_091.mid TrackParseDebug.txt", u8"Meroë Pyramids (Opening the Pyramid)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000054 009B55D0 s_084.mid", u8"Indiana Jones and the Infernal Machine (U) 00000054 009B55D0 s_084.mid TrackParseDebug.txt", u8"Meroë Pyramids (Lighting the Fire 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000055 009B5DF0 s_085.mid", u8"Indiana Jones and the Infernal Machine (U) 00000055 009B5DF0 s_085.mid TrackParseDebug.txt", u8"Meroë Pyramids (Lighting the Fire 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005C 009B8880 s_092.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005C 009B8880 s_092.mid TrackParseDebug.txt", u8"Meroë Pyramids (Shiny Object)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005A 009B7FA0 s_090.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005A 009B7FA0 s_090.mid TrackParseDebug.txt", u8"Meroë Pyramids (Nubian Boy)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000056 009B61B0 s_086.mid", u8"Indiana Jones and the Infernal Machine (U) 00000056 009B61B0 s_086.mid TrackParseDebug.txt", u8"Meroë Pyramids (Jackal Statue 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000057 009B6720 s_087.mid", u8"Indiana Jones and the Infernal Machine (U) 00000057 009B6720 s_087.mid TrackParseDebug.txt", u8"Meroë Pyramids (Jackal Statue 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000059 009B7820 s_089.mid", u8"Indiana Jones and the Infernal Machine (U) 00000059 009B7820 s_089.mid TrackParseDebug.txt", u8"Meroë Pyramids (Mines Open 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000058 009B6D70 s_088.mid", u8"Indiana Jones and the Infernal Machine (U) 00000058 009B6D70 s_088.mid TrackParseDebug.txt", u8"Meroë Pyramids (Mines Open 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000005F 009B9480 s_095.mid", u8"Indiana Jones and the Infernal Machine (U) 0000005F 009B9480 s_095.mid TrackParseDebug.txt", u8"Solomon’s Mines (Motif)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000049 009AFD18 s_073.mid", u8"Indiana Jones and the Infernal Machine (U) 00000049 009AFD18 s_073.mid TrackParseDebug.txt", u8"Solomon’s Mines (Mine Chase)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000064 009BC7C8 s_100.mid", u8"Indiana Jones and the Infernal Machine (U) 00000064 009BC7C8 s_100.mid TrackParseDebug.txt", u8"Nub’s Tomb (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000063 009BBB58 s_099.mid", u8"Indiana Jones and the Infernal Machine (U) 00000063 009BBB58 s_099.mid TrackParseDebug.txt", u8"Nub’s Tomb (Arm of Anubis)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000065 009BD140 s_101.mid", u8"Indiana Jones and the Infernal Machine (U) 00000065 009BD140 s_101.mid TrackParseDebug.txt", u8"Nub’s Tomb (Turner’s Parts)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000007D 009CE6E0 s_125.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007D 009CE6E0 s_125.mid TrackParseDebug.txt", u8"The Infernal Machine (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000074 009C8A58 s_116.mid", u8"Indiana Jones and the Infernal Machine (U) 00000074 009C8A58 s_116.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000075 009C90E8 s_117.mid", u8"Indiana Jones and the Infernal Machine (U) 00000075 009C90E8 s_117.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000076 009C9490 s_118.mid", u8"Indiana Jones and the Infernal Machine (U) 00000076 009C9490 s_118.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 3)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000077 009CA3C8 s_119.mid", u8"Indiana Jones and the Infernal Machine (U) 00000077 009CA3C8 s_119.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 4)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000078 009CB2E8 s_120.mid", u8"Indiana Jones and the Infernal Machine (U) 00000078 009CB2E8 s_120.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 5)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000079 009CB718 s_121.mid", u8"Indiana Jones and the Infernal Machine (U) 00000079 009CB718 s_121.mid TrackParseDebug.txt", u8"The Infernal Machine (Cutscene 6)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000007B 009CCD70 s_123.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007B 009CCD70 s_123.mid TrackParseDebug.txt", u8"The Infernal Machine (Gear Power)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000007E 009CFA80 s_126.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007E 009CFA80 s_126.mid TrackParseDebug.txt", u8"The Infernal Machine (Turner’s Death)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000072 009C76E8 s_114.mid", u8"Indiana Jones and the Infernal Machine (U) 00000072 009C76E8 s_114.mid TrackParseDebug.txt", u8"The Infernal Machine (Machine Completed)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000007C 009CD580 s_124.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007C 009CD580 s_124.mid TrackParseDebug.txt", u8"The Infernal Machine (Horse Ride)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000073 009C80B0 s_115.mid", u8"Indiana Jones and the Infernal Machine (U) 00000073 009C80B0 s_115.mid TrackParseDebug.txt", u8"The Infernal Machine (Horse Ride Alternate)", 0x00 }, // Unused in the game.
{ u8"Indiana Jones and the Infernal Machine (U) 0000007A 009CB9F8 s_122.mid", u8"Indiana Jones and the Infernal Machine (U) 0000007A 009CB9F8 s_122.mid TrackParseDebug.txt", u8"The Infernal Machine (Ending)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000036 009A4D90 s_054.mid", u8"Indiana Jones and the Infernal Machine (U) 00000036 009A4D90 s_054.mid TrackParseDebug.txt", u8"Aetherium (Intro)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006B 009C2818 s_107.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006B 009C2818 s_107.mid TrackParseDebug.txt", u8"Aetherium (Palawan Lagoon Pocket)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006C 009C2E70 s_108.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006C 009C2E70 s_108.mid TrackParseDebug.txt", u8"Aetherium (Meroë Pyramids Pocket)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006D 009C3008 s_109.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006D 009C3008 s_109.mid TrackParseDebug.txt", u8"Aetherium (Tian Shan River Pocket)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006F 009C3628 s_111.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006F 009C3628 s_111.mid TrackParseDebug.txt", u8"Aetherium (Teotihuacan Pocket)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006E 009C3358 s_110.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006E 009C3358 s_110.mid TrackParseDebug.txt", u8"Aetherium (Solomon’s Mines Pocket)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000046 009AF140 s_070.mid", u8"Indiana Jones and the Infernal Machine (U) 00000046 009AF140 s_070.mid TrackParseDebug.txt", u8"Aetherium (Electro-whip)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000006A 009C2120 s_106.mid", u8"Indiana Jones and the Infernal Machine (U) 0000006A 009C2120 s_106.mid TrackParseDebug.txt", u8"Aetherium (Marduk Swoops)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000069 009C01D8 s_105.mid", u8"Indiana Jones and the Infernal Machine (U) 00000069 009C01D8 s_105.mid TrackParseDebug.txt", u8"Aetherium (Forgiveness)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000067 009BD970 s_103.mid", u8"Indiana Jones and the Infernal Machine (U) 00000067 009BD970 s_103.mid TrackParseDebug.txt", u8"Aetherium (Finale 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000068 009BEED0 s_104.mid", u8"Indiana Jones and the Infernal Machine (U) 00000068 009BEED0 s_104.mid TrackParseDebug.txt", u8"Aetherium (Finale 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000062 009BB2A8 s_098.mid", u8"Indiana Jones and the Infernal Machine (U) 00000062 009BB2A8 s_098.mid TrackParseDebug.txt", u8"Return to Peru (Raiders’ Clearing)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000019 0099A0D0 s_025.mid", u8"Indiana Jones and the Infernal Machine (U) 00000019 0099A0D0 s_025.mid TrackParseDebug.txt", u8"Indy’s Theme (A Motif)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001A 0099A638 s_026.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001A 0099A638 s_026.mid TrackParseDebug.txt", u8"Indy’s Theme (B Motif)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000053 009B51F0 s_083.mid", u8"Indiana Jones and the Infernal Machine (U) 00000053 009B51F0 s_083.mid TrackParseDebug.txt", u8"Indy’s Theme (A Weird)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000A 00995190 s_010.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000A 00995190 s_010.mid TrackParseDebug.txt", u8"Awe Chord 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000B 009953A0 s_011.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000B 009953A0 s_011.mid TrackParseDebug.txt", u8"Awe Chord 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000C 009956B0 s_012.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000C 009956B0 s_012.mid TrackParseDebug.txt", u8"Awesome 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000D 00995AC0 s_013.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000D 00995AC0 s_013.mid TrackParseDebug.txt", u8"Awesome 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000E 00995E30 s_014.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000E 00995E30 s_014.mid TrackParseDebug.txt", u8"Awesome 3", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000000F 00996120 s_015.mid", u8"Indiana Jones and the Infernal Machine (U) 0000000F 00996120 s_015.mid TrackParseDebug.txt", u8"Danger 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000010 00996660 s_016.mid", u8"Indiana Jones and the Infernal Machine (U) 00000010 00996660 s_016.mid TrackParseDebug.txt", u8"Danger 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000011 00996930 s_017.mid", u8"Indiana Jones and the Infernal Machine (U) 00000011 00996930 s_017.mid TrackParseDebug.txt", u8"Danger 3", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000012 00996A58 s_018.mid", u8"Indiana Jones and the Infernal Machine (U) 00000012 00996A58 s_018.mid TrackParseDebug.txt", u8"Eerie 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000013 00997160 s_019.mid", u8"Indiana Jones and the Infernal Machine (U) 00000013 00997160 s_019.mid TrackParseDebug.txt", u8"Eerie 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000014 00997970 s_020.mid", u8"Indiana Jones and the Infernal Machine (U) 00000014 00997970 s_020.mid TrackParseDebug.txt", u8"Full Action", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000015 00998E00 s_021.mid", u8"Indiana Jones and the Infernal Machine (U) 00000015 00998E00 s_021.mid TrackParseDebug.txt", u8"Indy Calm", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000016 00999150 s_022.mid", u8"Indiana Jones and the Infernal Machine (U) 00000016 00999150 s_022.mid TrackParseDebug.txt", u8"Indy Dies", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000017 00999A18 s_023.mid", u8"Indiana Jones and the Infernal Machine (U) 00000017 00999A18 s_023.mid TrackParseDebug.txt", u8"Indy Relief", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000018 00999C90 s_024.mid", u8"Indiana Jones and the Infernal Machine (U) 00000018 00999C90 s_024.mid TrackParseDebug.txt", u8"Indy Whip", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001B 0099A760 s_027.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001B 0099A760 s_027.mid TrackParseDebug.txt", u8"Machine Part", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001C 0099ABF8 s_028.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001C 0099ABF8 s_028.mid TrackParseDebug.txt", u8"Magic 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001D 0099AF68 s_029.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001D 0099AF68 s_029.mid TrackParseDebug.txt", u8"Magic 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001E 0099B1D0 s_030.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001E 0099B1D0 s_030.mid TrackParseDebug.txt", u8"Russians (Bold 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000001F 0099BCE8 s_031.mid", u8"Indiana Jones and the Infernal Machine (U) 0000001F 0099BCE8 s_031.mid TrackParseDebug.txt", u8"Russians (Bold 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000020 0099C1B0 s_032.mid", u8"Indiana Jones and the Infernal Machine (U) 00000020 0099C1B0 s_032.mid TrackParseDebug.txt", u8"Russians (Bold 3)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000021 0099C880 s_033.mid", u8"Indiana Jones and the Infernal Machine (U) 00000021 0099C880 s_033.mid TrackParseDebug.txt", u8"Russians (Bold 4)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000022 0099CAC0 s_034.mid", u8"Indiana Jones and the Infernal Machine (U) 00000022 0099CAC0 s_034.mid TrackParseDebug.txt", u8"Russians (Bold 5)", 0x00 },
// { u8"Indiana Jones and the Infernal Machine (U) 00000023 0099CDF8 s_035.mid", u8"Indiana Jones and the Infernal Machine (U) 00000023 0099CDF8 s_035.mid TrackParseDebug.txt", u8"Russians (Bold 6)", 0x00 }, Duplicate of Bold 4
{ u8"Indiana Jones and the Infernal Machine (U) 00000024 0099D038 s_036.mid", u8"Indiana Jones and the Infernal Machine (U) 00000024 0099D038 s_036.mid TrackParseDebug.txt", u8"Russians (Reminder 1)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000025 0099D518 s_037.mid", u8"Indiana Jones and the Infernal Machine (U) 00000025 0099D518 s_037.mid TrackParseDebug.txt", u8"Russians (Reminder 2)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000026 0099D798 s_038.mid", u8"Indiana Jones and the Infernal Machine (U) 00000026 0099D798 s_038.mid TrackParseDebug.txt", u8"Russians (Reminder 3)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000027 0099DA88 s_039.mid", u8"Indiana Jones and the Infernal Machine (U) 00000027 0099DA88 s_039.mid TrackParseDebug.txt", u8"Russians (Subdued)", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000028 0099DE68 s_040.mid", u8"Indiana Jones and the Infernal Machine (U) 00000028 0099DE68 s_040.mid TrackParseDebug.txt", u8"Strange", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000029 0099ED40 s_041.mid", u8"Indiana Jones and the Infernal Machine (U) 00000029 0099ED40 s_041.mid TrackParseDebug.txt", u8"Surprise Chord", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000002A 0099F270 s_042.mid", u8"Indiana Jones and the Infernal Machine (U) 0000002A 0099F270 s_042.mid TrackParseDebug.txt", u8"Treasure 1", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 00000066 009BD618 s_102.mid", u8"Indiana Jones and the Infernal Machine (U) 00000066 009BD618 s_102.mid TrackParseDebug.txt", u8"Arrive", 0x00 }, // This is the sound effect when the loading screen is done in the PC version.
// { u8"Indiana Jones and the Infernal Machine (U) 00000088 009DE540 s_136.mid", u8"Indiana Jones and the Infernal Machine (U) 00000088 009DE540 s_136.mid TrackParseDebug.txt", u8"Flourish", 0x00 }, Duplicate of Indy's Whip
{ u8"Indiana Jones and the Infernal Machine (U) 00000089 009DE980 s_137.mid", u8"Indiana Jones and the Infernal Machine (U) 00000089 009DE980 s_137.mid TrackParseDebug.txt", u8"Treasure 2", 0x00 },
{ u8"Indiana Jones and the Infernal Machine (U) 0000008A 009DEF40 s_138.mid", u8"Indiana Jones and the Infernal Machine (U) 0000008A 009DEF40 s_138.mid TrackParseDebug.txt", u8"Find", 0x00 }, // Not sure what this is.
{ u8"Indiana Jones and the Infernal Machine (U) 00000082 009D2D38 s_130.mid", u8"Indiana Jones and the Infernal Machine (U) 00000082 009D2D38 s_130.mid TrackParseDebug.txt", u8"Credits", 0x00 },
// { u8"Indiana Jones and the Infernal Machine (U) 00000000 0098EF88 s_000.mid", u8"Indiana Jones and the Infernal Machine (U) 00000000 0098EF88 s_000.mid TrackParseDebug.txt", u8"Untitled", 0x00 }, These are the sound effects that play during the N64 logos.
