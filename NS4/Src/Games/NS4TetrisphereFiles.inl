#define NS4_GAME							u8"Tetrisphere"
#define NS4_COMPOSERS						u8"Neil Voss"
#define NS4_YEAR							u8"1997"
#define NS4_FOLDER							u8"Tetrisphere"
#define NS4_BANK							u8"00"
#define NS4_DRIVER_SYNTH_HZ					40000.0
#define NS4_ORIG_HZ							40001
#define NS4_DCM_MASTER_VOLUME				0x4FFF
#define NS4_IGNORE_REVERB					true
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\Tetrisphere\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"

#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0

{ u8"Tetrisphere (U) 00000000 000CE56A.dcm", u8"", u8"Prophetic (Title)", 0x00 },
{ u8"Tetrisphere (U) 00000001 000D4622.dcm", u8"", u8"Azule Lux", 0x00 },
{ u8"Tetrisphere (U) 00000002 000E7B1E.dcm", u8"", u8"Martist", 0x00 },
{ u8"Tetrisphere (U) 00000003 000ED95C.dcm", u8"", u8"Compliant Confuse", 0x00 },
{ u8"Tetrisphere (U) 00000004 00107964.dcm", u8"", u8"Faze", 0x00 },
{ u8"Tetrisphere (U) 00000005 00110A2C.dcm", u8"", u8"Flim Flam", 0x00 },
{ u8"Tetrisphere (U) 00000006 00114100.dcm", u8"", u8"Manic Drum Mix", 0x00 },
{ u8"Tetrisphere (U) 00000007 001239D2.dcm", u8"", u8"Hallucid", 0x00 },
{ u8"Tetrisphere (U) 00000008 00137BEC.dcm", u8"", u8"Perpetuate 303", 0x00 },
{ u8"Tetrisphere (U) 00000009 0013F250.dcm", u8"", u8"Phony", 0x00 },
{ u8"Tetrisphere (U) 0000000A 001436CE.dcm", u8"", u8"T. Grey", 0x00 },
{ u8"Tetrisphere (U) 0000000B 00163A9C.dcm", u8"", u8"Learn", 0x00 },
{ u8"Tetrisphere (U) 0000000C 0016EEA2.dcm", u8"", u8"Zyp Zyp", 0x00 },
{ u8"Tetrisphere (U) 0000000D 0017CB86.dcm", u8"", u8"Extol", 0x00 },
{ u8"Tetrisphere (U) 0000000E 0018444A.dcm", u8"", u8"Magic Fluter", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 0000000F 00186B54.dcm", u8"", u8"Spooky Baby", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000010 00189EBE.dcm", u8"", u8"Zooming Car", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000011 0018D75E.dcm", u8"", u8"Cheddar Funk", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000012 00190EC4.dcm", u8"", u8"Snowy Mushrooms", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000013 00193036.dcm", u8"", u8"Dog Robot", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000014 001959B6.dcm", u8"", u8"Sappy", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000015 0019B0E8.dcm", u8"", u8"Skank Bowl Fight", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000016 0019E800.dcm", u8"", u8"Birthday Bumps", 0x00,
	1, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x6FFF },
	   } },
{ u8"Tetrisphere (U) 00000017 001A23CC.dcm", u8"", u8"Jingle 01", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000018 001A2950.dcm", u8"", u8"Jingle 02", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000019 001A2B76.dcm", u8"", u8"Jingle 03", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001A 001A2BB6.dcm", u8"", u8"Jingle 04", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001B 001A2E6C.dcm", u8"", u8"Jingle 05", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001C 001A3318.dcm", u8"", u8"Jingle 06", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001D 001A357A.dcm", u8"", u8"Jingle 07", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001E 001A38D4.dcm", u8"", u8"Jingle 08", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000001F 001A3C48.dcm", u8"", u8"Jingle 09", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000020 001A3D64.dcm", u8"", u8"Jingle 10", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000021 001A41DC.dcm", u8"", u8"Jingle 11", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000022 001A46D8.dcm", u8"", u8"Jingle 12", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000023 001A488E.dcm", u8"", u8"Jingle 13", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000024 001A949C.dcm", u8"", u8"Jingle 14", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000025 001AA8A4.dcm", u8"", u8"Jingle 15", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000026 001AAA14.dcm", u8"", u8"Jingle 16", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000027 001AB012.dcm", u8"", u8"Jingle 17", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000028 001ACE48.dcm", u8"", u8"Jingle 18", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000029 001AD248.dcm", u8"", u8"Jingle 19", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002A 001AD6A4.dcm", u8"", u8"Jingle 20", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002B 001ADB1E.dcm", u8"", u8"Jingle 21", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002C 001ADB6A.dcm", u8"", u8"Jingle 22", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002D 001AE054.dcm", u8"", u8"Jingle 23", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002E 001AE63C.dcm", u8"", u8"Jingle 24", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000002F 001AE8E8.dcm", u8"", u8"Jingle 25", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000030 001AEE62.dcm", u8"", u8"Jingle 26", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000031 001AEF7E.dcm", u8"", u8"Jingle 27", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000032 001AF2BC.dcm", u8"", u8"Jingle 28", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000033 001AF896.dcm", u8"", u8"Jingle 29", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000034 001AFA02.dcm", u8"", u8"Jingle 30", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000035 001AFCCC.dcm", u8"", u8"Jingle 31", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000036 001B0DD4.dcm", u8"", u8"Jingle 32", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000037 001B1AA8.dcm", u8"", u8"Jingle 33", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000038 001B53E8.dcm", u8"", u8"Jingle 34", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000039 001B5EDA.dcm", u8"", u8"Jingle 35", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003A 001B83D4.dcm", u8"", u8"Jingle 36", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003B 001B8A50.dcm", u8"", u8"Jingle 37", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003C 001B91C6.dcm", u8"", u8"Jingle 38", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003D 001B992C.dcm", u8"", u8"Jingle 39", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003E 001BA35E.dcm", u8"", u8"Jingle 40", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000003F 001BA94A.dcm", u8"", u8"Jingle 41", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000040 001BB644.dcm", u8"", u8"Jingle 42", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000041 001BFE24.dcm", u8"", u8"Jingle 43", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000042 001C01E0.dcm", u8"", u8"Jingle 44", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000043 001C0E86.dcm", u8"", u8"Jingle 45", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000044 001C0FBC.dcm", u8"", u8"Jingle 46", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000045 001C13EC.dcm", u8"", u8"Jingle 47", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000046 001C1BFA.dcm", u8"", u8"Jingle 48", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000047 001C1EDA.dcm", u8"", u8"Jingle 49", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000048 001C2582.dcm", u8"", u8"Jingle 50", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000049 001C3340.dcm", u8"", u8"Jingle 51", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004A 001C3F2C.dcm", u8"", u8"Jingle 52", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004B 001C4718.dcm", u8"", u8"Jingle 53", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004C 001C50DC.dcm", u8"", u8"Jingle 54", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004D 001CC7C2.dcm", u8"", u8"Jingle 55", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004E 001CCC42.dcm", u8"", u8"Jingle 56", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000004F 001CCF2C.dcm", u8"", u8"Jingle 57", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000050 001CD14C.dcm", u8"", u8"Jingle 58", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000051 001CD3A8.dcm", u8"", u8"Jingle 59", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000052 001CD52E.dcm", u8"", u8"Jingle 60", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000053 001CD6B4.dcm", u8"", u8"Jingle 61", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000054 001CD84A.dcm", u8"", u8"Jingle 62", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000055 001CDCA2.dcm", u8"", u8"Jingle 63", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000056 001CDEB2.dcm", u8"", u8"Jingle 64", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000057 001CFBA6.dcm", u8"", u8"Jingle 65", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000058 001D021A.dcm", u8"", u8"Jingle 66", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 00000059 001D091E.dcm", u8"", u8"Jingle 67", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000005A 001D10B0.dcm", u8"", u8"Jingle 68", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000005B 001D18F2.dcm", u8"", u8"Jingle 69", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },
{ u8"Tetrisphere (U) 0000005C 001D1F8A.dcm", u8"", u8"Jingle 70", 0x00,
	2, {
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_LOOP, 0, 0 },
		{ ns4::CMidiFile::NS4_ES_PRE_UNROLL, ns4::CMidiFile::NS4_E_DCM_SET_MASTER_VOLUME, 0, 0x7FFF },
	   } },