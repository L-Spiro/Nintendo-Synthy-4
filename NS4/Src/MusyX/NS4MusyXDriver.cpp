#include "NS4MusyXDriver.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>


namespace ns4 {

	/** The hardware resampler's 4-tap filters, one per 64th of a sample (Q15, the RSP audio microcode's table, ROM 0x48320 in Indiana Jones and the Infernal Machine). */
	static const int16_t g_i16MxResample[256] = {
		3129, 26285, 3398, -33, 2873, 26262, 3679, -40, 2628, 26217, 3971, -48, 2394, 26150, 4276, -56,
		2173, 26061, 4592, -65, 1963, 25950, 4920, -74, 1764, 25817, 5260, -84, 1576, 25663, 5611, -95,
		1399, 25487, 5974, -106, 1233, 25291, 6347, -118, 1077, 25075, 6732, -130, 932, 24838, 7127, -143,
		796, 24583, 7532, -156, 671, 24309, 7947, -170, 554, 24016, 8371, -184, 446, 23706, 8804, -198,
		347, 23379, 9246, -212, 257, 23036, 9696, -226, 174, 22678, 10153, -240, 99, 22304, 10618, -254,
		31, 21917, 11088, -268, -30, 21517, 11564, -280, -84, 21104, 12045, -293, -132, 20679, 12531, -304,
		-173, 20244, 13020, -314, -210, 19799, 13512, -323, -241, 19345, 14006, -330, -267, 18882, 14501, -336,
		-289, 18413, 14997, -340, -306, 17937, 15493, -341, -320, 17456, 15988, -340, -330, 16970, 16480, -337,
		-337, 16480, 16970, -330, -340, 15988, 17456, -320, -341, 15493, 17937, -306, -340, 14997, 18413, -289,
		-336, 14501, 18882, -267, -330, 14006, 19345, -241, -323, 13512, 19799, -210, -314, 13020, 20244, -173,
		-304, 12531, 20679, -132, -293, 12045, 21104, -84, -280, 11564, 21517, -30, -268, 11088, 21917, 31,
		-254, 10618, 22304, 99, -240, 10153, 22678, 174, -226, 9696, 23036, 257, -212, 9246, 23379, 347,
		-198, 8804, 23706, 446, -184, 8371, 24016, 554, -170, 7947, 24309, 671, -156, 7532, 24583, 796,
		-143, 7127, 24838, 932, -130, 6732, 25075, 1077, -118, 6347, 25291, 1233, -106, 5974, 25487, 1399,
		-95, 5611, 25663, 1576, -84, 5260, 25817, 1764, -74, 4920, 25950, 1963, -65, 4592, 26061, 2173,
		-56, 4276, 26150, 2394, -48, 3971, 26217, 2628, -40, 3679, 26262, 2873, -33, 3398, 26285, 3129
	};

	/** The pitch table for notes above the root key (float bits, MusyX's table). */
	static const uint32_t g_ui32MxPitchUp[128] = {
		0x3F800000, 0x3F879C80, 0x3F8FACD8, 0x3F9837F0, 0x3FA14518, 0x3FAADC08, 0x3FB504F8, 0x3FBFC888, 0x3FCB2FF8, 0x3FD74500, 0x3FE411F8,
		0x3FF1A1C0, 0x40000004, 0x40079C80, 0x400FACD8, 0x401837F4, 0x4021451C, 0x402ADC0C, 0x403504F8, 0x403FC88C, 0x404B2FFC, 0x40574504,
		0x406411F8, 0x4071A1C4, 0x40800004, 0x40879C80, 0x408FACDA, 0x409837F4, 0x40A1451C, 0x40AADC0E, 0x40B504F8, 0x40BFC88C, 0x40CB2FFC,
		0x40D74504, 0x40E411F8, 0x40F1A1C6, 0x41000004, 0x41079C81, 0x410FACDB, 0x411837F5, 0x4121451D, 0x412ADC0E, 0x413504F9, 0x413FC88D,
		0x414B2FFC, 0x41574504, 0x416411F8, 0x4171A1C7, 0x41800004, 0x41879C81, 0x418FACDB, 0x419837F5, 0x41A1451D, 0x41AADC0E, 0x41B504F9,
		0x41BFC88D, 0x41CB2FFC, 0x41D74504, 0x41E411F8, 0x41F1A1C7, 0x42000004, 0x42079C81, 0x420FACDB, 0x421837F5, 0x4221451D, 0x422ADC0E,
		0x423504F9, 0x423FC88D, 0x424B2FFC, 0x42574504, 0x426411F8, 0x4271A1C7, 0x42800004, 0x42879C81, 0x428FACDB, 0x429837F5, 0x42A1451D,
		0x42AADC0E, 0x42B504F9, 0x42BFC88D, 0x42CB2FFC, 0x42D74504, 0x42E411F8, 0x42F1A1C7, 0x43000004, 0x43079C81, 0x430FACDB, 0x431837F5,
		0x4321451D, 0x432ADC0E, 0x433504F9, 0x433FC88D, 0x434B2FFC, 0x43574504, 0x436411F8, 0x4371A1C7, 0x43800004, 0x43879C81, 0x438FACDB,
		0x439837F5, 0x43A1451D, 0x43AADC0E, 0x43B504F9, 0x43BFC88D, 0x43CB2FFC, 0x43D74504, 0x43E411F8, 0x43F1A1C7, 0x44000004, 0x44079C81,
		0x440FACDB, 0x441837F5, 0x4421451D, 0x442ADC0E, 0x443504F9, 0x443FC88D, 0x444B2FFC, 0x44574504, 0x446411F8, 0x4471A1C7, 0x44800004,
		0x44879C81, 0x448FACDB, 0x449837F5, 0x44A1451D, 0x44AADC0E, 0x44B504F9, 0x44BFC88D
	};

	/** The pitch table for notes below the root key (float bits, MusyX's table). */
	static const uint32_t g_ui32MxPitchDown[128] = {
		0x3F800000, 0x3F71A1C0, 0x3F6411F0, 0x3F574500, 0x3F4B2FF0, 0x3F3FC880, 0x3F3504F0, 0x3F2ADC00, 0x3F214510, 0x3F1837F0, 0x3F0FACD0,
		0x3F079C80, 0x3F000000, 0x3EF1A1C0, 0x3EE411E0, 0x3ED74500, 0x3ECB3000, 0x3EBFC880, 0x3EB504E0, 0x3EAADC00, 0x3EA14520, 0x3E9837E0,
		0x3E8FACE0, 0x3E879C80, 0x3E800000, 0x3E71A1C0, 0x3E641200, 0x3E574500, 0x3E4B3000, 0x3E3FC880, 0x3E350500, 0x3E2ADC00, 0x3E214500,
		0x3E183800, 0x3E0FACC0, 0x3E079C80, 0x3E000000, 0x3DF1A180, 0x3DE41200, 0x3DD74500, 0x3DCB3000, 0x3DBFC880, 0x3DB50500, 0x3DAADC00,
		0x3DA14500, 0x3D983800, 0x3D8FAD00, 0x3D879C80, 0x3D800000, 0x3D71A200, 0x3D641200, 0x3D574500, 0x3D4B3000, 0x3D3FC900, 0x3D350500,
		0x3D2ADC00, 0x3D214500, 0x3D183800, 0x3D0FAD00, 0x3D079C00, 0x3D000000, 0x3CF1A200, 0x3CE41200, 0x3CD74400, 0x3CCB3000, 0x3CBFC800,
		0x3CB50400, 0x3CAADC00, 0x3CA14600, 0x3C983800, 0x3C8FAC00, 0x3C879C00, 0x3C800000, 0x3C71A000, 0x3C641000, 0x3C574400, 0x3C4B3000,
		0x3C3FC800, 0x3C350400, 0x3C2ADC00, 0x3C214400, 0x3C183800, 0x3C0FAC00, 0x3C079C00, 0x3C000000, 0x3BF1A000, 0x3BE41000, 0x3BD74800,
		0x3BCB3000, 0x3BBFC800, 0x3BB50800, 0x3BAAE000, 0x3BA14800, 0x3B983800, 0x3B8FB000, 0x3B87A000, 0x3B800000, 0x3B71A000, 0x3B641000,
		0x3B574000, 0x3B4B3000, 0x3B3FD000, 0x3B350000, 0x3B2AE000, 0x3B214000, 0x3B183000, 0x3B0FB000, 0x3B07A000, 0x3B000000, 0x3AF1A000,
		0x3AE42000, 0x3AD74000, 0x3ACB2000, 0x3ABFC000, 0x3AB50000, 0x3AAAE000, 0x3AA14000, 0x3A984000, 0x3A8FA000, 0x3A87A000, 0x3A800000,
		0x3A71C000, 0x3A640000, 0x3A574000, 0x3A4B4000, 0x3A3FC000, 0x3A350000, 0x3A2AC000
	};

	/** The volume table (float bits, MusyX's table). */
	static const uint32_t g_ui32MxVolume[129] = {
		0x00000000, 0x380000FD, 0x3920015F, 0x39D001AD, 0x3A380175, 0x3A9400FE, 0x3AD801B4, 0x3B12011F, 0x3B40018D, 0x3B7401F0, 0x3B970123,
		0x3BB70174, 0x3BDA01BF, 0x3C008104, 0x3C158126, 0x3C2C017B, 0x3C4401B8, 0x3C5E01A8, 0x3C7901DF, 0x3C8B4111, 0x3C9A8120, 0x3CAAC13F,
		0x3CBBC177, 0x3CCDC18A, 0x3CE081B5, 0x3CF441F1, 0x3D046108, 0x3D0F2120, 0x3D1A412A, 0x3D25C140, 0x3D31E159, 0x3D3E617F, 0x3D4B4197,
		0x3D58A1B7, 0x3D6681C5, 0x3D74E1F4, 0x3D81D0FE, 0x3D897113, 0x3D91511E, 0x3D99712D, 0x3DA1C143, 0x3DAA514F, 0x3DB32160, 0x3DBC417F,
		0x3DC5918A, 0x3DCF2171, 0x3DD8F1D4, 0x3DE301A8, 0x3DED51F8, 0x3DF7E1B9, 0x3E01611C, 0x3E06E8F3, 0x3E0C9928, 0x3E126916, 0x3E185943,
		0x3E1E7147, 0x3E24A16A, 0x3E2B0143, 0x3E31797D, 0x3E38198F, 0x3E3EE17A, 0x3E45C183, 0x3E4CD185, 0x3E53F9A5, 0x3E5B51BD, 0x3E62C9D1,
		0x3E6A69BE, 0x3E7229E9, 0x3E7A11ED, 0x3E811106, 0x3E852913, 0x3E89591D, 0x3E8D9924, 0x3E91ED18, 0x3E965929, 0x3E9AD539, 0x3E9F6534,
		0x3EA4093E, 0x3EA8C155, 0x3EAD9168, 0x3EB27158, 0x3EB76966, 0x3EBC7582, 0x3EC19589, 0x3EC6CD8E, 0x3ECC19A0, 0x3ED1799E, 0x3ED6F1BB,
		0x3EDC7DC3, 0x3EE221C9, 0x3EE7DDCA, 0x3EEDADDA, 0x3EF395E6, 0x3EF991FF, 0x3EFFA5F4, 0x3F02EB0B, 0x3F060B0B, 0x3F093911, 0x3F0C7315,
		0x3F0FB928, 0x3F130B28, 0x3F166927, 0x3F19D335, 0x3F1D4941, 0x3F20CD42, 0x3F245B4B, 0x3F27F951, 0x3F2BA15E, 0x3F2F5760, 0x3F331B69,
		0x3F36EB70, 0x3F3AC97E, 0x3F3EB378, 0x3F42AB8A, 0x3F46B192, 0x3F4AC58F, 0x3F4EE59B, 0x3F5315A5, 0x3F5751AD, 0x3F5B9BBB, 0x3F5FF5C7,
		0x3F645DC8, 0x3F68D1D9, 0x3F6D57DE, 0x3F71EBEA, 0x3F768BF4, 0x3F7B3DF3, 0x3F800000, 0x3F800000
	};

	/**
	 * Converts float bits to a float.
	 *
	 * \param _ui32Bits The bits.
	 * \return Returns the float.
	 */
	static inline float MxFloat( uint32_t _ui32Bits ) {
		float fRet;
		std::memcpy( &fRet, &_ui32Bits, sizeof( fRet ) );
		return fRet;
	}

	/**
	 * Converts a float to an unsigned 32-bit integer as MusyX does (values of 2^31 and above keep their top bit).
	 *
	 * \param _fVal The value.
	 * \return Returns the integer.
	 */
	static inline uint32_t MxTrunc( float _fVal ) {
		if ( _fVal >= 2147483648.0f ) { return uint32_t( int32_t( _fVal - 2147483648.0f ) ) | 0x80000000; }
		return uint32_t( int32_t( _fVal ) );
	}

	/**
	 * Reads a big-endian 32-bit value from a buffer.
	 *
	 * \param _vData The buffer.
	 * \param _stOff The offset.
	 * \return Returns the value (0 past the end).
	 */
	static inline uint32_t MxU32( const std::vector<uint8_t> &_vData, size_t _stOff ) {
		if ( _stOff + 4 > _vData.size() ) { return 0; }
		return (uint32_t( _vData[_stOff] ) << 24) | (uint32_t( _vData[_stOff+1] ) << 16) | (uint32_t( _vData[_stOff+2] ) << 8) | _vData[_stOff+3];
	}

	/**
	 * Reads a big-endian 16-bit value from a buffer.
	 *
	 * \param _vData The buffer.
	 * \param _stOff The offset.
	 * \return Returns the value (0 past the end).
	 */
	static inline uint16_t MxU16( const std::vector<uint8_t> &_vData, size_t _stOff ) {
		if ( _stOff + 2 > _vData.size() ) { return 0; }
		return uint16_t( (_vData[_stOff] << 8) | _vData[_stOff+1] );
	}

	CMusyXDriver::CMusyXDriver() :
		m_ui32SongId( 0 ),
		m_bProject( false ),
		m_ui32OutputHz( 22050 ),
		m_ui32Voices( 16 ),
		m_ui32FrameSamples( 384 ),
		m_ui32Dt( 0 ),
		m_ui32Seed( 1 ),
		m_ui8FreeHead( 0xFF ),
		m_ui8FreeTail( 0xFF ),
		m_ui16PrioLowest( 0xFFFF ),
		m_ui8MusicVoices( 0 ),
		m_ui8SfxVoices( 0 ),
		m_ui8MusicLimit( 16 ),
		m_ui8SfxLimit( 10 ),
		m_ui32VidCounter( 0 ),
		m_pgGroup( nullptr ),
		m_bLoopedThisFrame( false ),
		m_bLooped( false ) {
		std::memset( m_ui32TickRate, 0, sizeof( m_ui32TickRate ) );
	}


	// == Functions.
	/**
	 * Determines if a debug file holds a MusyX song: the line "MusyX Song" is near the top.
	 *
	 * \param _isStream The text stream.  It is returned to the position at which it was given.
	 * \return Returns true if the text is a MusyX song debug file.
	 */
	bool CMusyXDriver::IsMusyXDebug( std::istream &_isStream ) {
		std::streampos spPos = _isStream.tellg();
		bool bRet = false;
		std::string sLine;
		for ( int I = 0; I < 8 && std::getline( _isStream, sLine ); ++I ) {
			while ( sLine.size() && (sLine.back() == '\r' || sLine.back() == '\n' || sLine.back() == ' ') ) { sLine.pop_back(); }
			if ( sLine == "MusyX Song" ) {
				bRet = true;
				break;
			}
		}
		_isStream.clear();
		_isStream.seekg( spPos );
		return bRet;
	}

	/**
	 * Loads a MusyX song "TrackParseDebug" text file (the song ID and the song's bytes).
	 *
	 * \param _isStream The text stream, positioned at the start of the file.
	 * \return Returns true if the song was loaded.
	 */
	bool CMusyXDriver::LoadDebug( std::istream &_isStream ) {
		m_vSong.clear();
		m_vWarnings.clear();
		std::string sLine;
		bool bData = false;
		uint32_t ui32Size = 0;
		while ( std::getline( _isStream, sLine ) ) {
			while ( sLine.size() && (sLine.back() == '\r' || sLine.back() == '\n' || sLine.back() == ' ') ) { sLine.pop_back(); }
			if ( sLine.compare( 0, 8, "Song Id " ) == 0 ) {
				m_ui32SongId = uint32_t( std::strtoul( sLine.c_str() + 8, nullptr, 16 ) );
				continue;
			}
			if ( sLine.compare( 0, 10, "Song Size " ) == 0 ) {
				ui32Size = uint32_t( std::strtoul( sLine.c_str() + 10, nullptr, 16 ) );
				continue;
			}
			if ( sLine == "Song Data" ) {
				bData = true;
				continue;
			}
			if ( sLine == "End Song Data" ) { break; }
			if ( !bData ) { continue; }
			const char * pcPos = sLine.c_str();
			char * pcEnd = nullptr;
			uint32_t ui32Off = uint32_t( std::strtoul( pcPos, &pcEnd, 16 ) );
			if ( pcEnd == pcPos ) { continue; }
			pcPos = pcEnd;
			while ( true ) {
				uint32_t ui32Byte = uint32_t( std::strtoul( pcPos, &pcEnd, 16 ) );
				if ( pcEnd == pcPos ) { break; }
				pcPos = pcEnd;
				if ( ui32Off >= m_vSong.size() ) { m_vSong.resize( ui32Off + 1 ); }
				m_vSong[ui32Off++] = uint8_t( ui32Byte );
			}
		}
		if ( ui32Size && m_vSong.size() < ui32Size ) {
			m_vWarnings.push_back( "The song data is shorter than its size." );
			m_vSong.resize( ui32Size );
		}
		return m_vSong.size() >= 0x18;
	}

	/**
	 * Sets the project from the contents of a ".musyx" file.
	 *
	 * \param _vFile The contents of the file.
	 * \return Returns true if the project is valid.
	 */
	bool CMusyXDriver::SetProject( const std::vector<uint8_t> &_vFile ) {
		m_bProject = false;
		m_vMacros.clear();
		m_mMacroIds.clear();
		m_mTables.clear();
		m_mKeymaps.clear();
		m_mLayers.clear();
		m_vGroups.clear();
		m_vSamples.clear();
		m_mSampleIds.clear();
		if ( _vFile.size() < 24 || std::memcmp( _vFile.data(), "MSYX", 4 ) != 0 ) { return false; }
		bool bAbsolute = (MxU32( _vFile, 8 ) & 1) != 0;
		size_t stPoolSize = MxU32( _vFile, 12 ), stProjSize = MxU32( _vFile, 16 ), stSdirSize = MxU32( _vFile, 20 );
		if ( 24 + stPoolSize + stProjSize + stSdirSize > _vFile.size() ) { return false; }
		std::vector<uint8_t> vPool( _vFile.begin() + 24, _vFile.begin() + 24 + stPoolSize );
		std::vector<uint8_t> vProj( _vFile.begin() + 24 + stPoolSize, _vFile.begin() + 24 + stPoolSize + stProjSize );
		std::vector<uint8_t> vSdir( _vFile.begin() + 24 + stPoolSize + stProjSize, _vFile.begin() + 24 + stPoolSize + stProjSize + stSdirSize );

		uint32_t ui32Lists[4];
		for ( uint32_t I = 0; I < 4; ++I ) { ui32Lists[I] = MxU32( vPool, I * 4 ); }
		for ( uint32_t L = 0; L < 4; ++L ) {
			if ( !ui32Lists[L] ) { continue; }
			size_t stOff = ui32Lists[L];
			while ( stOff + 8 <= vPool.size() ) {
				uint32_t ui32Size = MxU32( vPool, stOff );
				if ( ui32Size == 0xFFFFFFFF || ui32Size < 8 || stOff + ui32Size > vPool.size() ) { break; }
				uint16_t ui16Id = MxU16( vPool, stOff + 4 );
				switch ( L ) {
					case 0 : {
						std::vector<NS4_MX_CMD> vCmds;
						for ( size_t C = stOff + 8; C + 8 <= stOff + ui32Size; C += 8 ) {
							NS4_MX_CMD cCmd = { MxU32( vPool, C ), MxU32( vPool, C + 4 ) };
							vCmds.push_back( cCmd );
						}
						m_mMacroIds[ui16Id] = int32_t( m_vMacros.size() );
						m_vMacros.push_back( vCmds );
						break;
					}
					case 1 : {
						m_mTables[ui16Id] = std::vector<uint8_t>( vPool.begin() + stOff + 8, vPool.begin() + stOff + ui32Size );
						break;
					}
					case 2 : {
						m_mKeymaps[ui16Id] = std::vector<uint8_t>( vPool.begin() + stOff + 8, vPool.begin() + stOff + ui32Size );
						break;
					}
					case 3 : {
						uint32_t ui32Count = MxU32( vPool, stOff + 8 );
						size_t stEnd = std::min<size_t>( stOff + 12 + size_t( ui32Count ) * 12, stOff + ui32Size );
						m_mLayers[ui16Id] = std::vector<uint8_t>( vPool.begin() + stOff + 12, vPool.begin() + stEnd );
						break;
					}
				}
				stOff += ui32Size;
			}
		}

		size_t stGroup = 0;
		while ( stGroup + 0x28 <= vProj.size() ) {
			uint32_t ui32End = MxU32( vProj, stGroup );
			if ( ui32End == 0xFFFFFFFF ) { break; }
			NS4_MX_GROUP gGroup;
			gGroup.ui16Id = MxU16( vProj, stGroup + 4 );
			uint16_t ui16Type = MxU16( vProj, stGroup + 6 );
			size_t stSub = bAbsolute ? 0 : stGroup + 8;
			if ( ui16Type == 0 ) {
				for ( uint32_t T = 0; T < 2; ++T ) {
					size_t stOff = stSub + MxU32( vProj, stGroup + 8 + (5 + T) * 4 );
					std::vector<NS4_MX_PAGE> &vTable = T ? gGroup.vDrums : gGroup.vPages;
					while ( stOff + 6 <= vProj.size() ) {
						NS4_MX_PAGE pPage = { MxU16( vProj, stOff ), vProj[stOff+2], vProj[stOff+3], vProj[stOff+4] };
						if ( pPage.ui8Program == 0xFF ) { break; }
						vTable.push_back( pPage );
						stOff += 6;
					}
				}
				size_t stOff = stSub + MxU32( vProj, stGroup + 8 + 7 * 4 );
				size_t stStride = bAbsolute ? 5 : 8;
				while ( stOff + 4 + 16 * stStride <= vProj.size() && MxU32( vProj, stOff ) != 0xFFFFFFFF ) {
					uint16_t ui16Song = MxU16( vProj, stOff );
					std::vector<uint8_t> vSetup( 16 * 5 );
					for ( size_t C = 0; C < 16; ++C ) {
						for ( size_t B = 0; B < 5; ++B ) { vSetup[C*5+B] = vProj[stOff+4+C*stStride+B]; }
					}
					gGroup.mSetups[ui16Song] = vSetup;
					stOff += 4 + 16 * stStride;
					if ( bAbsolute ) { break; }
				}
				m_vGroups.push_back( gGroup );
			}
			size_t stNext = bAbsolute ? size_t( ui32End ) : stGroup + ui32End;
			if ( stNext <= stGroup ) { break; }
			stGroup = stNext;
		}

		for ( size_t stOff = 0; stOff + 0x1C <= vSdir.size(); stOff += 0x1C ) {
			NS4_MX_SAMPLE sSample;
			sSample.ui16Id = MxU16( vSdir, stOff );
			if ( sSample.ui16Id == 0xFFFF ) { break; }
			sSample.ui8RootKey = vSdir[stOff+0xC];
			sSample.ui32Rate = MxU32( vSdir, stOff + 0xC ) & 0xFFFFFF;
			sSample.ui32Samples = MxU32( vSdir, stOff + 0x10 ) & 0xFFFFFF;
			sSample.ui32LoopStart = MxU32( vSdir, stOff + 0x14 );
			sSample.ui32LoopLength = MxU32( vSdir, stOff + 0x18 );
			sSample.ui32Tail = 0;
			if ( sSample.ui32LoopLength ) {
				sSample.ui32Tail = sSample.ui32Samples - (sSample.ui32LoopStart + sSample.ui32LoopLength);
				if ( sSample.ui32Tail < 10 ) { sSample.ui32Tail = 0; }
			}
			m_mSampleIds[sSample.ui16Id] = int32_t( m_vSamples.size() );
			m_vSamples.push_back( sSample );
		}
		m_bProject = m_vMacros.size() && m_vGroups.size() && m_vSamples.size();
		return m_bProject;
	}

	/**
	 * Reads a big-endian 32-bit value from the song.
	 *
	 * \param _ui32Off The offset.
	 * \return Returns the value (0 past the end).
	 */
	uint32_t CMusyXDriver::SongU32( uint32_t _ui32Off ) const { return MxU32( m_vSong, _ui32Off ); }

	/**
	 * Reads a big-endian 16-bit value from the song.
	 *
	 * \param _ui32Off The offset.
	 * \return Returns the value (0 past the end).
	 */
	uint16_t CMusyXDriver::SongU16( uint32_t _ui32Off ) const { return MxU16( m_vSong, _ui32Off ); }

	/**
	 * Resamples the way the hardware does: a 4-tap filter picked by the top 6 bits of the fraction.
	 *
	 * \param _pdSamples The samples before, at, and the 2 after the position.
	 * \param _dFrac The fraction between the sample at the position and the next.
	 * \return Returns the resampled value.
	 */
	double CMusyXDriver::Resample( const double * _pdSamples, double _dFrac ) {
		int32_t i32Phase = std::clamp( int32_t( _dFrac * 64.0 ), 0, 63 );
		const int16_t * pi16Taps = &g_i16MxResample[i32Phase*4];
		return (_pdSamples[0] * pi16Taps[0] + _pdSamples[1] * pi16Taps[1] + _pdSamples[2] * pi16Taps[2] + _pdSamples[3] * pi16Taps[3]) * (1.0 / 32768.0);
	}

	/**
	 * Gets a level from the volume table.
	 *
	 * \param _ui32Vol The volume (16.16).
	 * \return Returns the level.
	 */
	float CMusyXDriver::VolTable( uint32_t _ui32Vol ) {
		if ( _ui32Vol > 0x7F0000 ) { _ui32Vol = 0x7F0000; }
		float fFrac = float( double( _ui32Vol & 0xFFFF ) ) * (1.0f / 65536.0f);
		uint32_t ui32Idx = _ui32Vol >> 16;
		return (1.0f - fFrac) * MxFloat( g_ui32MxVolume[ui32Idx] ) + fFrac * MxFloat( g_ui32MxVolume[ui32Idx+1] );
	}

	/**
	 * Gets a level from the pan table.
	 *
	 * \param _ui32Pan The pan (16.16).
	 * \return Returns the level.
	 */
	float CMusyXDriver::PanTable( uint32_t _ui32Pan ) {
		static const float fTable[4] = { 0.0f, MxFloat( 0x3F3538EF ), 1.0f, 0.0f };
		uint32_t ui32Idx = (_ui32Pan >> 22) & 3;
		float fFrac = float( double( _ui32Pan & 0x3FFFFF ) ) * (1.0f / 4194304.0f);
		return (1.0f - fFrac) * fTable[ui32Idx] + fFrac * fTable[(ui32Idx+1)&3];
	}

	/**
	 * Gets the sine table's value.
	 *
	 * \param _ui32Phase The phase (0-0xFFF is one period).
	 * \return Returns the value (-4,096..4,096).
	 */
	int32_t CMusyXDriver::Sine( uint32_t _ui32Phase ) {
		static int16_t i16Table[1024];
		static bool bInit = false;
		if ( !bInit ) {
			for ( int32_t I = 0; I < 1024; ++I ) { i16Table[I] = int16_t( int32_t( 4096.0 * std::sin( I * 3.14159265358979323846 / 2048.0 ) ) ); }
			bInit = true;
		}
		uint32_t ui32P = _ui32Phase & 0xFFF;
		if ( ui32P < 0x400 ) { return i16Table[ui32P]; }
		if ( ui32P < 0x800 ) { return i16Table[(~ui32P) & 0x3FF]; }
		if ( ui32P < 0xC00 ) { return -int32_t( uint16_t( i16Table[(~ui32P) & 0x3FF] ) ); }
		return -int32_t( uint16_t( i16Table[ui32P & 0x3FF] ) );
	}

	/**
	 * Gets the next random number.
	 *
	 * \return Returns a number from 0 to 0xFFFF.
	 */
	uint32_t CMusyXDriver::Random() {
		m_ui32Seed = m_ui32Seed * 0xA8351D63;
		return (m_ui32Seed >> 6) & 0xFFFF;
	}

	/**
	 * Sets a controller.
	 *
	 * \param _ui8Ctrl The controller.
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer (0xFF = none).
	 * \param _ui8Val The value.
	 */
	void CMusyXDriver::SetCtrl( uint8_t _ui8Ctrl, uint8_t _ui8Chan, uint8_t _ui8Seq, uint8_t _ui8Val ) {
		if ( _ui8Ctrl >= 0x86 ) { return; }
		m_ui8Ctrl[_ui8Seq == 0xFF ? 1 : 0][_ui8Chan&0xF][_ui8Ctrl] = _ui8Val & 0x7F;
	}

	/**
	 * Gets a controller as a 14-bit value.
	 *
	 * \param _ui8Ctrl The controller.
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer (0xFF = none).
	 * \return Returns the value.
	 */
	uint32_t CMusyXDriver::GetCtrl( uint8_t _ui8Ctrl, uint8_t _ui8Chan, uint8_t _ui8Seq ) const {
		const uint8_t * pui8T = m_ui8Ctrl[_ui8Seq == 0xFF ? 1 : 0][_ui8Chan&0xF];
		if ( _ui8Ctrl < 0x40 ) { return (uint32_t( pui8T[_ui8Ctrl&0x1F] ) << 7) | pui8T[(_ui8Ctrl&0x1F)+0x20]; }
		if ( _ui8Ctrl == 0x80 || _ui8Ctrl == 0x81 ) { return (uint32_t( pui8T[0x80] ) << 7) | pui8T[0x81]; }
		if ( _ui8Ctrl == 0x84 || _ui8Ctrl == 0x85 ) { return (uint32_t( pui8T[0x84] ) << 7) | pui8T[0x85]; }
		if ( _ui8Ctrl < 0x46 ) { return pui8T[_ui8Ctrl] >= 0x40 ? 0x3FFF : 0; }
		if ( _ui8Ctrl >= 0x60 && _ui8Ctrl < 0x66 ) { return 0; }
		if ( _ui8Ctrl >= 0x86 ) { return 0; }
		return uint32_t( pui8T[_ui8Ctrl] ) << 7;
	}

	/**
	 * Resets the controllers of a channel.
	 *
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer (0xFF = none).
	 */
	void CMusyXDriver::ResetCtrls( uint8_t _ui8Chan, uint8_t _ui8Seq ) {
		uint8_t * pui8T = m_ui8Ctrl[_ui8Seq == 0xFF ? 1 : 0][_ui8Chan&0xF];
		std::memset( pui8T, 0, 0x86 );
		pui8T[0x07] = 0x7F;
		pui8T[0x0A] = 0x40;
		pui8T[0x80] = 0x40;
		pui8T[0x84] = 0x40;
	}

	/**
	 * Evaluates a controller evaluator of a voice.
	 *
	 * \param _sVoice The voice.
	 * \param _ui32Eval The evaluator (NS4_MX_EVALUATORS).
	 * \return Returns the value (0-0x3FFF).
	 */
	uint32_t CMusyXDriver::Evaluate( const NS4_MX_VOICE &_sVoice, uint32_t _ui32Eval ) const {
		const NS4_MX_EVALUATOR &eEval = _sVoice.eEval[_ui32Eval];
		int32_t i32Ret = 0, i32Acc = 0;
		for ( uint32_t I = 0; I < eEval.ui8Count && I < 4; ++I ) {
			const NS4_MX_EVAL_INPUT &eiIn = eEval.eiInputs[I];
			uint8_t ui8C = eiIn.ui8Ctrl;
			if ( ui8C == 0x80 || ui8C == 0x01 || ui8C == 0x0A || ui8C == 0xA0 || ui8C == 0xA1 || ui8C == 0x83 || ui8C == 0x84 ) {
				int32_t i32Val;
				if ( ui8C == 0xA0 ) { i32Val = int32_t( _sVoice.lLfo[0].i16Value ) * 2; }
				else if ( ui8C == 0xA1 ) { i32Val = int32_t( _sVoice.lLfo[1].i16Value ) * 2; }
				else { i32Val = int32_t( GetCtrl( ui8C, _sVoice.ui8Chan, _sVoice.ui8Seq ) ) - 0x2000; }
				i32Val = Mul( i32Val, eiIn.i16Scale ) >> 8;
				i32Val = std::clamp( i32Val, -0x2000, 0x1FFF );
				switch ( eiIn.ui8Combine ) {
					case 0 : {
						i32Acc = i32Val;
						break;
					}
					case 1 : {
						i32Acc = std::clamp( i32Ret + (i32Val - 0x2000), -0x2000, 0x1FFF );
						break;
					}
					case 2 : {
						i32Acc = std::clamp( Mul( i32Ret - 0x2000, i32Val ) >> 13, -0x2000, 0x1FFF );
						break;
					}
					default : {}
				}
				i32Ret = i32Acc + 0x2000;
			}
			else {
				int32_t i32Val = int32_t( GetCtrl( ui8C, _sVoice.ui8Chan, _sVoice.ui8Seq ) );
				i32Val = Mul( i32Val, eiIn.i16Scale ) >> 8;
				if ( i32Val >= 0x4000 ) { i32Val = 0x3FFF; }
				switch ( eiIn.ui8Combine ) {
					case 0 : {
						i32Ret = i32Val;
						break;
					}
					case 1 : {
						i32Ret += i32Val;
						if ( uint32_t( i32Ret ) >= 0x4000 ) { i32Ret = 0x3FFF; }
						break;
					}
					case 2 : {
						i32Ret = int32_t( uint32_t( Mul( i32Ret, i32Val ) ) >> 14 );
						if ( uint32_t( i32Ret ) >= 0x4000 ) { i32Ret = 0x3FFF; }
						break;
					}
					default : {}
				}
			}
		}
		return uint32_t( i32Ret ) & 0xFFFF;
	}

	/**
	 * Gets a page-table entry as a word ((object << 16) | (priority << 8) | max voices).
	 *
	 * \param _ui8Chan The channel (9 uses the drum table).
	 * \param _ui8Prog The program.
	 * \param _ui32Word Receives the word.
	 * \return Returns true if the program has an entry.
	 */
	bool CMusyXDriver::PageWord( uint8_t _ui8Chan, uint8_t _ui8Prog, uint32_t &_ui32Word ) const {
		if ( !m_pgGroup ) { return false; }
		bool bDrum = _ui8Chan == 9;
		uint8_t ui8Idx = bDrum ? m_sSeq.ui8DrumPage[_ui8Prog&0x7F] : m_sSeq.ui8ProgPage[_ui8Prog&0x7F];
		if ( ui8Idx == 0xFF ) { return false; }
		const std::vector<NS4_MX_PAGE> &vTable = bDrum ? m_pgGroup->vDrums : m_pgGroup->vPages;
		if ( ui8Idx >= vTable.size() ) { return false; }
		const NS4_MX_PAGE &pPage = vTable[ui8Idx];
		_ui32Word = (uint32_t( pPage.ui16Object ) << 16) | (uint32_t( pPage.ui8Priority ) << 8) | pPage.ui8MaxVoices;
		return true;
	}

	/**
	 * Resets the whole sound system.
	 */
	void CMusyXDriver::Reset() {
		m_ui32FrameSamples = uint32_t( std::lround( double( m_ui32OutputHz ) / 60.0 / double( NS4_MX_SUBFRAME ) ) ) * NS4_MX_SUBFRAME;
		if ( !m_ui32FrameSamples ) { m_ui32FrameSamples = NS4_MX_SUBFRAME; }
		m_ui32Dt = ((m_ui32FrameSamples * 32000) / m_ui32OutputHz) * 8;
		m_ui32Seed = 1;
		for ( uint32_t I = 0; I < 4; ++I ) { m_ui32TickRate[I] = (120 * 24 * 512) / 240; }
		std::memset( m_ui8Ctrl, 0, sizeof( m_ui8Ctrl ) );
		for ( uint8_t C = 0; C < 16; ++C ) {
			ResetCtrls( C, 0 );
			ResetCtrls( C, 0xFF );
		}
		std::memset( m_ui8LastNote, 0xFF, sizeof( m_ui8LastNote ) );
		std::memset( m_ui8PortaFlag, 0, sizeof( m_ui8PortaFlag ) );
		std::memset( m_ui8LastVoice, 0xFF, sizeof( m_ui8LastVoice ) );
		std::memset( m_ui8LastVoiceNoSeq, 0xFF, sizeof( m_ui8LastVoiceNoSeq ) );
		for ( uint32_t I = 0; I < 32; ++I ) {
			m_i16GroupVol[I] = 0x7F;
			m_i16GroupFade[I] = 0x7F;
		}
		std::memset( m_ui8SlotVol, 0x7F, sizeof( m_ui8SlotVol ) );
		for ( uint32_t I = 0; I < NS4_MX_MAX_VOICES; ++I ) {
			NS4_MX_VOICE &sVoice = m_vVoices[I];
			std::memset( &sVoice, 0, sizeof( sVoice ) );
			sVoice.i32Macro = -1;
			sVoice.i32RetMacro = -1;
			sVoice.i32TrapMacro = -1;
			sVoice.i32Id = -1;
			sVoice.i32ChainNext = -1;
			sVoice.i32ChainPrev = -1;
			sVoice.ui32Vid = 0xFFFFFFFF;
			sVoice.ui8Chan = 0xFF;
			sVoice.ui8Seq = 0xFF;
			sVoice.ui8RevScale = 0x80;
			sVoice.ui32Pan[0] = sVoice.ui32PanTarget[0] = 0x400000;
			sVoice.ui8Group = 0x1F;
			NS4_MX_SYNTH &sSynth = m_sSynths[I];
			std::memset( &sSynth, 0, sizeof( sSynth ) );
			sSynth.ui16Pitch = 0x1000;
			sSynth.i32Sample = -1;
			sSynth.fSustain = 1.0f;
			sSynth.ui16Release = 20;
		}
		for ( uint32_t I = 0; I < NS4_MX_MAX_VOICES; ++I ) {
			m_ui8FreePrev[I] = uint8_t( I - 1 );
			m_ui8FreeNext[I] = uint8_t( I + 1 );
			m_ui8FreeIn[I] = 1;
			m_ui8PrioPrev[I] = m_ui8PrioNext[I] = 0xFF;
			m_ui8PrioIn[I] = 0;
		}
		m_ui8FreePrev[0] = 0xFF;
		m_ui8FreeNext[m_ui32Voices-1] = 0xFF;
		m_ui8FreeHead = 0;
		m_ui8FreeTail = uint8_t( m_ui32Voices - 1 );
		std::memset( m_ui8PrioHead, 0xFF, sizeof( m_ui8PrioHead ) );
		for ( uint32_t I = 0; I < 256; ++I ) { m_ui16PrioNext[I] = m_ui16PrioPrev[I] = 0xFFFF; }
		m_ui16PrioLowest = 0xFFFF;
		m_ui8MusicVoices = m_ui8SfxVoices = 0;
		m_ui8MusicLimit = uint8_t( m_ui32Voices );
		m_ui8SfxLimit = uint8_t( std::min<uint32_t>( 10, m_ui32Voices ) );
		m_vVids.clear();
		m_ui32VidCounter = 0;
		m_bLoopedThisFrame = false;
		m_bLooped = false;
	}

	/**
	 * Starts the song.
	 *
	 * \return Returns false if the song has no setup.
	 */
	bool CMusyXDriver::StartSong() {
		m_pgGroup = nullptr;
		const std::vector<uint8_t> * pvSetup = nullptr;
		for ( size_t I = 0; I < m_vGroups.size() && !m_pgGroup; ++I ) {
			auto aFound = m_vGroups[I].mSetups.find( uint16_t( m_ui32SongId ) );
			if ( aFound != m_vGroups[I].mSetups.end() ) {
				m_pgGroup = &m_vGroups[I];
				pvSetup = &aFound->second;
			}
		}
		if ( !m_pgGroup ) {
			char szBuffer[96];
			std::snprintf( szBuffer, sizeof( szBuffer ), "No group of the project has a MIDI setup for song %u.", m_ui32SongId );
			m_vWarnings.push_back( szBuffer );
			return false;
		}
		NS4_MX_SEQ &sSeq = m_sSeq;
		sSeq.vNotes.clear();
		sSeq.vReleased.clear();
		std::memset( sSeq.ui8ProgPage, 0xFF, sizeof( sSeq.ui8ProgPage ) );
		std::memset( sSeq.ui8DrumPage, 0xFF, sizeof( sSeq.ui8DrumPage ) );
		for ( size_t I = 0; I < m_pgGroup->vPages.size() && I < 0xFF; ++I ) { sSeq.ui8ProgPage[m_pgGroup->vPages[I].ui8Program&0x7F] = uint8_t( I ); }
		for ( size_t I = 0; I < m_pgGroup->vDrums.size() && I < 0xFF; ++I ) { sSeq.ui8DrumPage[m_pgGroup->vDrums[I].ui8Program&0x7F] = uint8_t( I ); }
		sSeq.ui16Speed = 0x100;
		sSeq.ui32Tempo = SongU32( 0x10 );
		m_ui32TickRate[0] = uint32_t( (uint64_t( sSeq.ui32Tempo ) * 24 * 512) / 240 );
		uint32_t ui32TempoOff = SongU32( 0xC );
		sSeq.ui32TempoTable = ui32TempoOff;
		sSeq.ui32TempoNext = ui32TempoOff;
		sSeq.ui32TempoFrac = 0;
		sSeq.ui32TempoTime = 0;
		uint32_t ui32Regions = SongU32( 0 );
		for ( uint32_t S = 0; S < 38; ++S ) {
			NS4_MX_SLOT &sSlot = sSeq.sSlots[S];
			std::memset( &sSlot, 0, sizeof( sSlot ) );
			uint32_t ui32Off = SongU32( ui32Regions + S * 4 );
			sSlot.ui32RegionList = sSlot.ui32Region = ui32Off;
			m_ui8SlotVol[S] = 0x7F;
		}
		for ( uint8_t C = 0; C < 16; ++C ) {
			ResetCtrls( C, 0 );
			sSeq.ui32ChanPage[C] = 0xFFFFFFFF;
		}
		if ( pvSetup && pvSetup->size() >= 80 ) {
			for ( uint8_t C = 0; C < 16; ++C ) {
				const uint8_t * pui8E = pvSetup->data() + C * 5;
				uint32_t ui32Word;
				if ( PageWord( C, pui8E[0], ui32Word ) ) { sSeq.ui32ChanPage[C] = ui32Word; }
				SetCtrl( 0x07, C, 0, pui8E[1] );
				SetCtrl( 0x0A, C, 0, pui8E[2] );
				SetCtrl( 0x5B, C, 0, pui8E[3] );
				SetCtrl( 0x5D, C, 0, pui8E[4] );
			}
		}
		sSeq.ui16LoopCount = 0;
		sSeq.bActive = true;
		m_i16GroupVol[0x1C] = 0x7F;
		m_i16GroupFade[0x1C] = 0x7F;
		SeqTicksPerFrame();
		return true;
	}

	/**
	 * Recalculates the ticks per frame.
	 */
	void CMusyXDriver::SeqTicksPerFrame() {
		NS4_MX_SEQ &sSeq = m_sSeq;
		uint32_t ui32FrameTime = (m_ui32FrameSamples << 16) / m_ui32OutputHz;
		uint32_t ui32Rate = (sSeq.ui32Tempo * 3072) / 60;
		uint32_t ui32Ticks = ((ui32Rate * ui32FrameTime) >> 3) * sSeq.ui16Speed;
		sSeq.ui32TickFrac = (ui32Ticks >> 8) & 0xFFFF;
		sSeq.ui32TickInt = ui32Ticks >> 24;
		sSeq.ui32TickHalf = sSeq.ui32TickInt >> 1;
	}

	/**
	 * Resets the tempo table to a tick.
	 *
	 * \param _ui32Tick The tick.
	 */
	void CMusyXDriver::SeqResetTempo( uint32_t _ui32Tick ) {
		NS4_MX_SEQ &sSeq = m_sSeq;
		if ( sSeq.ui32TempoTable ) {
			sSeq.ui32TempoNext = sSeq.ui32TempoTable;
			sSeq.ui32TempoTime = _ui32Tick;
			sSeq.ui32TempoFrac = 0;
			while ( SongU32( sSeq.ui32TempoNext ) != 0xFFFFFFFF && SongU32( sSeq.ui32TempoNext ) <= sSeq.ui32TempoTime + sSeq.ui32TickHalf ) {
				sSeq.ui32Tempo = SongU32( sSeq.ui32TempoNext + 4 );
				m_ui32TickRate[0] = uint32_t( (uint64_t( sSeq.ui32Tempo ) * 24 * 512) / 240 );
				sSeq.ui32TempoNext += 8;
				if ( sSeq.ui32TempoNext >= m_vSong.size() ) { break; }
			}
		}
		SeqTicksPerFrame();
	}

	/**
	 * Runs the sequencer for one frame.
	 */
	void CMusyXDriver::SeqUpdate() {
		NS4_MX_SEQ &sSeq = m_sSeq;
		if ( !sSeq.bActive ) { return; }
		if ( sSeq.ui32TempoTable ) {
			while ( sSeq.ui32TempoNext < m_vSong.size() && SongU32( sSeq.ui32TempoNext ) != 0xFFFFFFFF &&
				SongU32( sSeq.ui32TempoNext ) <= sSeq.ui32TempoTime + sSeq.ui32TickHalf ) {
				sSeq.ui32Tempo = SongU32( sSeq.ui32TempoNext + 4 );
				m_ui32TickRate[0] = uint32_t( (uint64_t( sSeq.ui32Tempo ) * 24 * 512) / 240 );
				sSeq.ui32TempoNext += 8;
			}
		}
		SeqTicksPerFrame();
		if ( sSeq.ui32TempoTable ) {
			uint32_t ui32F = sSeq.ui32TempoFrac + sSeq.ui32TickFrac;
			sSeq.ui32TempoFrac = ui32F & 0xFFFF;
			sSeq.ui32TempoTime += (ui32F >> 16) + sSeq.ui32TickInt;
		}
		bool bRegions = SeqRegions();
		bool bEvents = SeqEvents();
		SeqWheels( false );
		SeqWheels( true );
		for ( uint32_t S = 0; S < 38; ++S ) {
			NS4_MX_SLOT &sSlot = sSeq.sSlots[S];
			if ( sSlot.ui32Events || sSlot.ui32PitchWheel || sSlot.ui32ModWheel ) {
				uint32_t ui32F = sSlot.ui32TrkFrac + sSeq.ui32TickFrac;
				sSlot.ui32TrkFrac = ui32F & 0xFFFF;
				sSlot.ui32TrkTime += (ui32F >> 16) + sSeq.ui32TickInt;
			}
		}
		bool bNotes = SeqNoteOffs();
		for ( size_t I = sSeq.vReleased.size(); I--; ) {
			if ( FindVid( sSeq.vReleased[I] ) < 0 ) { sSeq.vReleased.erase( sSeq.vReleased.begin() + I ); }
		}
		if ( !bRegions && !bEvents && !bNotes ) { sSeq.bActive = false; }
	}

	/**
	 * Advances the track slots' regions.
	 *
	 * \return Returns true if a slot plays.
	 */
	bool CMusyXDriver::SeqRegions() {
		NS4_MX_SEQ &sSeq = m_sSeq;
		bool bAny = false;
		bool bFirstLoop = true;
		for ( uint32_t S = 0; S < 38; ++S ) {
			NS4_MX_SLOT &sSlot = sSeq.sSlots[S];
			if ( !sSlot.ui32Region ) { continue; }
			bAny = true;
			bool bAdvance = true;
			while ( sSlot.ui32Region && sSlot.ui32Time + sSeq.ui32TickHalf >= SongU32( sSlot.ui32Region ) ) {
				uint32_t ui32R = sSlot.ui32Region;
				uint16_t ui16Trk = SongU16( ui32R + 8 );
				if ( ui16Trk == 0xFFFE ) {
					uint16_t ui16Idx = SongU16( ui32R + 0xA );
					sSlot.ui32Region = sSlot.ui32RegionList + ui16Idx * 12;
					sSlot.ui32Time = SongU32( 0x14 );
					sSlot.ui32Frac = 0;
					if ( bFirstLoop ) {
						SeqResetTempo( SongU32( 0x14 ) );
						++sSeq.ui16LoopCount;
						bFirstLoop = false;
						m_bLoopedThisFrame = true;
					}
					continue;
				}
				if ( ui16Trk == 0xFFFF ) {
					sSlot.ui32Region = 0;
					bAdvance = false;
					break;
				}
				uint32_t ui32Trk = SongU32( SongU32( 4 ) + ui16Trk * 4 );
				sSlot.ui32TrkFrac = 0;
				sSlot.ui32TrkTime = 0;
				sSlot.ui32TrkLast = 0;
				sSlot.ui32Events = ui32Trk + 0xC;
				uint32_t ui32Pw = SongU32( ui32Trk + 4 );
				sSlot.ui32PitchWheel = ui32Pw ? ui32Pw : 0;
				sSlot.ui32PitchTick = 0;
				sSlot.ui16PitchValue = 0x2000;
				uint32_t ui32Mw = SongU32( ui32Trk + 8 );
				sSlot.ui32ModWheel = ui32Mw ? ui32Mw : 0;
				sSlot.ui32ModTick = 0;
				sSlot.ui16ModValue = 0;
				sSlot.ui8Chan = SongU8( SongU32( 8 ) + S );
				sSlot.i8VelAdd = int8_t( SongU8( ui32R + 0xB ) );
				sSlot.i8Transpose = int8_t( SongU8( ui32R + 0xA ) );
				uint8_t ui8Prog = SongU8( ui32R + 4 );
				if ( ui8Prog != 0xFF ) {
					uint32_t ui32Word;
					if ( PageWord( sSlot.ui8Chan, ui8Prog, ui32Word ) ) { sSeq.ui32ChanPage[sSlot.ui8Chan&0xF] = ui32Word; }
				}
				uint8_t ui8Vol = SongU8( ui32R + 5 );
				if ( ui8Vol != 0xFF ) { SetCtrl( 0x07, sSlot.ui8Chan, 0, ui8Vol ); }
				sSlot.ui32Region += 12;
			}
			if ( bAdvance ) {
				uint32_t ui32F = sSlot.ui32Frac + sSeq.ui32TickFrac;
				sSlot.ui32Frac = ui32F & 0xFFFF;
				sSlot.ui32Time += (ui32F >> 16) + sSeq.ui32TickInt;
			}
		}
		return bAny;
	}

	/**
	 * Runs the tracks' events.
	 *
	 * \return Returns true if a track plays.
	 */
	bool CMusyXDriver::SeqEvents() {
		NS4_MX_SEQ &sSeq = m_sSeq;
		bool bAny = false;
		for ( uint32_t S = 0; S < 38; ++S ) {
			NS4_MX_SLOT &sSlot = sSeq.sSlots[S];
			if ( !sSlot.ui32Events ) { continue; }
			bAny = true;
			while ( sSlot.ui32Events ) {
				uint32_t ui32E = sSlot.ui32Events;
				if ( ui32E + 4 > m_vSong.size() ) {
					sSlot.ui32Events = 0;
					break;
				}
				uint32_t ui32T = SongU16( ui32E ) + sSlot.ui32TrkLast;
				if ( sSlot.ui32TrkTime + sSeq.ui32TickHalf < ui32T ) { break; }
				sSlot.ui32TrkLast = ui32T;
				uint8_t ui8B2 = SongU8( ui32E + 2 ), ui8B3 = SongU8( ui32E + 3 );
				uint8_t ui8Chan = sSlot.ui8Chan & 0xF;
				uint32_t ui32Size = 4;
				if ( ui8B2 == 0xFF && ui8B3 == 0xFF ) {
					sSlot.ui32Events = 0;
					break;
				}
				if ( (ui8B2 & 0x80) && ui8B3 == 0 ) {
					uint32_t ui32Word;
					if ( PageWord( ui8Chan, ui8B2 & 0x7F, ui32Word ) ) { sSeq.ui32ChanPage[ui8Chan] = ui32Word; }
				}
				else if ( (ui8B2 & 0x80) && ui8B3 == 1 ) {
					SetCtrl( 0x82, ui8Chan, 0, ui8B2 & 0x7F );
				}
				else if ( (ui8B2 & 0x80) && (ui8B3 & 0x80) ) {
					if ( (ui8B3 & 0x7F) != 0x68 ) { SetCtrl( ui8B3 & 0x7F, ui8Chan, 0, ui8B2 & 0x7F ); }
				}
				else if ( ui8B2 || ui8B3 ) {
					ui32Size = 6;
					uint32_t ui32Page = sSeq.ui32ChanPage[ui8Chan];
					if ( ui32Page != 0xFFFFFFFF ) {
						int32_t i32Note = std::clamp( int32_t( ui8B2 ) + sSlot.i8Transpose, 0, 0x7F );
						int32_t i32Vel = std::clamp( int32_t( ui8B3 ) + sSlot.i8VelAdd, 0, 0x7F );
						int32_t i32Vid = StartObject( ui32Page, uint8_t( i32Note ), uint8_t( i32Vel ), 0x40, ui8Chan, 0, uint16_t( S ), 0x1C, 0 );
						if ( i32Vid != -1 ) {
							NS4_MX_NOTE nNote;
							nNote.ui32Vid = uint32_t( i32Vid );
							nNote.ui32OffTick = ui32T + SongU16( ui32E + 4 );
							nNote.ui32Frac = sSlot.ui32TrkFrac;
							nNote.ui32Time = sSlot.ui32TrkTime;
							sSeq.vNotes.insert( sSeq.vNotes.begin(), nNote );
						}
					}
				}
				sSlot.ui32Events += ui32Size;
			}
		}
		return bAny;
	}

	/**
	 * Runs the pitch-wheel or mod-wheel changes of the tracks.
	 *
	 * \param _bMod If true, the mod wheel is run.
	 */
	void CMusyXDriver::SeqWheels( bool _bMod ) {
		NS4_MX_SEQ &sSeq = m_sSeq;
		for ( uint32_t S = 0; S < 38; ++S ) {
			NS4_MX_SLOT &sSlot = sSeq.sSlots[S];
			uint32_t &ui32Ptr = _bMod ? sSlot.ui32ModWheel : sSlot.ui32PitchWheel;
			uint32_t &ui32Tick = _bMod ? sSlot.ui32ModTick : sSlot.ui32PitchTick;
			uint16_t &ui16Val = _bMod ? sSlot.ui16ModValue : sSlot.ui16PitchValue;
			while ( ui32Ptr ) {
				if ( ui32Ptr + 2 > m_vSong.size() ) {
					ui32Ptr = 0;
					break;
				}
				uint8_t ui8B0 = SongU8( ui32Ptr ), ui8B1 = SongU8( ui32Ptr + 1 );
				if ( ui8B0 == 0x80 && ui8B1 == 0 ) {
					ui32Ptr = 0;
					break;
				}
				uint32_t ui32Delta, ui32Size;
				if ( ui8B0 & 0x80 ) {
					ui32Delta = (uint32_t( ui8B0 & 0x7F ) << 8) | ui8B1;
					ui32Size = 2;
				}
				else {
					ui32Delta = ui8B0;
					ui32Size = 1;
				}
				uint32_t ui32T = ui32Tick + ui32Delta;
				if ( sSlot.ui32TrkTime + sSeq.ui32TickHalf < ui32T ) { break; }
				ui32Tick = ui32T;
				ui32Ptr += ui32Size;
				ui8B0 = SongU8( ui32Ptr );
				int32_t i32Val;
				if ( ui8B0 & 0x80 ) {
					uint32_t ui32V = (uint32_t( ui8B0 & 0x7F ) << 8) | SongU8( ui32Ptr + 1 );
					i32Val = int32_t( ui32V << 17 ) >> 17;
					ui32Ptr += 2;
				}
				else {
					i32Val = _bMod ? int32_t( int8_t( ui8B0 ) ) : (int32_t( uint32_t( ui8B0 ) << 25 ) >> 25);
					ui32Ptr += 1;
				}
				ui16Val = uint16_t( ui16Val + i32Val );
				if ( _bMod ) {
					SetCtrl( 0x01, sSlot.ui8Chan, 0, uint8_t( (ui16Val >> 7) & 0xFF ) );
					SetCtrl( 0x21, sSlot.ui8Chan, 0, uint8_t( ui16Val & 0x7F ) );
				}
				else {
					SetCtrl( 0x80, sSlot.ui8Chan, 0, uint8_t( (ui16Val >> 7) & 0xFF ) );
					SetCtrl( 0x81, sSlot.ui8Chan, 0, uint8_t( ui16Val & 0x7F ) );
				}
			}
		}
	}

	/**
	 * Releases the keys of notes that have ended.
	 *
	 * \return Returns true if notes are waiting for their releases.
	 */
	bool CMusyXDriver::SeqNoteOffs() {
		NS4_MX_SEQ &sSeq = m_sSeq;
		bool bAny = sSeq.vNotes.size() != 0;
		for ( size_t I = 0; I < sSeq.vNotes.size(); ) {
			NS4_MX_NOTE &nNote = sSeq.vNotes[I];
			if ( int32_t( nNote.ui32Time + sSeq.ui32TickHalf ) >= int32_t( nNote.ui32OffTick ) ) {
				uint32_t ui32Vid = nNote.ui32Vid;
				KeyOff( ui32Vid );
				sSeq.vReleased.push_back( ui32Vid );
				sSeq.vNotes.erase( sSeq.vNotes.begin() + I );
				continue;
			}
			uint32_t ui32F = nNote.ui32Frac + sSeq.ui32TickFrac;
			nNote.ui32Frac = ui32F & 0xFFFF;
			nNote.ui32Time += (ui32F >> 16) + sSeq.ui32TickInt;
			++I;
		}
		return bAny;
	}

	/**
	 * Starts a note (an object from a page table).
	 *
	 * \param _ui32Word The page word.
	 * \param _ui8Note The note.
	 * \param _ui8Vel The velocity.
	 * \param _ui8Pan The pan.
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer.
	 * \param _ui16Slot The track slot.
	 * \param _ui8Group The volume group.
	 * \param _i16PrioAdd Added to the priority.
	 * \return Returns the note's ID or -1.
	 */
	int32_t CMusyXDriver::StartObject( uint32_t _ui32Word, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan, uint8_t _ui8Seq,
		uint16_t _ui16Slot, uint8_t _ui8Group, int16_t _i16PrioAdd ) {
		int32_t i32Prio = std::clamp( int32_t( (_ui32Word >> 8) & 0xFF ) + _i16PrioAdd, 0, 0xFF );
		_ui32Word = (_ui32Word & 0xFFFF00FF) | (uint32_t( i32Prio ) << 8);
		uint16_t ui16Obj = uint16_t( _ui32Word >> 16 );
		switch ( ui16Obj & 0xC000 ) {
			case 0x0000 : {
				return StartMacro( _ui32Word, ui16Obj, _ui8Note, _ui8Vel, _ui8Pan, _ui8Chan, _ui8Seq, 0, _ui16Slot, true, _ui8Group, 0 );
			}
			case 0x4000 : {
				auto aKeymap = m_mKeymaps.find( ui16Obj );
				if ( aKeymap == m_mKeymaps.end() ) { return -1; }
				size_t stE = size_t( _ui8Note & 0x7F ) * 8;
				if ( stE + 8 > aKeymap->second.size() ) { return -1; }
				const uint8_t * pui8E = aKeymap->second.data() + stE;
				uint16_t ui16Entry = uint16_t( (pui8E[0] << 8) | pui8E[1] );
				if ( ui16Entry == 0xFFFF ) { return -1; }
				uint8_t ui8Pan = _ui8Pan;
				if ( pui8E[3] & 0x80 ) { ui8Pan = 0x80; }
				else { ui8Pan = uint8_t( std::clamp( int32_t( pui8E[3] ) - 0x40 + int32_t( _ui8Pan ), 0, 0x7F ) ); }
				int32_t i32Note = std::clamp( int32_t( _ui8Note & 0x7F ) + int8_t( pui8E[2] ), 0, 0x7F );
				int32_t i32Prio2 = std::clamp( i32Prio + int16_t( (pui8E[4] << 8) | pui8E[5] ), 0, 0xFF );
				uint32_t ui32Word = (_ui32Word & 0xFF) | (uint32_t( i32Prio2 ) << 8) | (uint32_t( ui16Entry ) << 16);
				uint8_t ui8Note = uint8_t( i32Note | (_ui8Note & 0x80) );
				if ( ui16Entry & 0xC000 ) {
					return StartLayer( ui32Word, ui16Obj, ui8Note, _ui8Vel, ui8Pan, _ui8Chan, _ui8Seq, 0, _ui16Slot, _ui8Group, 0 );
				}
				return StartMacro( ui32Word, ui16Obj, ui8Note, _ui8Vel, ui8Pan, _ui8Chan, _ui8Seq, 0, _ui16Slot, true, _ui8Group, 0 );
			}
			case 0x8000 : {
				return StartLayer( _ui32Word, ui16Obj, _ui8Note, _ui8Vel, _ui8Pan, _ui8Chan, _ui8Seq, 0, _ui16Slot, _ui8Group, 0 );
			}
			default : {}
		}
		return -1;
	}

	/**
	 * Starts the voices of a layer.
	 *
	 * \param _ui32Word The page word.
	 * \param _ui16Root The root object.
	 * \param _ui8Note The note.
	 * \param _ui8Vel The velocity.
	 * \param _ui8Pan The pan.
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer.
	 * \param _ui16Step The first command.
	 * \param _ui16Slot The track slot.
	 * \param _ui8Group The volume group.
	 * \param _ui8Aux The studio.
	 * \return Returns the note's ID or -1.
	 */
	int32_t CMusyXDriver::StartLayer( uint32_t _ui32Word, uint16_t _ui16Root, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan,
		uint8_t _ui8Seq, uint16_t _ui16Step, uint16_t _ui16Slot, uint8_t _ui8Group, uint8_t _ui8Aux ) {
		auto aLayer = m_mLayers.find( uint16_t( _ui32Word >> 16 ) );
		if ( aLayer == m_mLayers.end() ) { return -1; }
		int32_t i32Ret = -1, i32Prev = -1;
		uint8_t ui8SfxBit = _ui8Note & 0x80;
		int32_t i32Note = _ui8Note & 0x7F;
		const std::vector<uint8_t> &vLayer = aLayer->second;
		for ( size_t I = 0; I + 12 <= vLayer.size(); I += 12 ) {
			const uint8_t * pui8E = vLayer.data() + I;
			uint16_t ui16Obj = uint16_t( (pui8E[0] << 8) | pui8E[1] );
			if ( ui16Obj == 0xFFFF ) { continue; }
			if ( i32Note < pui8E[2] || i32Note > pui8E[3] ) { continue; }
			int32_t i32Note2 = std::clamp( i32Note + int8_t( pui8E[4] ), 0, 0x7F );
			uint8_t ui8Pan;
			if ( pui8E[8] & 0x80 ) { ui8Pan = 0x80; }
			else { ui8Pan = uint8_t( std::clamp( int32_t( pui8E[8] ) - 0x40 + int32_t( _ui8Pan ), 0, 0x7F ) ); }
			uint8_t ui8Vel = uint8_t( (uint32_t( _ui8Vel ) * pui8E[5]) / 127 );
			int32_t i32Prio = std::clamp( int32_t( (_ui32Word >> 8) & 0xFF ) + int16_t( (pui8E[6] << 8) | pui8E[7] ), 0, 0xFF );
			if ( ui16Obj & 0xC000 ) { continue; }
			uint32_t ui32Word = (_ui32Word & 0xFF) | (uint32_t( i32Prio ) << 8) | (uint32_t( ui16Obj ) << 16);
			int32_t i32Id = StartMacro( ui32Word, _ui16Root, uint8_t( i32Note2 | ui8SfxBit ), ui8Vel, ui8Pan, _ui8Chan, _ui8Seq, _ui16Step, _ui16Slot, false, _ui8Group, _ui8Aux );
			if ( i32Id == -1 ) { continue; }
			if ( i32Ret == -1 ) {
				i32Prev = i32Id;
				i32Ret = int32_t( NewVid( uint32_t( i32Id ) & 0xFF ) );
			}
			else {
				m_vVoices[i32Prev&0xFF].i32ChainNext = i32Id;
				m_vVoices[i32Id&0xFF].i32ChainPrev = i32Prev;
				i32Prev = i32Id;
			}
		}
		return i32Ret;
	}

	/**
	 * Starts a SoundMacro on a new voice.
	 *
	 * \param _ui32Word The page word ((macro << 16) | (priority << 8) | max voices).
	 * \param _ui16Root The root object.
	 * \param _ui8Note The note (bit 7 is set for voices that are not played by a song).
	 * \param _ui8Vel The velocity.
	 * \param _ui8Pan The pan.
	 * \param _ui8Chan The channel.
	 * \param _ui8Seq The sequencer.
	 * \param _ui16Step The first command.
	 * \param _ui16Slot The track slot.
	 * \param _bVid If true, the voice gets a note ID, which is returned.
	 * \param _ui8Group The volume group.
	 * \param _ui8Aux The studio.
	 * \return Returns the note's ID or the voice's ID, or -1.
	 */
	int32_t CMusyXDriver::StartMacro( uint32_t _ui32Word, uint16_t _ui16Root, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan,
		uint8_t _ui8Seq, uint16_t _ui16Step, uint16_t _ui16Slot, bool _bVid, uint8_t _ui8Group, uint8_t _ui8Aux ) {
		uint16_t ui16Macro = uint16_t( _ui32Word >> 16 );
		auto aMacro = m_mMacroIds.find( ui16Macro );
		if ( aMacro == m_mMacroIds.end() ) {
			char szBuffer[64];
			std::snprintf( szBuffer, sizeof( szBuffer ), "SoundMacro %.4X is not in the pool.", ui16Macro );
			if ( m_vWarnings.size() < 64 ) { m_vWarnings.push_back( szBuffer ); }
			return -1;
		}
		int32_t i32Voice = AllocVoice( uint8_t( _ui32Word >> 8 ), uint8_t( _ui32Word ), _ui16Root, (_ui8Note & 0x80) != 0 );
		if ( i32Voice == -1 ) { return -1; }
		NS4_MX_VOICE &sVoice = m_vVoices[i32Voice];
		ResetVoice( uint32_t( i32Voice ) );
		sVoice.ui32Flags = (sVoice.ui32Flags & NS4_MVF_SAMPLE_ON) | NS4_MVF_STARTED;
		if ( m_sSynths[i32Voice].ui8State ) { sVoice.ui32Flags |= NS4_MVF_SYNTH_WAS_ON; }
		sVoice.ui32WaitUntil = 0;
		uint8_t ui8Note = _ui8Note;
		if ( ui8Note & 0x80 ) {
			ui8Note &= 0x7F;
			sVoice.ui8Sfx = 1;
			ResetCtrls( uint8_t( i32Voice ), 0xFF );
			sVoice.ui8InitChan = uint8_t( i32Voice );
			sVoice.ui8InitSeq = 0xFF;
		}
		else {
			sVoice.ui8Sfx = 0;
			sVoice.ui8InitChan = _ui8Chan;
			sVoice.ui8InitSeq = _ui8Seq;
		}
		sVoice.ui16MacroId = ui16Macro;
		sVoice.ui16RootObject = _ui16Root;
		sVoice.ui32Age = 0x75300000;
		sVoice.ui16AgeSpeed = 0x400;
		sVoice.i32Macro = aMacro->second;
		sVoice.ui16OrigNote = sVoice.ui16Note = ui8Note;
		sVoice.i8Detune = 0;
		sVoice.ui32Cmd = _ui16Step;
		sVoice.ui8InitVel = _ui8Vel;
		sVoice.ui8InitPan = _ui8Pan;
		sVoice.i32RetMacro = -1;
		sVoice.ui8InitSlot = uint8_t( _ui16Slot );
		sVoice.i32ChainNext = sVoice.i32ChainPrev = -1;
		sVoice.ui8InitGroup = _ui8Group;
		sVoice.ui8InitAux = _ui8Aux;
		sVoice.i32Id = int32_t( (uint32_t( ui16Macro ) << 16) | (uint32_t( ui8Note ) << 8) | uint32_t( i32Voice ) );
		PrioInsert( uint32_t( i32Voice ), uint8_t( _ui32Word >> 8 ) );
		if ( _bVid ) { return int32_t( NewVid( uint32_t( i32Voice ) ) ); }
		return sVoice.i32Id;
	}

	/**
	 * Allocates a voice.
	 *
	 * \param _ui8Prio The priority.
	 * \param _ui8MaxVoices The most voices of the object.
	 * \param _ui16Root The root object.
	 * \param _bSfx If true, the voice is not played by a song.
	 * \return Returns the voice or -1.
	 */
	int32_t CMusyXDriver::AllocVoice( uint8_t _ui8Prio, uint8_t _ui8MaxVoices, uint16_t _ui16Root, bool _bSfx ) {
		uint8_t ui8Count = _bSfx ? m_ui8SfxVoices : m_ui8MusicVoices;
		uint8_t ui8Limit = _bSfx ? m_ui8SfxLimit : m_ui8MusicLimit;
		bool bRestrict = ui8Count >= ui8Limit ? (ui8Limit < m_ui32Voices) : false;
		int32_t i32Cand = -1;
		bool bGeneral = true;
		auto Candidate = [&]( uint8_t _ui8V ) {
			const NS4_MX_VOICE &sV = m_vVoices[_ui8V];
			if ( bRestrict && sV.ui8Sfx != uint8_t( _bSfx ? 1 : 0 ) ) { return; }
			if ( sV.ui32Flags & NS4_MVF_STARTED ) { return; }
			if ( i32Cand == -1 || sV.ui32Age < m_vVoices[i32Cand].ui32Age ) { i32Cand = _ui8V; }
		};
		if ( _ui8MaxVoices < ui8Limit ) {
			uint32_t ui32Obj = 0;
			uint16_t ui16P = m_ui16PrioLowest;
			if ( ui16P != 0xFFFF && ui16P <= _ui8Prio ) {
				do {
					for ( uint8_t V = m_ui8PrioHead[ui16P]; V != 0xFF; V = m_ui8PrioNext[V] ) {
						const NS4_MX_VOICE &sV = m_vVoices[V];
						if ( sV.ui8Busy ) { continue; }
						if ( sV.ui16RootObject != _ui16Root ) { continue; }
						++ui32Obj;
						Candidate( V );
					}
					ui16P = m_ui16PrioNext[ui16P];
				} while ( ui16P != 0xFFFF && ui16P <= _ui8Prio && i32Cand == -1 );
			}
			if ( ui32Obj < _ui8MaxVoices ) {
				while ( ui16P != 0xFFFF && ui32Obj < _ui8MaxVoices ) {
					for ( uint8_t V = m_ui8PrioHead[ui16P]; V != 0xFF; V = m_ui8PrioNext[V] ) {
						const NS4_MX_VOICE &sV = m_vVoices[V];
						if ( !sV.ui8Busy && sV.ui16RootObject == _ui16Root ) { ++ui32Obj; }
					}
					ui16P = m_ui16PrioNext[ui16P];
				}
			}
			if ( ui32Obj >= _ui8MaxVoices ) {
				if ( i32Cand == -1 ) { return -1; }
				bGeneral = false;
			}
			else {
				i32Cand = -1;
			}
		}
		if ( bGeneral ) {
			if ( m_ui8FreeHead != 0xFF && !bRestrict ) {
				i32Cand = m_ui8FreeHead;
			}
			else {
				if ( _ui8Prio < m_ui16PrioLowest ) { return -1; }
				i32Cand = -1;
				for ( uint16_t ui16P = m_ui16PrioLowest; ui16P != 0xFFFF && ui16P <= _ui8Prio && i32Cand == -1; ui16P = m_ui16PrioNext[ui16P] ) {
					for ( uint8_t V = m_ui8PrioHead[ui16P]; V != 0xFF; V = m_ui8PrioNext[V] ) {
						if ( m_vVoices[V].ui8Busy ) { continue; }
						Candidate( V );
					}
				}
				if ( i32Cand == -1 ) { return -1; }
			}
			if ( _ui8Prio < m_vVoices[i32Cand].ui8Priority ) { return -1; }
		}
		uint8_t ui8V = uint8_t( i32Cand );
		if ( m_ui8FreeIn[ui8V] ) {
			if ( m_ui8FreePrev[ui8V] != 0xFF ) { m_ui8FreeNext[m_ui8FreePrev[ui8V]] = m_ui8FreeNext[ui8V]; }
			else { m_ui8FreeHead = m_ui8FreeNext[ui8V]; }
			if ( m_ui8FreeNext[ui8V] != 0xFF ) { m_ui8FreePrev[m_ui8FreeNext[ui8V]] = m_ui8FreePrev[ui8V]; }
			if ( m_ui8FreeTail == ui8V ) { m_ui8FreeTail = m_ui8FreePrev[ui8V]; }
			m_ui8FreeIn[ui8V] = 0;
		}
		else {
			if ( m_vVoices[ui8V].ui8Sfx ) { --m_ui8SfxVoices; }
			else { --m_ui8MusicVoices; }
		}
		if ( _bSfx ) { ++m_ui8SfxVoices; }
		else { ++m_ui8MusicVoices; }
		return i32Cand;
	}

	/**
	 * Removes a voice from its priority list.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::PrioUnlink( uint32_t _ui32Voice ) {
		if ( !m_ui8PrioIn[_ui32Voice] ) { return; }
		uint8_t ui8Prev = m_ui8PrioPrev[_ui32Voice], ui8Next = m_ui8PrioNext[_ui32Voice];
		uint8_t ui8Prio = m_vVoices[_ui32Voice].ui8Priority;
		if ( ui8Prev != 0xFF ) { m_ui8PrioNext[ui8Prev] = ui8Next; }
		else { m_ui8PrioHead[ui8Prio] = ui8Next; }
		if ( ui8Next != 0xFF ) {
			m_ui8PrioPrev[ui8Next] = ui8Prev;
		}
		else if ( ui8Prev == 0xFF ) {
			uint16_t ui16PNext = m_ui16PrioNext[ui8Prio], ui16PPrev = m_ui16PrioPrev[ui8Prio];
			if ( ui16PPrev != 0xFFFF ) { m_ui16PrioNext[ui16PPrev] = ui16PNext; }
			else { m_ui16PrioLowest = ui16PNext; }
			if ( ui16PNext != 0xFFFF ) { m_ui16PrioPrev[ui16PNext] = ui16PPrev; }
		}
		m_ui8PrioIn[_ui32Voice] = 0;
	}

	/**
	 * Puts a voice into a priority list.
	 *
	 * \param _ui32Voice The voice.
	 * \param _ui8Prio The priority.
	 */
	void CMusyXDriver::PrioInsert( uint32_t _ui32Voice, uint8_t _ui8Prio ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		if ( m_ui8PrioIn[_ui32Voice] ) {
			if ( sVoice.ui8Priority == _ui8Prio ) { return; }
			PrioUnlink( _ui32Voice );
		}
		uint8_t ui8Head = m_ui8PrioHead[_ui8Prio];
		m_ui8PrioPrev[_ui32Voice] = 0xFF;
		m_ui8PrioIn[_ui32Voice] = 1;
		m_ui8PrioNext[_ui32Voice] = ui8Head;
		if ( ui8Head != 0xFF ) {
			m_ui8PrioPrev[ui8Head] = uint8_t( _ui32Voice );
		}
		else {
			uint16_t ui16Lowest = m_ui16PrioLowest;
			if ( ui16Lowest == 0xFFFF ) {
				m_ui16PrioNext[_ui8Prio] = m_ui16PrioPrev[_ui8Prio] = 0xFFFF;
				m_ui16PrioLowest = _ui8Prio;
			}
			else if ( _ui8Prio < ui16Lowest ) {
				m_ui16PrioNext[_ui8Prio] = ui16Lowest;
				m_ui16PrioPrev[_ui8Prio] = 0xFFFF;
				m_ui16PrioLowest = _ui8Prio;
				m_ui16PrioPrev[ui16Lowest] = _ui8Prio;
			}
			else {
				uint16_t ui16At = ui16Lowest, ui16Next = m_ui16PrioNext[ui16At];
				while ( ui16Next != 0xFFFF && !(_ui8Prio < ui16Next) ) {
					ui16At = ui16Next;
					ui16Next = m_ui16PrioNext[ui16At];
				}
				m_ui16PrioNext[ui16At] = _ui8Prio;
				m_ui16PrioPrev[_ui8Prio] = ui16At;
				m_ui16PrioNext[_ui8Prio] = ui16Next;
				if ( ui16Next != 0xFFFF ) { m_ui16PrioPrev[ui16Next] = _ui8Prio; }
			}
		}
		m_ui8PrioHead[_ui8Prio] = uint8_t( _ui32Voice );
		sVoice.ui8Priority = _ui8Prio;
	}

	/**
	 * Unlinks a voice from its note.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::ResetVoice( uint32_t _ui32Voice ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		if ( sVoice.i32Id != -1 && sVoice.ui8Chan != 0xFF ) {
			if ( sVoice.ui8Seq == 0xFF ) {
				if ( m_ui8LastVoiceNoSeq[_ui32Voice] == _ui32Voice ) { m_ui8LastVoiceNoSeq[_ui32Voice] = 0xFF; }
			}
			else if ( m_ui8LastVoice[sVoice.ui8Chan&0xF] == _ui32Voice ) {
				m_ui8LastVoice[sVoice.ui8Chan&0xF] = 0xFF;
			}
		}
		if ( sVoice.i32Id == -1 ) { return; }
		if ( sVoice.i32ChainPrev != -1 ) {
			m_vVoices[sVoice.i32ChainPrev&0xFF].i32ChainNext = sVoice.i32ChainNext;
			if ( sVoice.i32ChainNext != -1 ) { m_vVoices[sVoice.i32ChainNext&0xFF].i32ChainPrev = sVoice.i32ChainPrev; }
		}
		else if ( sVoice.i32ChainNext != -1 ) {
			int32_t i32Idx = sVoice.ui32Vid == 0xFFFFFFFF ? -1 : FindVid( sVoice.ui32Vid );
			if ( i32Idx >= 0 ) { m_vVids[i32Idx].i32Voice = sVoice.i32ChainNext; }
			NS4_MX_VOICE &sNext = m_vVoices[sVoice.i32ChainNext&0xFF];
			sNext.i32ChainPrev = -1;
			sNext.ui32Vid = sVoice.ui32Vid;
		}
		else if ( sVoice.ui32Vid != 0xFFFFFFFF ) {
			int32_t i32Idx = FindVid( sVoice.ui32Vid );
			if ( i32Idx >= 0 ) { m_vVids.erase( m_vVids.begin() + i32Idx ); }
		}
		sVoice.ui32Vid = 0xFFFFFFFF;
	}

	/**
	 * Returns a voice to the free list.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::FreeVoice( uint32_t _ui32Voice ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		PrioUnlink( _ui32Voice );
		sVoice.ui8Priority = 0;
		sVoice.i32Macro = -1;
		if ( !m_ui8FreeIn[_ui32Voice] ) {
			m_ui8FreeIn[_ui32Voice] = 1;
			if ( m_ui8FreeHead != 0xFF ) {
				m_ui8FreeNext[_ui32Voice] = 0xFF;
				m_ui8FreePrev[_ui32Voice] = m_ui8FreeTail;
				m_ui8FreeNext[m_ui8FreeTail] = uint8_t( _ui32Voice );
			}
			else {
				m_ui8FreeNext[_ui32Voice] = m_ui8FreePrev[_ui32Voice] = 0xFF;
				m_ui8FreeHead = uint8_t( _ui32Voice );
			}
			m_ui8FreeTail = uint8_t( _ui32Voice );
			if ( sVoice.ui8Sfx ) { --m_ui8SfxVoices; }
			else { --m_ui8MusicVoices; }
		}
		sVoice.i32Id = -1;
	}

	/**
	 * Gives a voice a note ID.
	 *
	 * \param _ui32Voice The voice.
	 * \return Returns the note ID.
	 */
	uint32_t CMusyXDriver::NewVid( uint32_t _ui32Voice ) {
		uint32_t ui32Vid;
		do {
			ui32Vid = m_ui32VidCounter++;
		} while ( ui32Vid == 0xFFFFFFFF || FindVid( ui32Vid ) >= 0 );
		NS4_MX_VID sVid = { ui32Vid, m_vVoices[_ui32Voice].i32Id };
		auto aPos = std::lower_bound( m_vVids.begin(), m_vVids.end(), ui32Vid, []( const NS4_MX_VID &_vLeft, uint32_t _ui32Right ) { return _vLeft.ui32Vid < _ui32Right; } );
		m_vVids.insert( aPos, sVid );
		m_vVoices[_ui32Voice].ui32Vid = ui32Vid;
		return ui32Vid;
	}

	/**
	 * Finds a note ID.
	 *
	 * \param _ui32Vid The note ID.
	 * \return Returns the index in m_vVids or -1.
	 */
	int32_t CMusyXDriver::FindVid( uint32_t _ui32Vid ) const {
		auto aPos = std::lower_bound( m_vVids.begin(), m_vVids.end(), _ui32Vid, []( const NS4_MX_VID &_vLeft, uint32_t _ui32Right ) { return _vLeft.ui32Vid < _ui32Right; } );
		if ( aPos == m_vVids.end() || aPos->ui32Vid != _ui32Vid ) { return -1; }
		return int32_t( aPos - m_vVids.begin() );
	}

	/**
	 * Releases the key of a note.
	 *
	 * \param _ui32Vid The note ID.
	 */
	void CMusyXDriver::KeyOff( uint32_t _ui32Vid ) {
		int32_t i32Idx = FindVid( _ui32Vid );
		if ( i32Idx < 0 ) { return; }
		int32_t i32Id = m_vVids[i32Idx].i32Voice;
		uint32_t ui32Guard = 0;
		while ( i32Id != -1 && ui32Guard++ < NS4_MX_MAX_VOICES * 2 ) {
			NS4_MX_VOICE &sVoice = m_vVoices[i32Id&0xFF];
			if ( sVoice.i32Id == i32Id ) { sVoice.ui32Flags |= NS4_MVF_KEYOFF; }
			i32Id = sVoice.i32ChainNext;
		}
	}

	/**
	 * Converts a time in ticks to milliseconds * 256.
	 *
	 * \param _sVoice The voice.
	 * \param _ui32Ticks The ticks.
	 * \return Returns the time.
	 */
	uint32_t CMusyXDriver::TicksToTime( const NS4_MX_VOICE &_sVoice, uint32_t _ui32Ticks ) const {
		uint32_t ui32Rate = m_ui32TickRate[_sVoice.ui8Seq == 0xFF ? 3 : 0];
		if ( !ui32Rate ) { return 0; }
		uint32_t ui32T = (_ui32Ticks << 16) / ui32Rate;
		return (ui32T * 1000) >> 5;
	}

	/**
	 * Determines if a voice is the last voice of its channel.
	 *
	 * \param _sVoice The voice.
	 * \return Returns true if the voice is its channel's last voice.
	 */
	bool CMusyXDriver::IsLastVoice( const NS4_MX_VOICE &_sVoice ) const {
		if ( _sVoice.i32Id == -1 || _sVoice.ui8Chan == 0xFF ) { return false; }
		uint32_t ui32V = uint32_t( _sVoice.i32Id ) & 0xFF;
		if ( _sVoice.ui8Seq == 0xFF ) { return m_ui8LastVoiceNoSeq[ui32V] == ui32V; }
		return m_ui8LastVoice[_sVoice.ui8Chan&0xF] == ui32V;
	}

	/**
	 * Sets the note of a voice and remembers it as the channel's last note.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::StoreLastNote( uint32_t _ui32Voice ) {
		const NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		if ( IsLastVoice( sVoice ) ) {
			m_ui8LastNote[sVoice.ui8Seq == 0xFF ? 1 : 0][sVoice.ui8Chan&0xF] = uint8_t( sVoice.ui16Note );
		}
	}

	/**
	 * Applies a volume curve table.
	 *
	 * \param _ui16Table The table.
	 * \param _ui32Vol The volume.
	 * \return Returns the new volume.
	 */
	uint32_t CMusyXDriver::Curve( uint16_t _ui16Table, uint32_t _ui32Vol ) const {
		if ( !_ui16Table ) { return _ui32Vol; }
		auto aTable = m_mTables.find( _ui16Table );
		if ( aTable == m_mTables.end() ) { return _ui32Vol; }
		const std::vector<uint8_t> &vT = aTable->second;
		uint32_t ui32Idx = _ui32Vol >> 16;
		if ( ui32Idx + 1 >= vT.size() ) { return ui32Idx < vT.size() ? uint32_t( vT[ui32Idx] ) << 16 : _ui32Vol; }
		if ( ui32Idx < 0x7F ) {
			return (uint32_t( vT[ui32Idx] ) << 16) + uint32_t( Mul( int32_t( vT[ui32Idx+1] ) - int32_t( vT[ui32Idx] ), int32_t( _ui32Vol & 0xFFFF ) ) );
		}
		return uint32_t( vT[ui32Idx] ) << 16;
	}

	/**
	 * Starts waiting (WAIT_TICKS, WAIT_MS and the commands that end with a wait).
	 *
	 * \param _ui32Voice The voice.
	 * \param _cCmd The command.
	 * \return Returns true if the voice waits.
	 */
	bool CMusyXDriver::Wait( uint32_t _ui32Voice, const NS4_MX_CMD &_cCmd ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		uint32_t ui32T = _cCmd.ui32W1 >> 16;
		if ( !ui32T ) { return false; }
		if ( (_cCmd.ui32W0 >> 8) & 1 ) {
			if ( sVoice.ui32Flags & NS4_MVF_KEYOFF ) { return false; }
			sVoice.ui32Flags |= NS4_MVF_WAIT_KEYOFF;
		}
		else {
			sVoice.ui32Flags &= ~NS4_MVF_WAIT_KEYOFF;
		}
		if ( (_cCmd.ui32W0 >> 24) & 1 ) {
			if ( !(sVoice.ui32Flags & NS4_MVF_SAMPLE_PENDING) && !m_sSynths[_ui32Voice].ui8State ) { return false; }
			sVoice.ui32Flags |= NS4_MVF_WAIT_SAMPLE_END;
		}
		else {
			sVoice.ui32Flags &= ~NS4_MVF_WAIT_SAMPLE_END;
		}
		if ( (_cCmd.ui32W0 >> 16) & 1 ) { ui32T = Random() % ui32T; }
		if ( ui32T == 0xFFFF ) {
			sVoice.ui32WaitUntil = 0xFFFFFFFF;
		}
		else {
			bool bMs = ((_cCmd.ui32W1 >> 8) & 1) != 0;
			ui32T = bMs ? (ui32T << 8) : TicksToTime( sVoice, ui32T );
			if ( bMs ) {
				sVoice.ui32WaitUntil = sVoice.ui32Time + ui32T;
			}
			else {
				uint32_t ui32Until = sVoice.ui32WaitBase + ui32T;
				sVoice.ui32WaitUntil = ui32Until;
				if ( !(sVoice.ui32Time < ui32Until) ) {
					sVoice.ui32WaitBase = ui32Until;
					sVoice.ui32WaitUntil = 0;
				}
			}
		}
		return sVoice.ui32WaitUntil != 0;
	}

	/**
	 * Starts a volume ramp (ENVELOPE, FADEIN).
	 *
	 * \param _ui32Voice The voice.
	 * \param _cCmd The command.
	 * \param _ui32Start The volume at the start of the ramp.
	 */
	void CMusyXDriver::VolumeRamp( uint32_t _ui32Voice, const NS4_MX_CMD &_cCmd, uint32_t _ui32Start ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		uint32_t ui32T = _cCmd.ui32W1 >> 16;
		ui32T = ((_cCmd.ui32W1 >> 8) & 1) ? (ui32T << 8) : TicksToTime( sVoice, ui32T );
		sVoice.i32VolTime = int32_t( ui32T );
		int32_t i32Steps = int32_t( ui32T >> 8 );
		if ( !i32Steps ) { i32Steps = 1; }
		uint32_t ui32Target = ((sVoice.ui32Vol * CmdByte( _cCmd, 2 )) >> 7) + (uint32_t( CmdByte( _cCmd, 1 ) ) << 16);
		if ( ui32Target > 0x7F0000 ) { ui32Target = 0x7F0000; }
		ui32Target = Curve( uint16_t( (CmdByte( _cCmd, 7 ) << 8) | CmdByte( _cCmd, 0 ) ), ui32Target );
		sVoice.ui32VolTarget = ui32Target;
		sVoice.i32VolRate = (int32_t( ui32Target ) - int32_t( _ui32Start )) / i32Steps;
		sVoice.ui32Vol = _ui32Start;
		sVoice.ui32Flags |= NS4_MVF_VOL_RAMP;
	}

	/**
	 * Runs a voice's SoundMacro for one frame.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::RunMacro( uint32_t _ui32Voice ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		if ( sVoice.ui32Flags & (NS4_MVF_SYNTH_WAS_ON | NS4_MVF_STARTED) ) {
			if ( sVoice.ui32Flags & NS4_MVF_SYNTH_WAS_ON ) {
				sVoice.ui32Flags &= ~NS4_MVF_SYNTH_WAS_ON;
				m_sSynths[_ui32Voice].ui8State = 0;
			}
			if ( sVoice.ui32Flags & NS4_MVF_FREE_PENDING ) {
				sVoice.ui32Flags = 0;
				FreeVoice( _ui32Voice );
				return;
			}
			static const uint8_t ui8Defaults[NS4_ME_TOTAL] = { 0x07, 0x0A, 0x83, 0x80, 0x84, 0x01, 0x40, 0x41, 0x5B };
			for ( uint32_t I = 0; I < NS4_ME_TOTAL; ++I ) {
				std::memset( &sVoice.eEval[I], 0, sizeof( sVoice.eEval[I] ) );
				sVoice.eEval[I].eiInputs[0].ui8Ctrl = ui8Defaults[I];
				sVoice.eEval[I].eiInputs[0].i16Scale = 0x100;
				sVoice.eEval[I].ui8Count = 1;
			}
			sVoice.ui8Chan = sVoice.ui8InitChan;
			sVoice.ui8Seq = sVoice.ui8InitSeq;
			sVoice.ui32PanTarget[1] = 0;
			sVoice.ui32Pan[1] = 0;
			sVoice.ui32Vol = sVoice.ui32OrigVol = uint32_t( sVoice.ui8InitVel ) << 16;
			sVoice.ui8Slot = sVoice.ui8InitSlot;
			sVoice.ui32Pan[0] = sVoice.ui32PanTarget[0] = uint32_t( sVoice.ui8InitPan ) << 16;
			uint8_t ui8Tab = sVoice.ui8Seq == 0xFF ? 1 : 0;
			uint8_t ui8Last = m_ui8LastNote[ui8Tab][sVoice.ui8Chan&0xF];
			sVoice.ui8LastNote = ui8Last == 0xFF ? uint8_t( sVoice.ui16OrigNote ) : ui8Last;
			m_ui8LastNote[ui8Tab][sVoice.ui8Chan&0xF] = uint8_t( sVoice.ui16OrigNote );
			if ( sVoice.i32Id != -1 && sVoice.ui8Chan != 0xFF ) {
				if ( sVoice.ui8Seq == 0xFF ) { m_ui8LastVoiceNoSeq[_ui32Voice] = uint8_t( _ui32Voice ); }
				else { m_ui8LastVoice[sVoice.ui8Chan&0xF] = uint8_t( _ui32Voice ); }
			}
			sVoice.ui32PortaLength = 100;
			sVoice.ui8RevScale = 0x80;
			sVoice.ui32PortaTime = 0;
			sVoice.ui8PortaMode = 0;
			sVoice.ui8PwDown = sVoice.ui8PwUp = 2;
			sVoice.ui8RevAdd = 0;
			sVoice.ui16LoopCount = 0;
			sVoice.ui8SweepCount[0] = sVoice.ui8SweepCount[1] = 0;
			sVoice.ui32Sweep[0] = sVoice.ui32Sweep[1] = 0;
			sVoice.lLfo[0].ui32Period = 0;
			sVoice.lLfo[0].i16Value = 0;
			sVoice.lLfo[1].ui32Period = 0;
			sVoice.lLfo[1].i16Value = 0;
			sVoice.i32TrapMacro = -1;
			sVoice.ui32TrapCmd = 0;
			sVoice.ui32SampleInfo = 0x4000AC44;
			sVoice.ui16PwCache = 0x2000;
			sVoice.ui8Group = sVoice.ui8InitGroup;
			sVoice.ui8Aux = sVoice.ui8InitAux;
			sVoice.ui32Flags &= NS4_MVF_KEYOFF;
			std::memset( sVoice.ui16Vars, 0, sizeof( sVoice.ui16Vars ) );
			sVoice.ui32WaitBase = 0;
			sVoice.ui32Time = 0;
		}
		if ( sVoice.i32TrapMacro != -1 && !(sVoice.ui32Flags & NS4_MVF_PEDAL) && (sVoice.ui32Flags & NS4_MVF_KEYOFF) ) {
			sVoice.i32Macro = sVoice.i32TrapMacro;
			sVoice.ui32Cmd = sVoice.ui32TrapCmd;
			sVoice.ui32WaitUntil = 0;
			sVoice.i32TrapMacro = -1;
			sVoice.ui32TrapCmd = 0;
		}
		if ( sVoice.ui32WaitUntil ) {
			sVoice.ui32Time += m_ui32Dt;
			if ( (sVoice.ui32Flags & NS4_MVF_WAIT_KEYOFF) && !(sVoice.ui32Flags & NS4_MVF_PEDAL) && (sVoice.ui32Flags & NS4_MVF_KEYOFF) ) {
				sVoice.ui32Flags &= ~NS4_MVF_WAIT_KEYOFF;
				sVoice.ui32WaitBase = sVoice.ui32Time;
				sVoice.ui32WaitUntil = 0;
			}
			if ( (sVoice.ui32Flags & NS4_MVF_WAIT_SAMPLE_END) && !m_sSynths[_ui32Voice].ui8State ) {
				sVoice.ui32WaitUntil = 0;
				sVoice.ui32Flags &= ~NS4_MVF_WAIT_SAMPLE_END;
				sVoice.ui32WaitBase = sVoice.ui32Time;
			}
			if ( sVoice.ui32WaitUntil == 0xFFFFFFFF ) { return; }
			if ( sVoice.ui32Time < sVoice.ui32WaitUntil ) { return; }
			sVoice.ui32WaitBase = sVoice.ui32WaitUntil;
			sVoice.ui32WaitUntil = 0;
			return;
		}
		for ( uint32_t ui32Count = 0; ui32Count < 32; ++ui32Count ) {
			if ( sVoice.i32Macro < 0 || size_t( sVoice.i32Macro ) >= m_vMacros.size() ) { break; }
			const std::vector<NS4_MX_CMD> &vCmds = m_vMacros[sVoice.i32Macro];
			if ( sVoice.ui32Cmd >= vCmds.size() ) {
				ResetVoice( _ui32Voice );
				FreeVoice( _ui32Voice );
				break;
			}
			NS4_MX_CMD cCmd = vCmds[sVoice.ui32Cmd++];
			if ( RunCmd( _ui32Voice, cCmd ) ) { break; }
		}
		sVoice.ui32Time += m_ui32Dt;
	}

	/**
	 * Runs a SoundMacro command.
	 *
	 * \param _ui32Voice The voice.
	 * \param _cCmd The command.
	 * \return Returns true if the macro stops for this frame.
	 */
	bool CMusyXDriver::RunCmd( uint32_t _ui32Voice, NS4_MX_CMD &_cCmd ) {
		NS4_MX_VOICE &sVoice = m_vVoices[_ui32Voice];
		uint32_t ui32W0 = _cCmd.ui32W0, ui32W1 = _cCmd.ui32W1;
		auto EndVoice = [&]() {
			ResetVoice( _ui32Voice );
			FreeVoice( _ui32Voice );
			return true;
		};
		auto Jump = [&]( bool _bSave ) {
			auto aMacro = m_mMacroIds.find( uint16_t( ui32W0 >> 16 ) );
			if ( aMacro == m_mMacroIds.end() ) { return false; }
			if ( _bSave ) {
				sVoice.i32RetMacro = sVoice.i32Macro;
				sVoice.ui32RetCmd = sVoice.ui32Cmd;
			}
			sVoice.i32Macro = aMacro->second;
			sVoice.ui32Cmd = ui32W1 & 0xFFFF;
			return true;
		};
		auto Select = [&]( uint32_t _ui32Eval, uint32_t _ui32Flag ) {
			NS4_MX_EVALUATOR &eEval = sVoice.eEval[_ui32Eval];
			uint8_t ui8Combine = uint8_t( ui32W1 & 0xFF );
			if ( !(sVoice.ui32Flags & _ui32Flag) || !ui8Combine ) {
				sVoice.ui32Flags |= _ui32Flag;
				eEval.ui8Count = 0;
			}
			if ( eEval.ui8Count >= 4 ) { return; }
			uint8_t ui8Ctrl = uint8_t( ui32W0 >> 8 );
			switch ( ui8Ctrl ) {
				case 0x80 : { ui8Ctrl = 0x80; break; }
				case 0x81 : { ui8Ctrl = 0x82; break; }
				case 0x82 : { ui8Ctrl = 0xA0; break; }
				case 0x83 : { ui8Ctrl = 0xA1; break; }
				case 0x84 : { ui8Ctrl = 0x83; break; }
				case 0x85 : { ui8Ctrl = 0x84; break; }
				default : {}
			}
			NS4_MX_EVAL_INPUT &eiIn = eEval.eiInputs[eEval.ui8Count++];
			eiIn.ui8Ctrl = ui8Ctrl;
			eiIn.ui8Combine = ui8Combine;
			eiIn.i16Scale = int16_t( (int32_t( int16_t( ui32W0 >> 16 ) ) << 8) / 100 );
		};
		switch ( ui32W0 & 0x7F ) {
			case 0x00 : { return EndVoice(); }
			case 0x01 : {
				if ( !((ui32W0 >> 8) & 0xFF) || sVoice.i32RetMacro == -1 ) { return EndVoice(); }
				sVoice.i32Macro = sVoice.i32RetMacro;
				sVoice.ui32Cmd = sVoice.ui32RetCmd;
				return false;
			}
			case 0x02 : {
				if ( sVoice.ui16Note >= ((ui32W0 >> 8) & 0xFF) ) { Jump( false ); }
				return false;
			}
			case 0x03 : {
				if ( (sVoice.ui32Vol >> 16) >= ((ui32W0 >> 8) & 0xFF) ) { Jump( false ); }
				return false;
			}
			case 0x04 : { return Wait( _ui32Voice, _cCmd ); }
			case 0x05 : {
				if ( !sVoice.ui16LoopCount ) {
					uint16_t ui16Count = uint16_t( ui32W1 >> 16 );
					if ( (ui32W0 >> 16) & 1 ) { sVoice.ui16LoopCount = ui16Count ? uint16_t( Random() % ui16Count ) : 0; }
					else { sVoice.ui16LoopCount = ui16Count; }
					if ( sVoice.ui16LoopCount != 0xFFFF ) {
						if ( sVoice.ui16LoopCount == 0 ) { return false; }
					}
				}
				else if ( sVoice.ui16LoopCount != 0xFFFF ) {
					if ( --sVoice.ui16LoopCount == 0 ) { return false; }
				}
				if ( (ui32W0 >> 8) & 1 ) {
					if ( (sVoice.ui32Flags & (NS4_MVF_PEDAL | NS4_MVF_KEYOFF)) == NS4_MVF_KEYOFF ) {
						sVoice.ui16LoopCount = 0;
						return false;
					}
				}
				if ( (ui32W0 >> 24) & 1 ) {
					if ( !(sVoice.ui32Flags & NS4_MVF_SAMPLE_PENDING) && !m_sSynths[_ui32Voice].ui8State ) {
						sVoice.ui16LoopCount = 0;
						return false;
					}
				}
				sVoice.ui32Cmd = ui32W1 & 0xFFFF;
				return false;
			}
			case 0x06 : {
				if ( !Jump( true ) ) { return EndVoice(); }
				return false;
			}
			case 0x07 : {
				_cCmd.ui32W1 = (_cCmd.ui32W1 & 0xFFFF00FF) | 0x100;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x08 : {
				int32_t i32Note = std::clamp( int32_t( sVoice.ui16OrigNote ) + int8_t( ui32W0 >> 8 ), 0, 0x7F );
				if ( sVoice.ui8Sfx ) { i32Note |= 0x80; }
				uint32_t ui32Word = (ui32W0 & 0xFFFF0000) | (((ui32W1 >> 16) & 0xFF) << 8) | (ui32W1 >> 24);
				sVoice.ui8Busy = 1;
				int32_t i32Id = StartMacro( ui32Word, sVoice.ui16RootObject, uint8_t( i32Note ), uint8_t( sVoice.ui32Vol >> 16 ), uint8_t( sVoice.ui32Pan[0] >> 16 ),
					sVoice.ui8Chan, sVoice.ui8Seq, uint16_t( ui32W1 & 0xFFFF ), sVoice.ui8Slot, false, sVoice.ui8Group, sVoice.ui8Aux );
				sVoice.ui8Busy = 0;
				if ( i32Id != -1 ) {
					NS4_MX_VOICE &sNew = m_vVoices[i32Id&0xFF];
					sNew.i32ChainPrev = sVoice.i32Id;
					if ( sVoice.i32ChainNext != -1 ) {
						sNew.i32ChainNext = sVoice.i32ChainNext;
						m_vVoices[sVoice.i32ChainNext&0xFF].i32ChainPrev = i32Id;
					}
					sVoice.i32ChainNext = i32Id;
				}
				return false;
			}
			case 0x09 : {
				uint32_t ui32Id = ((uint32_t( sVoice.ui16OrigNote ) + ((ui32W0 >> 8) & 0xFF)) << 8) | ((ui32W0 >> 16) << 16);
				for ( uint32_t I = 0; I < m_ui32Voices; ++I ) {
					if ( m_vVoices[I].i32Id == int32_t( ui32Id | I ) ) { m_vVoices[I].ui32Flags |= NS4_MVF_KEYOFF; }
				}
				return false;
			}
			case 0x0A : {
				if ( sVoice.ui8Chan != 0xFF && ((Evaluate( sVoice, NS4_ME_MODWHEEL ) >> 7) & 0xFF) >= ((ui32W0 >> 8) & 0xFF) ) { Jump( false ); }
				return false;
			}
			case 0x0B : {
				int32_t i32Diff = int32_t( (uint32_t( sVoice.ui16Note ) << 16) - (ui32W0 & 0xFF0000) );
				int32_t i32Pan = (Mul( i32Diff, int8_t( ui32W0 >> 8 ) ) >> 7) + int32_t( (ui32W0 >> 24) << 16 );
				i32Pan = std::clamp( i32Pan, 0, 0x7F0000 );
				sVoice.ui32Pan[0] = sVoice.ui32PanTarget[0] = uint32_t( i32Pan );
				return false;
			}
			case 0x0C : {
				auto aTable = m_mTables.find( uint16_t( ui32W0 >> 8 ) );
				if ( aTable == m_mTables.end() || aTable->second.size() < 8 ) { return false; }
				const uint8_t * pui8T = aTable->second.data();
				NS4_MX_SYNTH &sSynth = m_sSynths[_ui32Voice];
				sSynth.ui16Attack = uint16_t( pui8T[0] | (pui8T[1] << 8) );
				sSynth.ui16Decay = uint16_t( pui8T[2] | (pui8T[3] << 8) );
				sSynth.fSustain = float( double( float( uint16_t( pui8T[4] | (pui8T[5] << 8) ) ) ) * (1.0 / 4096.0) );
				sSynth.ui16Release = uint16_t( pui8T[6] | (pui8T[7] << 8) );
				sVoice.ui32Flags |= NS4_MVF_ADSR_SET;
				return false;
			}
			case 0x0D : {
				uint32_t ui32Base = CmdByte( _cCmd, 6 ) ? sVoice.ui32OrigVol : sVoice.ui32Vol;
				uint32_t ui32Vol = (ui32Base * ((ui32W0 >> 8) & 0xFF)) >> 7;
				ui32Vol += uint32_t( CmdByte( _cCmd, 1 ) ) << 16;
				if ( ui32Vol > 0x7F0000 ) { ui32Vol = 0x7F0000; }
				sVoice.ui32Vol = Curve( uint16_t( (CmdByte( _cCmd, 7 ) << 8) | CmdByte( _cCmd, 0 ) ), ui32Vol );
				return false;
			}
			case 0x0E :
			case 0x15 : {
				uint32_t ui32I = (ui32W0 & 0x7F) == 0x0E ? 0 : 1;
				uint32_t ui32Ms = ui32W0 >> 16;
				sVoice.ui32PanTime[ui32I] = ui32Ms << 8;
				int32_t i32Width = int32_t( int8_t( CmdByte( _cCmd, 7 ) ) ) << 16;
				sVoice.ui32Pan[ui32I] = ((ui32W0 >> 8) & 0xFF) << 16;
				sVoice.ui32PanTarget[ui32I] = sVoice.ui32Pan[ui32I] + uint32_t( i32Width );
				if ( sVoice.ui32PanTime[ui32I] ) { sVoice.ui32PanRate[ui32I] = uint32_t( i32Width ) / ui32Ms; }
				else { sVoice.ui32PanRate[ui32I] = uint32_t( i32Width ); }
				return false;
			}
			case 0x0F : {
				VolumeRamp( _ui32Voice, _cCmd, sVoice.ui32Vol );
				return false;
			}
			case 0x10 : {
				auto aSample = m_mSampleIds.find( uint16_t( ui32W0 >> 8 ) );
				if ( aSample == m_mSampleIds.end() ) {
					char szBuffer[64];
					std::snprintf( szBuffer, sizeof( szBuffer ), "Sample %.4X is not in the sample directory.", uint16_t( ui32W0 >> 8 ) );
					if ( m_vWarnings.size() < 64 ) { m_vWarnings.push_back( szBuffer ); }
					return false;
				}
				const NS4_MX_SAMPLE &sSample = m_vSamples[aSample->second];
				uint32_t ui32Offset;
				switch ( ui32W0 >> 24 ) {
					case 0 : { ui32Offset = ui32W1; break; }
					case 1 : { ui32Offset = ((0x7F - (sVoice.ui32Vol >> 16)) * ui32W1) / 127; break; }
					case 2 : { ui32Offset = ((sVoice.ui32Vol >> 16) * ui32W1) / 127; break; }
					default : { ui32Offset = 0; }
				}
				if ( ui32Offset >= sSample.ui32Samples ) { ui32Offset = sSample.ui32Samples ? sSample.ui32Samples - 1 : 0; }
				SynthSetSample( _ui32Voice, uint32_t( aSample->second ), ui32Offset, !(sVoice.ui32Flags & NS4_MVF_ADSR_SET) );
				sVoice.ui32SampleInfo = (uint32_t( sSample.ui8RootKey ) << 24) | sSample.ui32Rate;
				sVoice.ui32Flags |= NS4_MVF_SAMPLE_PENDING;
				return false;
			}
			case 0x11 : {
				m_sSynths[_ui32Voice].ui16Release = 20;
				SynthRelease( _ui32Voice );
				return false;
			}
			case 0x12 : {
				sVoice.ui32Flags |= NS4_MVF_SYNTH_KEYOFF;
				return false;
			}
			case 0x13 : {
				if ( (Random() & 0xFF) >= ((ui32W0 >> 8) & 0xFF) ) { Jump( false ); }
				return false;
			}
			case 0x14 : {
				VolumeRamp( _ui32Voice, _cCmd, 0 );
				return false;
			}
			case 0x17 : {
				int32_t i32Lo, i32Hi;
				if ( !CmdByte( _cCmd, 6 ) ) {
					i32Lo = CmdByte( _cCmd, 2 );
					i32Hi = CmdByte( _cCmd, 0 );
					if ( i32Hi < i32Lo ) { std::swap( i32Lo, i32Hi ); }
				}
				else {
					i32Lo = std::clamp( int32_t( int16_t( sVoice.ui16Note - CmdByte( _cCmd, 2 ) ) ), 0, 0x7F );
					i32Hi = std::clamp( int32_t( int16_t( sVoice.ui16Note + CmdByte( _cCmd, 0 ) ) ), 0, 0x7F );
				}
				uint32_t ui32Detune;
				if ( CmdByte( _cCmd, 7 ) ) { ui32Detune = uint32_t( int32_t( Random() % 200 ) - 100 ) & 0xFF; }
				else { ui32Detune = (ui32W0 >> 16) & 0xFF; }
				int32_t i32Range = i32Hi - i32Lo + 1;
				int32_t i32Note = i32Lo + (i32Range ? int32_t( Random() ) % i32Range : 0);
				sVoice.ui16Note = uint16_t( i32Note & 0x7F );
				sVoice.i8Detune = int8_t( ui32Detune );
				StoreLastNote( _ui32Voice );
				_cCmd.ui32W0 = 4;
				_cCmd.ui32W1 = 0;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x18 : {
				uint16_t ui16Base = (ui32W0 >> 24) ? sVoice.ui16OrigNote : sVoice.ui16Note;
				int32_t i32Note = int16_t( uint16_t( ui16Base + int8_t( ui32W0 >> 8 ) ) );
				sVoice.ui16Note = uint16_t( i32Note < 0 ? 0 : (uint16_t( i32Note ) >= 0x80 ? 0x7F : i32Note) );
				sVoice.i8Detune = int8_t( ui32W0 >> 16 );
				StoreLastNote( _ui32Voice );
				_cCmd.ui32W0 = 4;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x19 : {
				sVoice.ui16Note = uint16_t( (ui32W0 >> 8) & 0x7F );
				sVoice.i8Detune = int8_t( ui32W0 >> 16 );
				StoreLastNote( _ui32Voice );
				_cCmd.ui32W0 = 4;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x1A : {
				uint16_t ui16Note = uint16_t( sVoice.ui8LastNote + int8_t( ui32W0 >> 8 ) );
				if ( int16_t( ui16Note ) < 0 ) { ui16Note = 0; }
				else if ( ui16Note >= 0x80 ) { ui16Note = 0x7F; }
				sVoice.ui16Note = ui16Note;
				sVoice.i8Detune = int8_t( ui32W0 >> 16 );
				if ( sVoice.ui8Chan != 0xFF ) { m_ui8LastNote[sVoice.ui8Seq == 0xFF ? 1 : 0][sVoice.ui8Chan&0xF] = uint8_t( sVoice.ui16Note ); }
				_cCmd.ui32W0 = 4;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x1B : {
				sVoice.ui8PortaMode = uint8_t( ui32W0 >> 16 );
				uint32_t ui32T = ui32W1 >> 16;
				sVoice.ui32PortaLength = ((ui32W1 >> 8) & 1) ? (ui32T << 8) : TicksToTime( sVoice, ui32T );
				switch ( CmdByte( _cCmd, 2 ) ) {
					case 0 : {
						sVoice.ui32Flags = (sVoice.ui32Flags & ~NS4_MVF_PORTA_ON) | NS4_MVF_PORTA_OFF;
						if ( sVoice.ui8Chan != 0xFF ) { m_ui8PortaFlag[sVoice.ui8Seq == 0xFF ? 1 : 0][sVoice.ui8Chan&0xF] = 0; }
						break;
					}
					case 1 : {
						if ( !(sVoice.ui32Flags & NS4_MVF_PORTA_ON) ) {
							if ( (sVoice.ui32Flags & NS4_MVF_PORTA_LEGATO) == 0 ) {
								sVoice.ui32PortaTime = (sVoice.ui8PortaMode == 1 && !(sVoice.ui32Flags & NS4_MVF_PORTA_SEEN)) ? 0 : sVoice.ui32PortaLength;
								sVoice.ui32PortaPitch = uint32_t( sVoice.ui8LastNote ) << 16;
							}
							if ( sVoice.ui8Chan != 0xFF ) { m_ui8PortaFlag[sVoice.ui8Seq == 0xFF ? 1 : 0][sVoice.ui8Chan&0xF] = 1; }
						}
						sVoice.ui32Flags |= NS4_MVF_PORTA_ON | NS4_MVF_PORTA_OFF;
						break;
					}
					default : {}
				}
				return false;
			}
			case 0x1C : {
				if ( (ui32W0 >> 24) & 3 ) { sVoice.ui32Flags |= NS4_MVF_VIBRATO_MOD; }
				else { sVoice.ui32Flags &= ~NS4_MVF_VIBRATO_MOD; }
				uint32_t ui32T = ui32W1 >> 16;
				ui32T = ((ui32W1 >> 8) & 1) ? (ui32T << 8) : TicksToTime( sVoice, ui32T );
				if ( !ui32T ) {
					sVoice.ui32Flags &= ~NS4_MVF_VIBRATO;
					return false;
				}
				sVoice.ui32VibPeriod = ui32T;
				sVoice.ui32Flags |= NS4_MVF_VIBRATO;
				int8_t i8Semis = int8_t( ui32W0 >> 8 ), i8Cents = int8_t( ui32W0 >> 16 );
				if ( i8Semis < 0 ) {
					sVoice.ui8VibCents = uint8_t( i8Cents >= 0 ? i8Cents : -i8Cents );
					sVoice.ui8VibSemis = uint8_t( -i8Semis );
					sVoice.ui32VibPhase = sVoice.ui32VibPeriod >> 1;
				}
				else if ( i8Cents >= 0 ) {
					sVoice.ui8VibCents = uint8_t( i8Cents );
					sVoice.ui32VibPhase = 0;
					sVoice.ui8VibSemis = uint8_t( i8Semis );
				}
				else if ( i8Semis == 0 ) {
					sVoice.ui8VibCents = uint8_t( -i8Cents );
					sVoice.ui32VibPhase = ui32T >> 1;
					sVoice.ui8VibSemis = 0;
				}
				else {
					sVoice.ui8VibCents = uint8_t( 100 - i8Cents );
					sVoice.ui32VibPhase = 0;
					sVoice.ui8VibSemis = uint8_t( i8Semis - 1 );
				}
				return false;
			}
			case 0x1D :
			case 0x1E : {
				uint32_t ui32I = (ui32W0 & 0x7F) == 0x1D ? 0 : 1;
				sVoice.ui32Sweep[ui32I] = 0;
				sVoice.ui8SweepCount[ui32I] = sVoice.ui8SweepLeft[ui32I] = uint8_t( ui32W0 >> 8 );
				int32_t i32Hz = int16_t( ui32W0 >> 16 );
				int32_t i32Step = int32_t( MxTrunc( float( std::abs( i32Hz ) ) * 4096.0f / float( m_ui32OutputHz ) ) );
				if ( i32Hz < 0 ) { i32Step = -i32Step; }
				sVoice.ui32SweepStep[ui32I] = uint32_t( i32Step ) << 16;
				_cCmd.ui32W0 = 0;
				return Wait( _ui32Voice, _cCmd );
			}
			case 0x28 : {
				auto aMacro = m_mMacroIds.find( uint16_t( ui32W0 >> 16 ) );
				if ( aMacro != m_mMacroIds.end() ) {
					sVoice.i32TrapMacro = aMacro->second;
					sVoice.ui32TrapCmd = ui32W1 & 0xFFFF;
				}
				return false;
			}
			case 0x29 : {
				sVoice.i32TrapMacro = -1;
				sVoice.ui32TrapCmd = 0;
				return false;
			}
			case 0x30 : {
				int32_t i32Age = int32_t( sVoice.ui32Age >> 15 ) + int16_t( ui32W0 >> 16 );
				if ( i32Age < 0 ) { sVoice.ui32Age = 0; }
				else if ( i32Age > 0xFFFF ) { sVoice.ui32Age = 0x7FFF8000; }
				else { sVoice.ui32Age = uint32_t( i32Age ) << 15; }
				return false;
			}
			case 0x31 : {
				sVoice.ui32Age = (ui32W0 >> 16) << 15;
				return false;
			}
			case 0x33 : {
				sVoice.ui8PwDown = uint8_t( ui32W0 >> 16 );
				sVoice.ui8PwUp = uint8_t( ui32W0 >> 8 );
				return false;
			}
			case 0x34 : {
				sVoice.ui8RevScale = uint8_t( ui32W0 >> 8 );
				sVoice.ui8RevAdd = uint8_t( ui32W0 >> 16 );
				return false;
			}
			case 0x35 : {
				sVoice.ui32Flags |= NS4_MVF_PITCHWHEEL;
				return false;
			}
			case 0x36 : {
				PrioInsert( _ui32Voice, uint8_t( ui32W0 >> 8 ) );
				return false;
			}
			case 0x37 : {
				int32_t i32Prio = std::clamp( int32_t( int16_t( uint16_t( sVoice.ui8Priority + int16_t( ui32W0 >> 16 ) ) ) ), 0, 0xFF );
				PrioInsert( _ui32Voice, uint8_t( i32Prio ) );
				return false;
			}
			case 0x38 : {
				sVoice.ui16AgeSpeed = ui32W1 ? uint16_t( (sVoice.ui32Age >> 8) / ui32W1 ) : 0;
				return false;
			}
			case 0x39 : {
				uint32_t ui32Age = (ui32W0 >> 16) + (((sVoice.ui32Vol >> 16) * (ui32W1 & 0xFFFF)) >> 7);
				sVoice.ui32Age = ui32Age > 60000 ? 0x75300000 : (ui32Age << 15);
				return false;
			}
			case 0x40 : { Select( NS4_ME_VOLUME, 0x00100000 ); return false; }
			case 0x41 : { Select( NS4_ME_PAN, 0x00200000 ); return false; }
			case 0x42 : { Select( NS4_ME_PITCHWHEEL, 0x00400000 ); return false; }
			case 0x43 : { Select( NS4_ME_MODWHEEL, 0x00800000 ); return false; }
			case 0x44 : { Select( NS4_ME_PEDAL, 0x04000000 ); return false; }
			case 0x45 : { Select( NS4_ME_PORTAMENTO, 0x02000000 ); return false; }
			case 0x46 : { Select( NS4_ME_REVERB, 0x01000000 ); return false; }
			case 0x47 : { Select( NS4_ME_SPAN, 0x08000000 ); return false; }
			case 0x48 : { Select( NS4_ME_DOPPLER, 0x10000000 ); return false; }
			case 0x50 : {
				uint32_t ui32I = (ui32W0 >> 8) & 0xFF;
				if ( ui32I < 2 ) {
					if ( sVoice.lLfo[ui32I].ui32Period ) { sVoice.lLfo[ui32I].ui32Phase = 0; }
					sVoice.lLfo[ui32I].ui32Period = (ui32W0 >> 16) << 8;
				}
				return false;
			}
			case 0x65 : {
				uint32_t ui32Var = (ui32W0 >> 16) & 0x1F;
				if ( !((ui32W0 >> 8) & 0xFF) && ui32Var < 16 ) { sVoice.ui16Vars[ui32Var] = uint16_t( ui32W1 & 0xFFFF ); }
				return false;
			}
			default : {
				char szBuffer[64];
				std::snprintf( szBuffer, sizeof( szBuffer ), "SoundMacro command %.2X is not supported.", ui32W0 & 0x7F );
				bool bFound = false;
				for ( size_t I = 0; I < m_vWarnings.size() && !bFound; ++I ) { bFound = m_vWarnings[I] == szBuffer; }
				if ( !bFound && m_vWarnings.size() < 64 ) { m_vWarnings.push_back( szBuffer ); }
				return false;
			}
		}
	}

	/**
	 * Updates the voices for one frame.
	 */
	void CMusyXDriver::VoiceUpdate() {
		for ( uint32_t ui32V = 0; ui32V < m_ui32Voices; ++ui32V ) {
			NS4_MX_VOICE &sVoice = m_vVoices[ui32V];
			NS4_MX_SYNTH &sSynth = m_sSynths[ui32V];
			if ( sVoice.i32Macro != -1 ) {
				RunMacro( ui32V );
			}
			else if ( !sSynth.ui8State ) {
				continue;
			}
			if ( sVoice.ui8Busy ) { continue; }
			for ( uint32_t L = 0; L < 2; ++L ) {
				NS4_MX_LFO &lLfo = sVoice.lLfo[L];
				if ( !lLfo.ui32Period ) { continue; }
				lLfo.ui32Phase += m_ui32Dt;
				uint32_t ui32Div = lLfo.ui32Period >> 8;
				uint32_t ui32Pos = ui32Div ? (((lLfo.ui32Phase % lLfo.ui32Period) << 4) / ui32Div) : 0;
				lLfo.i16Value = int16_t( Sine( ui32Pos & 0xFFFF ) );
			}
			if ( sVoice.ui32Flags & NS4_MVF_VIBRATO ) {
				sVoice.ui32VibPhase += m_ui32Dt;
				uint32_t ui32Div = sVoice.ui32VibPeriod >> 8;
				uint32_t ui32Pos = (ui32Div && sVoice.ui32VibPeriod) ? (((sVoice.ui32VibPhase % sVoice.ui32VibPeriod) << 4) / ui32Div) : 0;
				sVoice.i32VibValue = Sine( ui32Pos & 0xFFFF );
			}
			for ( uint32_t S = 0; S < 2; ++S ) {
				if ( !sVoice.ui8SweepCount[S] ) { continue; }
				if ( --sVoice.ui8SweepLeft[S] == 0 ) {
					sVoice.ui8SweepLeft[S] = sVoice.ui8SweepCount[S];
					sVoice.ui32Sweep[S] = 0;
				}
				else {
					sVoice.ui32Sweep[S] += sVoice.ui32SweepStep[S];
				}
			}
			if ( sVoice.ui8Chan != 0xFF && Evaluate( sVoice, NS4_ME_PEDAL ) > 0x1F80 ) { sVoice.ui32Flags |= NS4_MVF_PEDAL; }
			else { sVoice.ui32Flags &= ~NS4_MVF_PEDAL; }
			if ( !(sVoice.ui32Flags & NS4_MVF_PORTA_OFF) ) {
				if ( sVoice.ui8Chan != 0xFF ) {
					uint8_t ui8Tab = sVoice.ui8Seq == 0xFF ? 1 : 0;
					if ( Evaluate( sVoice, NS4_ME_PORTAMENTO ) <= 0x1F80 ) {
						sVoice.ui32Flags &= ~(NS4_MVF_PORTA_ON | NS4_MVF_SYNTH_WAS_ON);
						m_ui8PortaFlag[ui8Tab][sVoice.ui8Chan&0xF] = 0;
					}
					else if ( !(sVoice.ui32Flags & NS4_MVF_PORTA_ON) ) {
						if ( !(sVoice.ui32Flags & NS4_MVF_PORTA_LEGATO) ) {
							sVoice.ui32PortaTime = (sVoice.ui8PortaMode == 1 && !(sVoice.ui32Flags & NS4_MVF_PORTA_SEEN)) ? 0 : sVoice.ui32PortaLength;
							sVoice.ui32PortaPitch = uint32_t( sVoice.ui8LastNote ) << 16;
						}
						m_ui8PortaFlag[ui8Tab][sVoice.ui8Chan&0xF] = 1;
						sVoice.ui32Flags |= NS4_MVF_PORTA_ON;
					}
				}
				sVoice.ui32Flags |= NS4_MVF_PORTA_SEEN;
			}
			if ( sVoice.ui32Flags & NS4_MVF_SAMPLE_PENDING ) {
				sVoice.ui32Flags = (sVoice.ui32Flags & ~NS4_MVF_SAMPLE_PENDING) | NS4_MVF_SAMPLE_ON;
				SynthStart( ui32V );
			}
			if ( (sVoice.ui32Flags & NS4_MVF_SYNTH_KEYOFF) && !(sVoice.ui32Flags & NS4_MVF_PEDAL) ) {
				sVoice.ui32Flags &= ~(NS4_MVF_SYNTH_KEYOFF | NS4_MVF_SAMPLE_ON);
				sSynth.ui8KeyOn = 0;
			}
			if ( sVoice.ui32Age ) {
				uint32_t ui32Sub = uint32_t( sVoice.ui16AgeSpeed ) * m_ui32Dt;
				sVoice.ui32Age = int32_t( sVoice.ui32Age - ui32Sub ) < 0 ? 0 : sVoice.ui32Age - ui32Sub;
			}
			for ( uint32_t P = 0; P < 2; ++P ) {
				if ( sVoice.ui32Pan[P] == sVoice.ui32PanTarget[P] ) { continue; }
				int32_t i32Cur = int32_t( sVoice.ui32PanTarget[P] - (sVoice.ui32PanTime[P] >> 8) * sVoice.ui32PanRate[P] );
				sVoice.ui32Pan[P] = uint32_t( std::clamp( i32Cur, 0, 0x7F0000 ) );
				sVoice.ui32PanTime[P] -= m_ui32Dt;
				if ( sVoice.ui32PanTime[P] == 0 ) { sVoice.ui32Pan[P] = sVoice.ui32PanTarget[P]; }
			}
			uint32_t ui32Pitch = (uint32_t( sVoice.ui16Note ) << 16) + uint32_t( (int32_t( sVoice.i8Detune ) << 16) / 100 );
			uint32_t ui32Flags = sVoice.ui32Flags;
			bool bSkipWheel = false;
			if ( ui32Flags & (NS4_MVF_PITCHWHEEL | NS4_MVF_SAMPLE_ON) ) {
				if ( sVoice.ui8Chan == 0xFF ) { bSkipWheel = true; }
				else { sVoice.ui16PwCache = uint16_t( Evaluate( sVoice, NS4_ME_PITCHWHEEL ) ); }
			}
			if ( !bSkipWheel && sVoice.ui16PwCache != 0x2000 ) {
				int32_t i32D = int32_t( sVoice.ui16PwCache ) - 0x2000;
				int32_t i32Range = i32D >= 0 ? sVoice.ui8PwUp : sVoice.ui8PwDown;
				ui32Pitch += uint32_t( Mul( i32Range, i32D ) << 3 );
			}
			if ( sVoice.ui32Flags & NS4_MVF_VIBRATO ) {
				int32_t i32Depth = (int32_t( sVoice.ui8VibSemis ) << 8) + ((int32_t( sVoice.ui8VibCents ) << 8) / 100);
				int32_t i32Out;
				if ( (sVoice.ui32Flags & NS4_MVF_VIBRATO_MOD) && sVoice.ui8Chan != 0xFF ) {
					uint32_t ui32Mod = (Evaluate( sVoice, NS4_ME_MODWHEEL ) >> 7) & 0xFFFF;
					i32Out = Mul( sVoice.i32VibValue, int32_t( ui32Mod ) ) >> 7;
				}
				else {
					i32Out = sVoice.i32VibValue;
				}
				ui32Pitch += uint32_t( Mul( i32Depth, i32Out ) >> 4 );
			}
			if ( sVoice.ui32Flags & NS4_MVF_PORTA_ON ) {
				uint32_t ui32Left = (sVoice.ui32PortaLength - sVoice.ui32PortaTime) >> 8;
				if ( int32_t( ui32Left ) > 0 ) {
					uint32_t ui32Cur = sVoice.ui32PortaPitch;
					int32_t i32Step = Mul( int32_t( m_ui32Dt ), int32_t( ui32Pitch - ui32Cur ) >> 8 ) / int32_t( ui32Left );
					uint32_t ui32New = ui32Cur + uint32_t( i32Step );
					sVoice.ui32PortaPitch = ui32New;
					bool bAdvance;
					if ( ui32Cur < ui32Pitch ) { bAdvance = ui32New < ui32Pitch; }
					else if ( ui32Pitch < ui32Cur ) { bAdvance = ui32Pitch < ui32New; }
					else { bAdvance = false; }
					if ( bAdvance ) {
						sVoice.ui32PortaTime += m_ui32Dt;
						ui32Pitch = sVoice.ui32PortaPitch;
					}
					else {
						sVoice.ui32PortaTime = sVoice.ui32PortaLength;
					}
				}
			}
			uint32_t ui32Info = sVoice.ui32SampleInfo;
			uint32_t ui32Semi = (ui32Pitch >> 16) & 0xFF;
			uint32_t ui32Root = ui32Info >> 24;
			float fFreq = float( double( ui32Info & 0xFFFFFF ) );
			if ( ui32Semi > ui32Root ) { fFreq *= MxFloat( g_ui32MxPitchUp[(ui32Semi-ui32Root)&0x7F] ); }
			else if ( ui32Semi < ui32Root ) { fFreq *= MxFloat( g_ui32MxPitchDown[(ui32Root-ui32Semi)&0x7F] ); }
			uint32_t ui32Freq = MxTrunc( fFreq * 4096.0f / float( int32_t( m_ui32OutputHz ) ) );
			uint32_t ui32Frac = ui32Pitch & 0xFFFF;
			uint32_t ui32F = ui32Freq << 16;
			if ( ui32Frac ) {
				uint32_t ui32Base = ui32F >> 16;
				uint32_t ui32Up = MxTrunc( float( int32_t( ui32Base ) ) * MxFloat( 0x3F879C7D ) ) & 0xFFFF;
				ui32F += uint32_t( Mul( int32_t( ui32Up - ui32Base ), int32_t( ui32Frac ) ) );
			}
			uint32_t ui32Out = ui32F + sVoice.ui32Sweep[0] + sVoice.ui32Sweep[1];
			if ( sVoice.ui8Chan != 0xFF ) {
				ui32Out = ((ui32Out >> 16) * Evaluate( sVoice, NS4_ME_DOPPLER )) >> 13;
			}
			else {
				ui32Out >>= 16;
			}
			ui32Out &= 0xFFFF;
			sSynth.ui16Pitch = uint16_t( ui32Out > 0x2000 ? 0x2000 : ui32Out );

			if ( sVoice.ui32Flags & NS4_MVF_VOL_RAMP ) {
				int32_t i32Vol = int32_t( sVoice.ui32VolTarget - Mul( int32_t( uint32_t( sVoice.i32VolTime ) >> 8 ), sVoice.i32VolRate ) );
				sVoice.ui32Vol = uint32_t( std::clamp( i32Vol, 0, 0x7F0000 ) );
				sVoice.i32VolTime -= int32_t( m_ui32Dt );
				if ( sVoice.i32VolTime <= 0 ) {
					sVoice.ui32Flags &= ~NS4_MVF_VOL_RAMP;
					sVoice.ui32Vol = sVoice.ui32VolTarget;
				}
			}
			int32_t i32Vol = int32_t( sVoice.ui32Vol );
			uint32_t ui32G = sVoice.ui8Group & 0x1F;
			i32Vol = Mul( i32Vol >> 7, m_i16GroupFade[ui32G] );
			i32Vol = Mul( i32Vol >> 7, m_i16GroupVol[ui32G] );
			i32Vol = Mul( i32Vol >> 7, m_i16GroupVol[sVoice.ui8Sfx ? 27 : 26] );
			if ( sVoice.ui8Slot != 0xFF ) { i32Vol = Mul( i32Vol >> 7, m_ui8SlotVol[sVoice.ui8Slot < 38 ? sVoice.ui8Slot : 37] ); }
			int32_t i32Pan = int32_t( sVoice.ui32Pan[0] ), i32Span = int32_t( sVoice.ui32Pan[1] ), i32Rev = 0;
			if ( sVoice.ui8Chan != 0xFF ) {
				i32Vol = Mul( i32Vol >> 7, int32_t( (Evaluate( sVoice, NS4_ME_VOLUME ) >> 7) & 0xFFFF ) );
				if ( i32Pan != 0x800000 ) {
					i32Pan += (int32_t( (Evaluate( sVoice, NS4_ME_PAN ) >> 7) & 0xFFFF ) - 0x40) << 16;
					i32Pan = std::clamp( i32Pan, 0, 0x7F0000 );
				}
				i32Span += int32_t( Evaluate( sVoice, NS4_ME_SPAN ) << 9 );
				if ( i32Span > 0x7F0000 ) { i32Span = 0x7F0000; }
				i32Rev = Mul( int32_t( (Evaluate( sVoice, NS4_ME_REVERB ) >> 7) & 0xFFFF ), i32Vol ) >> 7;
				if ( i32Rev > 0x7F0000 ) { i32Rev = 0x7F0000; }
				i32Rev = Mul( i32Rev >> 7, sVoice.ui8RevScale );
				if ( i32Rev > 0x7F0000 ) { i32Rev = 0x7F0000; }
				i32Rev += int32_t( sVoice.ui8RevAdd ) << 16;
				if ( i32Rev > 0x7F0000 ) { i32Rev = 0x7F0000; }
			}
			uint32_t ui32VolC = uint32_t( i32Vol ) > 0x7F0000 ? 0x7F0000 : uint32_t( i32Vol );
			float fVol = VolTable( ui32VolC );
			uint32_t ui32SpanC = uint32_t( i32Span );
			float fRear = fVol * PanTable( ui32SpanC ) * MxFloat( 0x3F3538EF ) * 32767.0f;
			uint32_t ui32FrontSpan = 0x800000 - ui32SpanC;
			if ( ui32FrontSpan > 0x7FFFFF ) { ui32FrontSpan = 0x7F0000; }
			float fFront = fVol * PanTable( ui32FrontSpan );
			float fL, fR;
			if ( uint32_t( i32Pan ) == 0x800000 ) {
				fL = fFront * MxFloat( 0x3F3538EF ) * 32767.0f;
				fR = fFront * -MxFloat( 0x3F3538EF ) * 32767.0f;
			}
			else {
				fL = fFront * PanTable( uint32_t( i32Pan ) ) * 32767.0f;
				uint32_t ui32PanR = 0x800000 - uint32_t( i32Pan );
				if ( ui32PanR > 0x7FFFFF ) { ui32PanR = 0x7F0000; }
				fR = fFront * PanTable( ui32PanR ) * 32767.0f;
			}
			uint32_t ui32RevC = uint32_t( i32Rev ) > 0x7F0000 ? 0x7F0000 : uint32_t( i32Rev );
			float fRev = VolTable( ui32RevC ) * MxFloat( 0x3F3538EF ) * 32767.0f;
			sSynth.i16Level[0] = int16_t( int32_t( fL ) );
			sSynth.i16Level[1] = int16_t( int32_t( fR ) );
			sSynth.i16Level[2] = int16_t( int32_t( fRear ) );
			sSynth.i16Level[3] = int16_t( int32_t( fRev ) );
		}
	}

	/**
	 * Starts a sample on a hardware voice (STARTSAMPLE).
	 *
	 * \param _ui32Voice The voice.
	 * \param _ui32Sample The sample's index.
	 * \param _ui32Offset The start offset.
	 * \param _bDefaultAdsr If true, the default envelope is used.
	 */
	void CMusyXDriver::SynthSetSample( uint32_t _ui32Voice, uint32_t _ui32Sample, uint32_t _ui32Offset, bool _bDefaultAdsr ) {
		NS4_MX_SYNTH &sSynth = m_sSynths[_ui32Voice];
		sSynth.ui8State = 0;
		sSynth.ui16Pitch = 0x1000;
		sSynth.ui8KeyOn = 1;
		std::memset( sSynth.i16Out, 0, sizeof( sSynth.i16Out ) );
		std::memset( sSynth.i16Level, 0, sizeof( sSynth.i16Level ) );
		if ( _bDefaultAdsr ) {
			sSynth.ui16Attack = 0;
			sSynth.ui16Decay = 0;
			sSynth.fSustain = 1.0f;
			sSynth.ui16Release = 20;
		}
		sSynth.i32Sample = int32_t( _ui32Sample );
		sSynth.ui32Offset = _ui32Offset;
		sSynth.dPos = double( _ui32Offset );
	}

	/**
	 * Starts a hardware voice's envelope.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::SynthStart( uint32_t _ui32Voice ) {
		NS4_MX_SYNTH &sSynth = m_sSynths[_ui32Voice];
		sSynth.ui8EnvStage = 0;
		sSynth.ui32EnvTime = 0;
		sSynth.fEnvStart = 0.0f;
		sSynth.fEnv = 0.0f;
		sSynth.ui16EnvLength = sSynth.ui16Attack;
		sSynth.fEnvTarget = 1.0f;
		sSynth.ui8State = 1;
	}

	/**
	 * Starts a hardware voice's release.
	 *
	 * \param _ui32Voice The voice.
	 */
	void CMusyXDriver::SynthRelease( uint32_t _ui32Voice ) {
		NS4_MX_SYNTH &sSynth = m_sSynths[_ui32Voice];
		sSynth.fEnvStart = sSynth.fEnv;
		sSynth.ui16EnvLength = sSynth.ui16Release;
		sSynth.ui8EnvStage = 3;
		sSynth.fEnvTarget = 0.0f;
		sSynth.ui32EnvTime = 0;
	}

	/**
	 * Renders one sub-frame of the hardware voices.
	 */
	void CMusyXDriver::SynthSubFrame() {
		uint32_t ui32Step = ((NS4_MX_SUBFRAME * 32000) / m_ui32OutputHz) << 11;
		for ( uint32_t ui32V = 0; ui32V < m_ui32Voices; ++ui32V ) {
			NS4_MX_SYNTH &sSynth = m_sSynths[ui32V];
			if ( !sSynth.ui8State ) { continue; }
			uint8_t ui8Next = 2;
			const NS4_MX_SAMPLE * psSample = (sSynth.i32Sample >= 0 && size_t( sSynth.i32Sample ) < m_vSamples.size()) ? &m_vSamples[sSynth.i32Sample] : nullptr;
			uint32_t ui32Need = ((uint32_t( sSynth.ui16Pitch ) * NS4_MX_SUBFRAME + 0xFFF) >> 12) + 6;
			uint32_t ui32Pos = uint32_t( sSynth.dPos );
			bool bLoops = psSample && psSample->ui32LoopLength && (sSynth.ui8KeyOn || !psSample->ui32Tail) && !(ui32Pos > psSample->ui32LoopStart + psSample->ui32LoopLength);
			if ( !psSample ) {
				ui8Next = 0;
			}
			else if ( !bLoops && ui32Pos + ui32Need >= psSample->ui32Samples ) {
				ui8Next = 0;
			}
			bool bCompute = true;
			if ( !sSynth.ui8KeyOn && sSynth.ui8EnvStage != 3 ) {
				sSynth.fEnvStart = sSynth.fEnv;
				sSynth.fEnvTarget = 0.0f;
				sSynth.ui32EnvTime = 0;
				sSynth.ui8EnvStage = 3;
				sSynth.ui16EnvLength = sSynth.ui16Release;
			}
			else if ( (sSynth.ui32EnvTime >> 16) >= sSynth.ui16EnvLength ) {
				switch ( sSynth.ui8EnvStage ) {
					case 0 : {
						sSynth.ui8EnvStage = 1;
						sSynth.ui32EnvTime = 0;
						sSynth.fEnvStart = 1.0f;
						sSynth.fEnvTarget = sSynth.fSustain;
						sSynth.ui16EnvLength = sSynth.ui16Decay;
						break;
					}
					case 1 : {
						sSynth.ui8EnvStage = 2;
						sSynth.fEnvStart = sSynth.fEnvTarget = sSynth.fEnv = sSynth.fSustain;
						bCompute = false;
						break;
					}
					case 3 : {
						ui8Next = 0;
						sSynth.fEnv = 0.0f;
						bCompute = false;
						break;
					}
					default : {}
				}
			}
			if ( bCompute ) {
				float fFrac = sSynth.ui16EnvLength ? float( float( double( sSynth.ui32EnvTime ) ) / (float( sSynth.ui16EnvLength ) * 65536.0f) ) : 1.0f;
				sSynth.fEnv = (sSynth.fEnvTarget - sSynth.fEnvStart) * fFrac + sSynth.fEnvStart;
				sSynth.ui32EnvTime += ui32Step;
			}
			for ( uint32_t I = 0; I < 4; ++I ) {
				sSynth.i16Out[I] = int16_t( int32_t( float( sSynth.i16Level[I] ) * sSynth.fEnv ) );
			}
			if ( psSample ) {
				sSynth.dPos += double( sSynth.ui16Pitch ) * double( NS4_MX_SUBFRAME ) / 4096.0;
				if ( bLoops ) {
					double dEnd = double( psSample->ui32LoopStart ) + double( psSample->ui32LoopLength );
					if ( sSynth.dPos >= dEnd ) {
						sSynth.dPos = double( psSample->ui32LoopStart ) + std::fmod( sSynth.dPos - double( psSample->ui32LoopStart ), double( psSample->ui32LoopLength ) );
					}
				}
			}
			sSynth.ui8Immediate = sSynth.ui8State == 1 ? 1 : 0;
			sSynth.ui8State = ui8Next;
		}
	}

	/**
	 * Plays the loaded song.
	 *
	 * When _bStopAtLoops is true, recording stops at the end of the song's first loop (the first time a track's region list jumps
	 *	back), whose start and end are marked with NS4_DVC_LOOP_START and NS4_DVC_LOOP_END on every voice, or once the song has ended
	 *	and every voice is silent.  When it is false, the song is played (and keeps looping) for exactly _ui64MaxTicks sub-frames and
	 *	no loop markers are added.
	 *
	 * \param _ui32Bank The sound bank (passed on in NS4_DVC_START).
	 * \param _ui64MaxTicks The maximum number of sub-frames to run.
	 * \param _bStopAtLoops If true, recording stops at the song's first loop.
	 * \param _vTracks Receives the result of each hardware voice.
	 * \return Returns false if no song or project is loaded or the song has no setup in the project.
	 */
	bool CMusyXDriver::Play( uint32_t _ui32Bank, uint64_t _ui64MaxTicks, bool _bStopAtLoops, std::vector<NS4_DRIVER_TRACK> &_vTracks ) {
		_vTracks.clear();
		if ( !m_bProject || m_vSong.size() < 0x18 ) { return false; }
		Reset();
		if ( !StartSong() ) { return false; }
		_vTracks.resize( m_ui32Voices );
		std::vector<NS4_MX_RECORD> vRecords( m_ui32Voices );
		for ( uint32_t I = 0; I < m_ui32Voices; ++I ) {
			_vTracks[I].ui32Offset = I;
			_vTracks[I].bLoops = false;
			_vTracks[I].bEnded = false;
			std::memset( &vRecords[I], 0, sizeof( vRecords[I] ) );
		}
		auto AddEvent = [&]( uint32_t _ui32Voice, uint64_t _ui64Tick, NS4_DRIVER_VOICE_CMDS _dvcCmd, uint32_t _ui32Parm0, uint32_t _ui32Parm1, float _fRatio ) {
			NS4_DRIVER_VOICE_EVENT dveEvent;
			dveEvent.ui64Tick = _ui64Tick;
			dveEvent.dvcCmd = _dvcCmd;
			dveEvent.ui32Parm0 = _ui32Parm0;
			dveEvent.ui32Parm1 = _ui32Parm1;
			dveEvent.fRatio = _fRatio;
			_vTracks[_ui32Voice].vEvents.push_back( dveEvent );
		};
		const uint32_t ui32SubFrames = m_ui32FrameSamples / NS4_MX_SUBFRAME;
		const uint32_t ui32LoopTick = SongU32( 0x14 );
		uint64_t ui64SongTime = 0;
		uint64_t ui64LoopStartTick = ~0ULL;
		uint64_t ui64SilentSince = ~0ULL;
		const uint64_t ui64MaxTail = uint64_t( 60.0 * m_ui32OutputHz / NS4_MX_SUBFRAME );
		uint64_t ui64Tick = 0;
		bool bDone = false;
		while ( ui64Tick < _ui64MaxTicks && !bDone ) {
			if ( (ui64Tick % ui32SubFrames) == 0 ) {
				m_bLoopedThisFrame = false;
				bool bWasActive = m_sSeq.bActive;
				if ( bWasActive && ui64LoopStartTick == ~0ULL && (ui64SongTime >> 16) + m_sSeq.ui32TickHalf >= ui32LoopTick ) { ui64LoopStartTick = ui64Tick; }
				SeqUpdate();
				if ( bWasActive ) { ui64SongTime += (uint64_t( m_sSeq.ui32TickInt ) << 16) + m_sSeq.ui32TickFrac; }
				VoiceUpdate();
				if ( m_bLoopedThisFrame && !m_bLooped ) {
					m_bLooped = true;
					if ( _bStopAtLoops ) {
						uint64_t ui64Start = ui64LoopStartTick == ~0ULL ? 0 : ui64LoopStartTick;
						for ( uint32_t V = 0; V < m_ui32Voices; ++V ) {
							std::vector<NS4_DRIVER_VOICE_EVENT> &vEvents = _vTracks[V].vEvents;
							NS4_DRIVER_VOICE_EVENT dveEvent = { ui64Start, NS4_DVC_LOOP_START, 0, 0, 0.0f };
							size_t stPos = 0;
							while ( stPos < vEvents.size() && vEvents[stPos].ui64Tick < ui64Start ) { ++stPos; }
							vEvents.insert( vEvents.begin() + stPos, dveEvent );
							AddEvent( V, ui64Tick, NS4_DVC_LOOP_END, 0, 0, 0.0f );
							_vTracks[V].bLoops = true;
						}
						break;
					}
				}
			}
			for ( uint32_t V = 0; V < m_ui32Voices; ++V ) {
				NS4_MX_SYNTH &sSynth = m_sSynths[V];
				NS4_MX_RECORD &rRec = vRecords[V];
				if ( rRec.ui8State && !sSynth.ui8State ) {
					AddEvent( V, ui64Tick, NS4_DVC_STOP, 0, 0, 0.0f );
					rRec.ui8State = 0;
				}
			}
			SynthSubFrame();
			bool bAnySound = false;
			for ( uint32_t V = 0; V < m_ui32Voices; ++V ) {
				NS4_MX_SYNTH &sSynth = m_sSynths[V];
				NS4_MX_RECORD &rRec = vRecords[V];
				if ( sSynth.ui8Immediate ) {
					const NS4_MX_VOICE &sVoice = m_vVoices[V];
					AddEvent( V, ui64Tick, NS4_DVC_START, (_ui32Bank << 16) | uint32_t( sSynth.i32Sample & 0xFFFF ),
						(uint32_t( sVoice.ui16Note & 0x7F ) << 8) | sVoice.ui8InitVel, float( sSynth.ui32Offset ) );
					AddEvent( V, ui64Tick, NS4_DVC_PITCH, sSynth.ui16Pitch, 0, float( sSynth.ui16Pitch ) / 4096.0f );
					AddEvent( V, ui64Tick, NS4_DVC_MX_LEVELS, uint32_t( uint16_t( sSynth.i16Out[0] ) ) | (uint32_t( uint16_t( sSynth.i16Out[1] ) ) << 16),
						uint32_t( uint16_t( sSynth.i16Out[2] ) ) | (uint32_t( uint16_t( sSynth.i16Out[3] ) ) << 16), 0.0f );
					rRec.ui16Pitch = sSynth.ui16Pitch;
					std::memcpy( rRec.i16Out, sSynth.i16Out, sizeof( rRec.i16Out ) );
					rRec.ui8KeyOn = 1;
					rRec.ui8State = 1;
					sSynth.ui8Immediate = 0;
				}
				else if ( rRec.ui8State ) {
					if ( rRec.ui8KeyOn && !sSynth.ui8KeyOn ) {
						AddEvent( V, ui64Tick, NS4_DVC_MX_RELEASE, 0, 0, 0.0f );
						rRec.ui8KeyOn = 0;
					}
					if ( rRec.ui16Pitch != sSynth.ui16Pitch ) {
						AddEvent( V, ui64Tick, NS4_DVC_PITCH, sSynth.ui16Pitch, 0, float( sSynth.ui16Pitch ) / 4096.0f );
						rRec.ui16Pitch = sSynth.ui16Pitch;
					}
					if ( std::memcmp( rRec.i16Out, sSynth.i16Out, sizeof( rRec.i16Out ) ) != 0 ) {
						AddEvent( V, ui64Tick, NS4_DVC_MX_LEVELS, uint32_t( uint16_t( sSynth.i16Out[0] ) ) | (uint32_t( uint16_t( sSynth.i16Out[1] ) ) << 16),
							uint32_t( uint16_t( sSynth.i16Out[2] ) ) | (uint32_t( uint16_t( sSynth.i16Out[3] ) ) << 16), 1.0f );
						std::memcpy( rRec.i16Out, sSynth.i16Out, sizeof( rRec.i16Out ) );
					}
				}
				if ( rRec.ui8State && !sSynth.ui8State ) {
					AddEvent( V, ui64Tick + 1, NS4_DVC_STOP, 0, 0, 0.0f );
					rRec.ui8State = 0;
				}
				if ( sSynth.ui8State ) { bAnySound = true; }
			}
			++ui64Tick;
			if ( _bStopAtLoops && !m_sSeq.bActive ) {
				if ( !bAnySound ) {
					bDone = true;
				}
				else {
					if ( ui64SilentSince == ~0ULL ) { ui64SilentSince = ui64Tick; }
					if ( ui64Tick - ui64SilentSince >= ui64MaxTail ) { bDone = true; }
				}
				if ( bDone ) {
					for ( uint32_t V = 0; V < m_ui32Voices; ++V ) { _vTracks[V].bEnded = true; }
				}
			}
		}
		return true;
	}

}	// namespace ns4
