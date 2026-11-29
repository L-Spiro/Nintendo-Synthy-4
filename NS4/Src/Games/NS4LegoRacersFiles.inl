#define NS4_GAME							u8"LEGO Racers"
#define NS4_COMPOSERS						u8"Eric Nofsinger"
#define NS4_YEAR							u8"1999"
#define NS4_FOLDER							u8"LEGO Racers"
#define NS4_BANK							u8"00"
#define NS4_REVERB_TRACKS					1
#define NS4_REVERB							ns4::CReverb::NS4_T_LIBULTRA_BIGROOM_0
#define NS4_ORIG_HZ							28805
#define NS4_SNG_FLAGS						(ns4::CSngDriver::NS4_SF_REST_SETS_VELOCITY | ns4::CSngDriver::NS4_SF_ENV_COUNT)
#define NS4_DRIVER_SYNTH_HZ					28800.0
#define NS4_CURVE							20.0
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\LEGO Racers\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"
#define NS4_NO_PROGRAM_CHANGE_SORT			true
#define NS4_PROG_CHANGE_SETS_VOL_PAN		false
#define NS4_ADSR_IN_MIDI					true
#define NS4_TUNE_IN_MIDI					true
#define NS4_ENV_MULTIPLIER					(1.0)
#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0

{ u8"LEGO Racers (U) (M10) 00000014 0026536C.mid", u8"LEGO Racers (U) (M10) 00000014 0026536C.mid TrackParseDebug.txt", u8"Nintendo 64 Logo", 0 },
{ u8"LEGO Racers (U) (M10) 00000013 00264D80.mid", u8"LEGO Racers (U) (M10) 00000013 00264D80.mid TrackParseDebug.txt", u8"LEGO Media Logo", 0 },
{ u8"LEGO Racers (U) (M10) 00000010 0025EE04.mid", u8"LEGO Racers (U) (M10) 00000010 0025EE04.mid TrackParseDebug.txt", u8"High Voltage Software Logo", 0,
	2,
	{
		{ NS4_SET_CURSOR_BY_TIME( 482.0 * 480.0 / NS4_ORIG_HZ ), },
		{ ns4::CMidiFile::NS4_ES_MASTER, ns4::CMidiFile::NS4_E_GLOBAL_TRIM_OPENING_SILENCE_TO_CURSOR },
	}
},
{ u8"LEGO Racers (U) (M10) 00000011 0025F3B4.mid", u8"LEGO Racers (U) (M10) 00000011 0025F3B4.mid TrackParseDebug.txt", u8"Intro", 0 },
{ u8"LEGO Racers (U) (M10) 00000000 0024F9D8.mid", u8"LEGO Racers (U) (M10) 00000000 0024F9D8.mid TrackParseDebug.txt", u8"Main Menu", 0 },
{ u8"LEGO Racers (U) (M10) 00000001 00253312.mid", u8"LEGO Racers (U) (M10) 00000001 00253312.mid TrackParseDebug.txt", u8"Build", 0 },
{ u8"LEGO Racers (U) (M10) 0000004A 00FC57EE.mid", u8"LEGO Racers (U) (M10) 0000004A 00FC57EE.mid TrackParseDebug.txt", u8"Test Track", 0 },
{ u8"LEGO Racers (U) (M10) 00000015 008C6ADC.mid", u8"LEGO Racers (U) (M10) 00000015 008C6ADC.mid TrackParseDebug.txt", u8"Race Start", 0 },
{ u8"LEGO Racers (U) (M10) 0000001A 009485F2.mid", u8"LEGO Racers (U) (M10) 0000001A 009485F2.mid TrackParseDebug.txt", u8"Imperial Grand Prix", 0 },
{ u8"LEGO Racers (U) (M10) 00000026 00AE564A.mid", u8"LEGO Racers (U) (M10) 00000026 00AE564A.mid TrackParseDebug.txt", u8"Dark Forest Dash", 0 },
{ u8"LEGO Racers (U) (M10) 00000022 00A62DB0.mid", u8"LEGO Racers (U) (M10) 00000022 00A62DB0.mid TrackParseDebug.txt", u8"Magma Moon Marathon", 0 },
{ u8"LEGO Racers (U) (M10) 0000001E 009CDC44.mid", u8"LEGO Racers (U) (M10) 0000001E 009CDC44.mid TrackParseDebug.txt", u8"Desert Adventure Dragway", 0 },
{ u8"LEGO Racers (U) (M10) 0000002A 00B818E0.mid", u8"LEGO Racers (U) (M10) 0000002A 00B818E0.mid TrackParseDebug.txt", u8"Tribal Island Trail", 0 },
{ u8"LEGO Racers (U) (M10) 00000016 008C6DA6.mid", u8"LEGO Racers (U) (M10) 00000016 008C6DA6.mid TrackParseDebug.txt", u8"Royal Knights Raceway", 0 },
{ u8"LEGO Racers (U) (M10) 00000032 00C7FCBE.mid", u8"LEGO Racers (U) (M10) 00000032 00C7FCBE.mid TrackParseDebug.txt", u8"Ice Planet Pathway", 0 },
{ u8"LEGO Racers (U) (M10) 0000002E 00C07886.mid", u8"LEGO Racers (U) (M10) 0000002E 00C07886.mid TrackParseDebug.txt", u8"Amazon Adventure Alley", 0 },
{ u8"LEGO Racers (U) (M10) 00000036 00D25AE0.mid", u8"LEGO Racers (U) (M10) 00000036 00D25AE0.mid TrackParseDebug.txt", u8"Knightmare-athon", 0 },
{ u8"LEGO Racers (U) (M10) 0000003A 00DD0AE8.mid", u8"LEGO Racers (U) (M10) 0000003A 00DD0AE8.mid TrackParseDebug.txt", u8"Pirate Skull Pass", 0 },
{ u8"LEGO Racers (U) (M10) 0000003E 00E64EA4.mid", u8"LEGO Racers (U) (M10) 0000003E 00E64EA4.mid TrackParseDebug.txt", u8"Adventure Temple Trail", 0 },
{ u8"LEGO Racers (U) (M10) 00000042 00EE38E0.mid", u8"LEGO Racers (U) (M10) 00000042 00EE38E0.mid TrackParseDebug.txt", u8"Alien Rally Asteroid", 0 },
{ u8"LEGO Racers (U) (M10) 00000046 00F692E2.mid", u8"LEGO Racers (U) (M10) 00000046 00F692E2.mid TrackParseDebug.txt", u8"Rocket Racer Run", 0 },



{ u8"LEGO Racers (U) (M10) 00000005 00257716.mid", u8"LEGO Racers (U) (M10) 00000005 00257716.mid TrackParseDebug.txt", u8"Captain Redbeard Intro", 0 },
{ u8"LEGO Racers (U) (M10) 00000006 0025800E.mid", u8"LEGO Racers (U) (M10) 00000006 0025800E.mid TrackParseDebug.txt", u8"King Kahuka Intro", 0 },
{ u8"LEGO Racers (U) (M10) 00000007 00258A76.mid", u8"LEGO Racers (U) (M10) 00000007 00258A76.mid TrackParseDebug.txt", u8"Basil The Batlord Intro", 0 },
{ u8"LEGO Racers (U) (M10) 00000008 00258FC0.mid", u8"LEGO Racers (U) (M10) 00000008 00258FC0.mid TrackParseDebug.txt", u8"Johnny Thunder Intro", 0 },
{ u8"LEGO Racers (U) (M10) 00000009 00259E3E.mid", u8"LEGO Racers (U) (M10) 00000009 00259E3E.mid TrackParseDebug.txt", u8"Baron Von Barron Intro", 0 },
{ u8"LEGO Racers (U) (M10) 0000000A 0025A68E.mid", u8"LEGO Racers (U) (M10) 0000000A 0025A68E.mid TrackParseDebug.txt", u8"Gypsy Moth Intro", 0 },
{ u8"LEGO Racers (U) (M10) 0000000C 0025B886.mid", u8"LEGO Racers (U) (M10) 0000000C 0025B886.mid TrackParseDebug.txt", u8"Rocket Racer Intro", 0 },

{ u8"LEGO Racers (U) (M10) 00000017 008C9C44.mid", u8"LEGO Racers (U) (M10) 00000017 008C9C44.mid TrackParseDebug.txt", u8"Race Win", 0 },
{ u8"LEGO Racers (U) (M10) 00000018 008CA270.mid", u8"LEGO Racers (U) (M10) 00000018 008CA270.mid TrackParseDebug.txt", u8"Race Lose", 0 },
{ u8"LEGO Racers (U) (M10) 00000002 0025626A.mid", u8"LEGO Racers (U) (M10) 00000002 0025626A.mid TrackParseDebug.txt", u8"1st Place Circuit", 0 },
{ u8"LEGO Racers (U) (M10) 00000003 0025683C.mid", u8"LEGO Racers (U) (M10) 00000003 0025683C.mid TrackParseDebug.txt", u8"2nd Place Circuit", 0 },
{ u8"LEGO Racers (U) (M10) 00000004 00256E52.mid", u8"LEGO Racers (U) (M10) 00000004 00256E52.mid TrackParseDebug.txt", u8"3rd Place Circuit", 0 },

{ u8"LEGO Racers (U) (M10) 0000000B 0025B13E.mid", u8"LEGO Racers (U) (M10) 0000000B 0025B13E.mid TrackParseDebug.txt", u8"Lose Circuit", 0,
	2,
	{
		{ NS4_SNG_SET_TEMPO_SCALE( 216 ) },
		{ NS4_SNG_SET_FREQ_OFFSET( 9.33 ) },
	}
},

{ u8"LEGO Racers (U) (M10) 0000000D 0025CA5E.mid", u8"LEGO Racers (U) (M10) 0000000D 0025CA5E.mid TrackParseDebug.txt", u8"Boss Car Unlock", 0 },
{ u8"LEGO Racers (U) (M10) 0000000E 0025D50A.mid", u8"LEGO Racers (U) (M10) 0000000E 0025D50A.mid TrackParseDebug.txt", u8"Rocket Racer Car Unlock", 0 },
{ u8"LEGO Racers (U) (M10) 0000000F 0025E526.mid", u8"LEGO Racers (U) (M10) 0000000F 0025E526.mid TrackParseDebug.txt", u8"Veronica Voltage Win", 0 },


{ u8"LEGO Racers (U) (M10) 00000012 0026130A.mid", u8"LEGO Racers (U) (M10) 00000012 0026130A.mid TrackParseDebug.txt", u8"Credits", 0 },










//{ u8"LEGO Racers (U) (M10) 00000019 00948328.mid", u8"LEGO Racers (U) (M10) 00000019 00948328.mid TrackParseDebug.txt", u8"Race Start", 0 },

//{ u8"LEGO Racers (U) (M10) 0000001B 0094A4BE.mid", u8"LEGO Racers (U) (M10) 0000001B 0094A4BE.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 0000001C 0094AAEA.mid", u8"LEGO Racers (U) (M10) 0000001C 0094AAEA.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 0000001D 009CD97A.mid", u8"LEGO Racers (U) (M10) 0000001D 009CD97A.mid TrackParseDebug.txt", u8"0000001D 009CD97A", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000001F 009D0936.mid", u8"LEGO Racers (U) (M10) 0000001F 009D0936.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000020 009D0F62.mid", u8"LEGO Racers (U) (M10) 00000020 009D0F62.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000021 00A62AE6.mid", u8"LEGO Racers (U) (M10) 00000021 00A62AE6.mid TrackParseDebug.txt", u8"00000021 00A62AE6", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000023 00A65EFE.mid", u8"LEGO Racers (U) (M10) 00000023 00A65EFE.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000024 00A6652A.mid", u8"LEGO Racers (U) (M10) 00000024 00A6652A.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000025 00AE5380.mid", u8"LEGO Racers (U) (M10) 00000025 00AE5380.mid TrackParseDebug.txt", u8"00000025 00AE5380", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000027 00AE8816.mid", u8"LEGO Racers (U) (M10) 00000027 00AE8816.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000028 00AE8E42.mid", u8"LEGO Racers (U) (M10) 00000028 00AE8E42.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000029 00B81616.mid", u8"LEGO Racers (U) (M10) 00000029 00B81616.mid TrackParseDebug.txt", u8"00000029 00B81616", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000002B 00B84C8E.mid", u8"LEGO Racers (U) (M10) 0000002B 00B84C8E.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 0000002C 00B852BA.mid", u8"LEGO Racers (U) (M10) 0000002C 00B852BA.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 0000002D 00C075BC.mid", u8"LEGO Racers (U) (M10) 0000002D 00C075BC.mid TrackParseDebug.txt", u8"0000002D 00C075BC", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000002F 00C09DC8.mid", u8"LEGO Racers (U) (M10) 0000002F 00C09DC8.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000030 00C0A3F4.mid", u8"LEGO Racers (U) (M10) 00000030 00C0A3F4.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000031 00C7F9F4.mid", u8"LEGO Racers (U) (M10) 00000031 00C7F9F4.mid TrackParseDebug.txt", u8"00000031 00C7F9F4", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000033 00C826DE.mid", u8"LEGO Racers (U) (M10) 00000033 00C826DE.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000034 00C82D0A.mid", u8"LEGO Racers (U) (M10) 00000034 00C82D0A.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000035 00D25816.mid", u8"LEGO Racers (U) (M10) 00000035 00D25816.mid TrackParseDebug.txt", u8"00000035 00D25816", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000037 00D27C9C.mid", u8"LEGO Racers (U) (M10) 00000037 00D27C9C.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000038 00D282C8.mid", u8"LEGO Racers (U) (M10) 00000038 00D282C8.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000039 00DD081E.mid", u8"LEGO Racers (U) (M10) 00000039 00DD081E.mid TrackParseDebug.txt", u8"00000039 00DD081E", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000003B 00DD3820.mid", u8"LEGO Racers (U) (M10) 0000003B 00DD3820.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 0000003C 00DD3E4C.mid", u8"LEGO Racers (U) (M10) 0000003C 00DD3E4C.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 0000003D 00E64BDA.mid", u8"LEGO Racers (U) (M10) 0000003D 00E64BDA.mid TrackParseDebug.txt", u8"0000003D 00E64BDA", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000003F 00E688A6.mid", u8"LEGO Racers (U) (M10) 0000003F 00E688A6.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000040 00E68ED2.mid", u8"LEGO Racers (U) (M10) 00000040 00E68ED2.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000041 00EE3616.mid", u8"LEGO Racers (U) (M10) 00000041 00EE3616.mid TrackParseDebug.txt", u8"00000041 00EE3616", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000043 00EE6538.mid", u8"LEGO Racers (U) (M10) 00000043 00EE6538.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000044 00EE6B64.mid", u8"LEGO Racers (U) (M10) 00000044 00EE6B64.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000045 00F69018.mid", u8"LEGO Racers (U) (M10) 00000045 00F69018.mid TrackParseDebug.txt", u8"00000045 00F69018", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 00000047 00F6BB86.mid", u8"LEGO Racers (U) (M10) 00000047 00F6BB86.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 00000048 00F6C1B2.mid", u8"LEGO Racers (U) (M10) 00000048 00F6C1B2.mid TrackParseDebug.txt", u8"Race Lose", 0 },
//{ u8"LEGO Racers (U) (M10) 00000049 00FC5524.mid", u8"LEGO Racers (U) (M10) 00000049 00FC5524.mid TrackParseDebug.txt", u8"00000049 00FC5524", 0 },	// Copy of 00000019 00948328.

//{ u8"LEGO Racers (U) (M10) 0000004B 00FC7F76.mid", u8"LEGO Racers (U) (M10) 0000004B 00FC7F76.mid TrackParseDebug.txt", u8"Race Win", 0 },
//{ u8"LEGO Racers (U) (M10) 0000004C 00FC85A2.mid", u8"LEGO Racers (U) (M10) 0000004C 00FC85A2.mid TrackParseDebug.txt", u8"Race Lose", 0 },
