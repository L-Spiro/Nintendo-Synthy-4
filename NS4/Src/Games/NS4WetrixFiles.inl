#define NS4_GAME							u8"Wetrix"
#define NS4_COMPOSERS						u8"Suddi Raval, Martin Goodall, and Keith Tinman"
#define NS4_YEAR							u8"1998"
#define NS4_FOLDER							u8"Wetrix"
#define NS4_BANK							u8"00"

#define NS4_SNG_FLAGS						(ns4::CSngDriver::NS4_SF_REST_SETS_VELOCITY | ns4::CSngDriver::NS4_SF_ENV_COUNT | ns4::CSngDriver::NS4_SF_UNSIGNED_FRAMES | \
												ns4::CSngDriver::NS4_SF_U8_FOR_PITCH_BEND | ns4::CSngDriver::NS4_SF_BEND_RANGE_SQUARES | ns4::CSngDriver::NS4_SF_SIGNED_ENV_RATES | \
												ns4::CSngDriver::NS4_SF_VIBRATO_HOLDS | ns4::CSngDriver::NS4_SF_VOLUME_ON_PB_FRAME | ns4::CSngDriver::NS4_SF_RAW_VELOCITY | \
												ns4::CSngDriver::NS4_SF_VELOCITY_OFF_AT_START)
#define NS4_DRIVER_SYNTH_HZ					22050.0
#define NS4_ORIG_HZ							22047
#define NS4_SNG_MASTER_VOLUME				20480
#define NS4_REVERB_TRACKS					1
#define NS4_REVERB							ns4::CReverb::NS4_T_LIBULTRA_SMALLROOM_0
#define NS4_OUT_DIRECTORY					u8"C:\\N64OST\\Wetrix\\"
#define NS4_OUT_DIRECTORY_NUMBERS			NS4_OUT_DIRECTORY u8"Numbered\\"

#define NS4_OVERSAMPLING					(1 << 2)
#define NS4_OVERSAMPLING_BW					22050.0 / 3.0
#define NS4_ANTI_ALIASING_LEVEL				2
#define NS4_ANTI_ALIASING_HZ				20000.0

{ u8"Wetrix (U) (M6) 00000006 007BC540.mid", u8"Wetrix (U) (M6) 00000006 007BC540.mid TrackParseDebug.txt", u8"Title Screen", 0x00 },
{ u8"Wetrix (U) (M6) 00000002 00796640.mid", u8"Wetrix (U) (M6) 00000002 00796640.mid TrackParseDebug.txt", u8"Classic", 0x00 },
{ u8"Wetrix (U) (M6) 00000003 007A3DC0.mid", u8"Wetrix (U) (M6) 00000003 007A3DC0.mid TrackParseDebug.txt", u8"Pro & Challenge", 0x00 },
{ u8"Wetrix (U) (M6) 00000005 007B3380.mid", u8"Wetrix (U) (M6) 00000005 007B3380.mid TrackParseDebug.txt", u8"Handicap", 0x00 },
{ u8"Wetrix (U) (M6) 00000007 007C3B00.mid", u8"Wetrix (U) (M6) 00000007 007C3B00.mid TrackParseDebug.txt", u8"Multiplay", 0x00 },
{ u8"Wetrix (U) (M6) 00000000 0078ECC0.mid", u8"Wetrix (U) (M6) 00000000 0078ECC0.mid TrackParseDebug.txt", u8"Game Over", 0x00 },
{ u8"Wetrix (U) (M6) 00000004 007B2940.mid", u8"Wetrix (U) (M6) 00000004 007B2940.mid TrackParseDebug.txt", u8"Game Over (Multiplay)", 0x00 },
{ u8"Wetrix (U) (M6) 00000001 007918C0.mid", u8"Wetrix (U) (M6) 00000001 007918C0.mid TrackParseDebug.txt", u8"High Scores", 0x00 },