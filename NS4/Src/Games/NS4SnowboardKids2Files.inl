#define NS4_GAME							u8"Snowboard Kids 2"
#define NS4_COMPOSERS						u8"Tomohiko Sato, Isao Kasai, and Sayuri Yamamoto"
#define NS4_YEAR							u8"1999"
#define NS4_FOLDER							u8"Snowboard Kids 2"

#define NS4_SNG_FLAGS						(ns4::CSngDriver::NS4_SF_REST_SETS_VELOCITY | ns4::CSngDriver::NS4_SF_ENV_COUNT | ns4::CSngDriver::NS4_SF_UNSIGNED_FRAMES | \
												ns4::CSngDriver::NS4_SF_U8_FOR_PITCH_BEND | ns4::CSngDriver::NS4_SF_BEND_RANGE_SQUARES | ns4::CSngDriver::NS4_SF_SIGNED_ENV_RATES | \
												ns4::CSngDriver::NS4_SF_VIBRATO_HOLDS | ns4::CSngDriver::NS4_SF_VOLUME_ON_PB_FRAME | ns4::CSngDriver::NS4_SF_RAW_VELOCITY | \
												ns4::CSngDriver::NS4_SF_VELOCITY_OFF_AT_START)
#define NS4_DRIVER_SYNTH_HZ					22050.0
#define NS4_ORIG_HZ							22047
#define NS4_REVERB_TRACKS					1
#define NS4_REVERB							ns4::CReverb::NS4_T_LIBULTRA_BIGROOM_0
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\Snowboard Kids 2\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"

#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0

{ u8"Snowboard Kids 2 (U) 0000001F 006A7210.mid", u8"Snowboard Kids 2 (U) 0000001F 006A7210.mid TrackParseDebug.txt", u8"Viva! Snowboard Kids! (Opening)", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000000 006848B0.mid", u8"Snowboard Kids 2 (U) 00000000 006848B0.mid TrackParseDebug.txt", u8"Viva! Snowboard Kids!", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000018 006A2150.mid", u8"Snowboard Kids 2 (U) 00000018 006A2150.mid TrackParseDebug.txt", u8"School Theme", 0x03 },
{ u8"Snowboard Kids 2 (U) 00000002 00686D40.mid", u8"Snowboard Kids 2 (U) 00000002 00686D40.mid TrackParseDebug.txt", u8"Course Select", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000001 00686740.mid", u8"Snowboard Kids 2 (U) 00000001 00686740.mid TrackParseDebug.txt", u8"Preparation for Race", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000003 00687070.mid", u8"Snowboard Kids 2 (U) 00000003 00687070.mid TrackParseDebug.txt", u8"Theme of Snow Town", 0x02 },
{ u8"Snowboard Kids 2 (U) 00000004 006884D0.mid", u8"Snowboard Kids 2 (U) 00000004 006884D0.mid TrackParseDebug.txt", u8"Shop Theme", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000005 00688950.mid", u8"Snowboard Kids 2 (U) 00000005 00688950.mid TrackParseDebug.txt", u8"Changing Rules", 0x01,
	1, {
		{ ns4::CMidiFile::NS4_ES_MASTER, ns4::CMidiFile::NS4_E_GLOBAL_IGNORE_LOOPS },
	},
},
{ u8"Snowboard Kids 2 (U) 00000006 00688C40.mid", u8"Snowboard Kids 2 (U) 00000006 00688C40.mid TrackParseDebug.txt", u8"Ready…Go!", 0x01 },
{ u8"Snowboard Kids 2 (U) 0000000C 0068D260.mid", u8"Snowboard Kids 2 (U) 0000000C 0068D260.mid TrackParseDebug.txt", u8"Snowboard Street", 0x02 },
{ u8"Snowboard Kids 2 (U) 00000013 00699E00.mid", u8"Snowboard Kids 2 (U) 00000013 00699E00.mid TrackParseDebug.txt", u8"X-Course", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000000B 0068B4A0.mid", u8"Snowboard Kids 2 (U) 0000000B 0068B4A0.mid TrackParseDebug.txt", u8"Sunny Mountain", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000012 006989D0.mid", u8"Snowboard Kids 2 (U) 00000012 006989D0.mid TrackParseDebug.txt", u8"Turtle Island", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000010 006951A0.mid", u8"Snowboard Kids 2 (U) 00000010 006951A0.mid TrackParseDebug.txt", u8"Jingle Town", 0x02 },
{ u8"Snowboard Kids 2 (U) 0000000D 0068F7F0.mid", u8"Snowboard Kids 2 (U) 0000000D 0068F7F0.mid TrackParseDebug.txt", u8"Wendy’s House", 0x01 },
{ u8"Snowboard Kids 2 (U) 0000000E 00691680.mid", u8"Snowboard Kids 2 (U) 0000000E 00691680.mid TrackParseDebug.txt", u8"Linda’s Castle", 0x02 },
{ u8"Snowboard Kids 2 (U) 0000000F 00693CE0.mid", u8"Snowboard Kids 2 (U) 0000000F 00693CE0.mid TrackParseDebug.txt", u8"Crazy Jungle", 0x02 },
{ u8"Snowboard Kids 2 (U) 00000011 00696A60.mid", u8"Snowboard Kids 2 (U) 00000011 00696A60.mid TrackParseDebug.txt", u8"Starlight Highway", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000014 0069D1D0.mid", u8"Snowboard Kids 2 (U) 00000014 0069D1D0.mid TrackParseDebug.txt", u8"Haunted House", 0x02 },
{ u8"Snowboard Kids 2 (U) 00000015 0069E750.mid", u8"Snowboard Kids 2 (U) 00000015 0069E750.mid TrackParseDebug.txt", u8"Ice Land", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000001E 006A6510.mid", u8"Snowboard Kids 2 (U) 0000001E 006A6510.mid TrackParseDebug.txt", u8"VS Snowman Robot", 0x02 },
{ u8"Snowboard Kids 2 (U) 00000016 0069FFA0.mid", u8"Snowboard Kids 2 (U) 00000016 0069FFA0.mid TrackParseDebug.txt", u8"VS Damien Robot", 0x03 },
{ u8"Snowboard Kids 2 (U) 00000007 00688F30.mid", u8"Snowboard Kids 2 (U) 00000007 00688F30.mid TrackParseDebug.txt", u8"You Win", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000008 00689220.mid", u8"Snowboard Kids 2 (U) 00000008 00689220.mid TrackParseDebug.txt", u8"You Lose", 0x01 },
{ u8"Snowboard Kids 2 (U) 00000009 00689460.mid", u8"Snowboard Kids 2 (U) 00000009 00689460.mid TrackParseDebug.txt", u8"Finish", 0x01 },
{ u8"Snowboard Kids 2 (U) 0000001A 006A3E30.mid", u8"Snowboard Kids 2 (U) 0000001A 006A3E30.mid TrackParseDebug.txt", u8"Enter Damien", 0x03 },
{ u8"Snowboard Kids 2 (U) 00000017 006A1650.mid", u8"Snowboard Kids 2 (U) 00000017 006A1650.mid TrackParseDebug.txt", u8"Let All Be Noisy", 0x03 },
{ u8"Snowboard Kids 2 (U) 00000019 006A37D0.mid", u8"Snowboard Kids 2 (U) 00000019 006A37D0.mid TrackParseDebug.txt", u8"Hurry! Hurry!", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000001B 006A4780.mid", u8"Snowboard Kids 2 (U) 0000001B 006A4780.mid TrackParseDebug.txt", u8"Let’s Go!", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000001C 006A4FF0.mid", u8"Snowboard Kids 2 (U) 0000001C 006A4FF0.mid TrackParseDebug.txt", u8"Throbbing Scarry", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000001D 006A5E20.mid", u8"Snowboard Kids 2 (U) 0000001D 006A5E20.mid TrackParseDebug.txt", u8"Damien’s Theme", 0x03 },
{ u8"Snowboard Kids 2 (U) 0000000A 006897C0.mid", u8"Snowboard Kids 2 (U) 0000000A 006897C0.mid TrackParseDebug.txt", u8"Song of Snowboard Kids", 0x02 },