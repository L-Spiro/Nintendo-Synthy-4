#include "NS4DcmDriver.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstring>


namespace ns4 {

	CDcmDriver::CDcmDriver() :
		m_dSynthHz( 44100.0 ),
		m_ui16MasterVolume( 0x7FFF ),
		m_ui8Channels( 0 ),
		m_bLoop( true ) {
	}


	// == Functions.
	/**
	 * Determines if a file is a DCM module.
	 *
	 * \param _vData The contents of the file.
	 * \return Returns true if the file starts with "DCM1".
	 */
	bool CDcmDriver::IsDcm( const std::vector<uint8_t> &_vData ) {
		return _vData.size() >= 14 && std::memcmp( _vData.data(), "DCM1", 4 ) == 0;
	}

	/**
	 * Loads a DCM module (as SubDrag exports it: the header, the instruments, the decompressed song data, and the decompressed samples of the
	 *	instruments in order).
	 *
	 * \param _vData The contents of the file.
	 * \return Returns true if the module was loaded.
	 */
	bool CDcmDriver::Load( const std::vector<uint8_t> &_vData ) {
		m_vStream.clear();
		m_vInstruments.clear();
		m_vMemory.clear();
		m_mSamples.clear();
		m_vWarnings.clear();
		m_ui8Channels = 0;
		if ( !IsDcm( _vData ) ) {
			m_vWarnings.push_back( "The file is not a DCM module." );
			return false;
		}
		auto Read32 = [&]( size_t _stOffset ) {
			return uint32_t( _vData[_stOffset] ) | (uint32_t( _vData[_stOffset+1] ) << 8) | (uint32_t( _vData[_stOffset+2] ) << 16) | (uint32_t( _vData[_stOffset+3] ) << 24);
		};
		uint8_t ui8Channels = _vData[4];
		size_t stInstruments = _vData[5];
		size_t stStreamLen = Read32( 6 );
		size_t stStream = 14 + stInstruments * 16;
		if ( !ui8Channels || stStream > _vData.size() || stStreamLen > _vData.size() - stStream ) {
			m_vWarnings.push_back( "The header of the DCM module is invalid." );
			return false;
		}
		for ( size_t I = 0; I < stInstruments; ++I ) {
			size_t stOffset = 14 + I * 16;
			NS4_DCM_INSTRUMENT diInst = {};
			diInst.ui32Length = Read32( stOffset + 0 );
			diInst.ui32LoopStart = Read32( stOffset + 4 );
			diInst.ui32LoopEnd = Read32( stOffset + 8 );
			diInst.ui16Flags = uint16_t( _vData[stOffset+12] | (_vData[stOffset+13] << 8) );
			diInst.ui16SampleId = uint16_t( _vData[stOffset+14] | (_vData[stOffset+15] << 8) );
			m_vInstruments.push_back( diInst );
		}
		m_vStream.assign( _vData.begin() + stStream, _vData.begin() + stStream + stStreamLen );
		if ( !ValidateStream( m_vStream, ui8Channels ) ) {
			m_vWarnings.push_back( "The song data does not end where the header says it does (it may still be compressed)." );
			m_vStream.clear();
			m_vInstruments.clear();
			return false;
		}
		m_ui8Channels = ui8Channels;
		size_t stSamples = stStream + stStreamLen;
		if ( !LoadSamples( _vData.data() + stSamples, _vData.size() - stSamples ) ) {
			m_vWarnings.push_back( "Some of the samples are missing from the DCM module." );
		}
		return true;
	}

	/**
	 * Plays the loaded module.
	 *
	 * When _bStopAtLoops is true and the module loops, the loop start is marked at the first tick and the loop end on the tick on which the song
	 *	starts over, and playing stops there.  This is used to find the song's structure.  When it is false, the song is played (and keeps looping)
	 *	for _ui64MaxTicks ticks, and no loop markers are added.  This is used for rendering.  Songs that do not loop end on the tick after their
	 *	last row, where their voices are stopped (as when the game sends the player its stop message).
	 *
	 * \param _ui64MaxTicks The maximum number of ticks (units of NS4_DCM_SAMPLES_PER_TICK samples) to play.
	 * \param _bStopAtLoops If true, playing stops when the song starts over.
	 * \param _vTracks Receives the result of each channel.
	 * \return Returns false if nothing is loaded.
	 */
	bool CDcmDriver::Play( uint64_t _ui64MaxTicks, bool _bStopAtLoops, std::vector<NS4_DRIVER_TRACK> &_vTracks ) {
		_vTracks.clear();
		if ( !m_ui8Channels || !m_vStream.size() ) { return false; }
		_vTracks.resize( m_ui8Channels );
		for ( size_t I = 0; I < _vTracks.size(); ++I ) {
			_vTracks[I].ui32Offset = uint32_t( I );
			_vTracks[I].bLoops = false;
			_vTracks[I].bEnded = false;
		}

		std::vector<NS4_DCM_CHANNEL> vChannels( m_ui8Channels );
		for ( size_t I = 0; I < vChannels.size(); ++I ) {
			vChannels[I].fPitch = 1.0f;
			vChannels[I].ui32Frequency = 0;
			vChannels[I].i16Volume = 0;
			vChannels[I].ui8RawVolume = 0;
			vChannels[I].ui8Pan = 0x40;
			vChannels[I].ui8Instrument = 0;
			vChannels[I].bPlaying = false;
		}
		std::vector<uint8_t> vInstOffsets( m_vInstruments.size(), 0 );
		const uint32_t ui32StopRampUs = uint32_t( std::ceil( double( NS4_DCM_STOP_RAMP ) * 1000000.0 / m_dSynthHz ) );

		auto Add = [&]( size_t _stChannel, uint64_t _ui64Tick, NS4_DRIVER_VOICE_CMDS _dvcCmd, uint32_t _ui32Parm0, uint32_t _ui32Parm1, float _fRatio ) {
			NS4_DRIVER_VOICE_EVENT dveEvent;
			dveEvent.ui64Tick = _ui64Tick;
			dveEvent.dvcCmd = _dvcCmd;
			dveEvent.ui32Parm0 = _ui32Parm0;
			dveEvent.ui32Parm1 = _ui32Parm1;
			dveEvent.fRatio = _fRatio;
			_vTracks[_stChannel].vEvents.push_back( dveEvent );
		};
		auto NoteOf = [&]( const NS4_DCM_CHANNEL &_dcChannel ) -> uint32_t {
			if ( !_dcChannel.ui32Frequency ) { return 60; }
			double dNote = 69.0 + 12.0 * std::log2( double( _dcChannel.ui32Frequency ) / 440.0 );
			return uint32_t( std::clamp( std::round( dNote ), 0.0, 127.0 ) );
		};

		if ( _bStopAtLoops && m_bLoop ) {
			for ( size_t I = 0; I < _vTracks.size(); ++I ) {
				Add( I, NS4_DCM_VOICE_OFFSET / NS4_DCM_SAMPLES_PER_TICK, NS4_DVC_LOOP_START, 0, 0, 0.0f );
			}
		}

		uint64_t ui64Samples = 0;
		uint32_t ui32TickUs = NS4_DCM_DEFAULT_TICK_US;
		size_t stPos = 0;
		uint32_t ui32Skip = 0;
		auto Byte = [&]() -> uint8_t {
			return stPos < m_vStream.size() ? m_vStream[stPos++] : 0;
		};
		auto NextTick = [&]() {
			ui64Samples += std::max<uint32_t>( TimeToSamples( ui32TickUs ), 1 );
		};
		while ( true ) {
			uint64_t ui64Param = ui64Samples & ~uint64_t( NS4_DCM_SAMPLES_PER_TICK - 1 );
			uint64_t ui64Tick = ui64Param / NS4_DCM_SAMPLES_PER_TICK;
			uint64_t ui64VoiceTick = (ui64Param + NS4_DCM_VOICE_OFFSET) / NS4_DCM_SAMPLES_PER_TICK;
			if ( ui64VoiceTick >= _ui64MaxTicks ) { break; }

			if ( stPos >= m_vStream.size() ) {
				for ( size_t C = 0; C < vChannels.size(); ++C ) {
					if ( vChannels[C].bPlaying ) {
						vChannels[C].bPlaying = false;
						Add( C, ui64VoiceTick, NS4_DVC_STOP, 0, 0, 0.0f );
					}
				}
				if ( !m_bLoop ) {
					for ( size_t I = 0; I < _vTracks.size(); ++I ) {
						_vTracks[I].bEnded = true;
					}
					break;
				}
				stPos = 0;
				ui32Skip = 0;
				NextTick();
				if ( _bStopAtLoops ) {
					uint64_t ui64End = ((ui64Samples & ~uint64_t( NS4_DCM_SAMPLES_PER_TICK - 1 )) + NS4_DCM_VOICE_OFFSET) / NS4_DCM_SAMPLES_PER_TICK;
					for ( size_t I = 0; I < _vTracks.size(); ++I ) {
						Add( I, ui64End, NS4_DVC_LOOP_END, 0, 0, 0.0f );
						_vTracks[I].bLoops = true;
					}
					break;
				}
				continue;
			}

			for ( size_t C = 0; C < vChannels.size() && stPos < m_vStream.size(); ++C ) {
				if ( ui32Skip ) {
					--ui32Skip;
					continue;
				}
				uint8_t ui8Flags = Byte();
				if ( ui8Flags & NS4_DRF_SKIP ) {
					ui32Skip = ui8Flags & 0x7F;
					continue;
				}
				NS4_DCM_CHANNEL & dcChannel = vChannels[C];
				auto StopVoice = [&]() {
					Add( C, ui64Tick, NS4_DVC_VOLUME, 0, ui32StopRampUs, 0.0f );
					Add( C, ui64VoiceTick, NS4_DVC_STOP, 0, 0, 0.0f );
				};
				if ( ui8Flags & NS4_DRF_FREQUENCY ) {
					uint32_t ui32Val = Byte();
					ui32Val |= uint32_t( Byte() ) << 8;
					static const uint32_t ui32Bases[4] = { 0x0000, 0x4000, 0xC000, 0x1C000 };
					uint32_t ui32Shift = ui32Val >> 14;
					dcChannel.ui32Frequency = (ui32Bases[ui32Shift] + ((ui32Val & 0x3FFF) << ui32Shift)) & 0xFFFF;
					dcChannel.fPitch = Pitch( dcChannel.ui32Frequency );
				}
				if ( ui8Flags & NS4_DRF_VOLUME ) {
					uint8_t ui8Raw = Byte();
					dcChannel.ui8RawVolume = ui8Raw ? ui8Raw : 1;
					dcChannel.i16Volume = Volume( dcChannel.ui8RawVolume );
				}
				if ( ui8Flags & NS4_DRF_PAN ) {
					dcChannel.ui8Pan = uint8_t( Byte() >> 1 );
				}
				if ( ui8Flags & NS4_DRF_INSTRUMENT ) {
					dcChannel.ui8Instrument = Byte();
					if ( dcChannel.bPlaying ) { StopVoice(); }
				}
				if ( ui8Flags & NS4_DRF_OFFSET ) {
					uint8_t ui8Offset = Byte();
					if ( dcChannel.ui8Instrument < vInstOffsets.size() ) { vInstOffsets[dcChannel.ui8Instrument] = ui8Offset; }
					if ( dcChannel.bPlaying ) { StopVoice(); }
				}
				uint32_t ui32RampUs = (ui8Flags & NS4_DRF_OFFSET) ? 100 : 1;
				if ( ui8Flags & NS4_DRF_START ) {
					if ( dcChannel.bPlaying ) { StopVoice(); }
					uint32_t ui32Offset = dcChannel.ui8Instrument < vInstOffsets.size() ? vInstOffsets[dcChannel.ui8Instrument] : 0;
					Add( C, ui64VoiceTick, NS4_DVC_VOLUME, uint32_t( std::max<int16_t>( dcChannel.i16Volume, 0 ) ), ui32RampUs, 0.0f );
					Add( C, ui64VoiceTick, NS4_DVC_PAN, dcChannel.ui8Pan, 0, 0.0f );
					Add( C, ui64VoiceTick, NS4_DVC_PITCH, 0, 0, dcChannel.fPitch );
					Add( C, ui64VoiceTick, NS4_DVC_START, (ui32Offset << 16) | dcChannel.ui8Instrument,
						(NoteOf( dcChannel ) << 8) | std::max<uint32_t>( dcChannel.ui8RawVolume >> 1, 1 ), 0.0f );
					dcChannel.bPlaying = true;
				}
				else if ( dcChannel.bPlaying ) {
					if ( ui8Flags & NS4_DRF_FREQUENCY ) {
						Add( C, ui64VoiceTick, NS4_DVC_PITCH, 0, 0, dcChannel.fPitch );
					}
					if ( ui8Flags & NS4_DRF_VOLUME ) {
						Add( C, ui64VoiceTick, NS4_DVC_VOLUME, uint32_t( std::max<int16_t>( dcChannel.i16Volume, 0 ) ), ui32RampUs, 0.0f );
					}
					if ( ui8Flags & NS4_DRF_PAN ) {
						Add( C, ui64VoiceTick, NS4_DVC_PAN, dcChannel.ui8Pan, 0, 0.0f );
					}
				}
				if ( ui8Flags & NS4_DRF_EXTRA ) {
					uint8_t ui8Extra = Byte();
					if ( ui8Extra & NS4_DEF_TEMPO ) {
						uint32_t ui32Bpm = Byte();
						if ( ui32Bpm ) { ui32TickUs = 125000000 / (ui32Bpm * 50); }
					}
					if ( ui8Extra & NS4_DEF_SKIP_BYTE ) { Byte(); }
				}
			}
			NextTick();
		}

		for ( size_t I = 0; I < _vTracks.size(); ++I ) {
			std::stable_sort( _vTracks[I].vEvents.begin(), _vTracks[I].vEvents.end(), []( const NS4_DRIVER_VOICE_EVENT &_dveLeft, const NS4_DRIVER_VOICE_EVENT &_dveRight ) {
				return _dveLeft.ui64Tick < _dveRight.ui64Tick;
			} );
		}
		return true;
	}

	/**
	 * Gets the wave that a voice plays when it is started with the given sound (the ui32Parm0 of NS4_DVC_START: the instrument in the low 16
	 *	bits and the instrument's sample offset in bits 16-23).  The wave holds the samples the voice reads from the game's memory: from the
	 *	offset to the loop end (looping waves) or to the end of the wave table (other waves).
	 *
	 * \param _ui32Sound The sound.
	 * \return Returns the wave, or nullptr if the instrument does not exist.
	 */
	const CSoundBank::NS4_SAMPLE * CDcmDriver::Sample( uint32_t _ui32Sound ) const {
		auto aFound = m_mSamples.find( _ui32Sound );
		if ( aFound != m_mSamples.end() ) { return &aFound->second; }
		uint32_t ui32Inst = _ui32Sound & 0xFFFF;
		if ( ui32Inst >= m_vInstruments.size() ) { return nullptr; }
		const NS4_DCM_INSTRUMENT & diInst = m_vInstruments[ui32Inst];
		uint32_t ui32OffsetIdx = (_ui32Sound >> 16) & 0xFF;
		uint32_t ui32Offset = ui32OffsetIdx * 256;
		uint32_t ui32Addr = diInst.ui32Base + ui32Offset;
		uint32_t ui32Hz = uint32_t( std::round( m_dSynthHz ) );

		CSoundBank::NS4_SAMPLE sSample = CSoundBank::NS4_SAMPLE::Default();
		sSample.ui32SamplingRate = ui32Hz;
		sSample.ui32Inst = ui32Inst;
		sSample.ui32Samp = ui32OffsetIdx;
		char szBuffer[64];
		std::snprintf( szBuffer, sizeof( szBuffer ), "DCM I%.2X O%.2X", ui32Inst, ui32OffsetIdx );
		sSample.sSampleName = szBuffer;

		bool bLoop = diInst.b16Bit && diInst.ui32LoopEnd > diInst.ui32LoopStart;
		lwtrack tSamples;
		if ( diInst.b16Bit ) {
			uint32_t ui32Count = bLoop ? diInst.ui32LoopEnd : (diInst.ui32WaveLength > ui32Offset ? (diInst.ui32WaveLength - ui32Offset) / 2 : 0);
			tSamples.resize( ui32Count );
			for ( uint32_t I = 0; I < ui32Count; ++I ) {
				tSamples[I] = lwsample( Read16( ui32Addr + I * 2 ) ) / 32768.0;
			}
		}
		else {
			uint32_t ui32Count = diInst.ui32WaveLength > ui32Offset ? diInst.ui32WaveLength - ui32Offset : 0;
			tSamples.resize( ui32Count );
			for ( uint32_t I = 0; I < ui32Count; ++I ) {
				tSamples[I] = lwsample( int32_t( int8_t( Read8( ui32Addr + I ) ) ) * 256 ) / 32768.0;
			}
		}
		bool bHasSamples = tSamples.size() != 0;
		sSample.sSample.TakeSamples( std::move( tSamples ) );
		sSample.sSample.SetHz( ui32Hz );
		if ( bLoop ) {
			sSample.sSample.SetLoopPoints( diInst.ui32LoopStart, diInst.ui32LoopEnd, 0 );
			sSample.sSample.SetLoopCount( UINT32_MAX );
			sSample.sSample.SetLoopType( CWavLib::NS4_LT_NORMAL );
		}
		else {
			sSample.sSample.SetLoopPoints( 0, 0, 0 );
			sSample.sSample.SetLoopCount( 0 );
			sSample.sSample.DisableLoop();
		}
		if ( bHasSamples && CSoundBank::m_ui32OverSample > 1 && CSample::m_dOversamplingBw > 0.0 ) {
			sSample.sSample.UpSampleTo( CSoundBank::m_ui32OverSample );
		}
		auto aInserted = m_mSamples.emplace( _ui32Sound, std::move( sSample ) );
		return &aInserted.first->second;
	}

	/**
	 * Walks the song data to make sure that it ends exactly where it should.
	 *
	 * \param _vStream The song data.
	 * \param _ui8Channels The number of channels.
	 * \return Returns true if the last tick ends on the last byte of the song data.
	 */
	bool CDcmDriver::ValidateStream( const std::vector<uint8_t> &_vStream, uint8_t _ui8Channels ) {
		size_t stPos = 0;
		uint32_t ui32Skip = 0;
		while ( stPos < _vStream.size() ) {
			for ( uint32_t C = 0; C < _ui8Channels && stPos < _vStream.size(); ++C ) {
				if ( ui32Skip ) {
					--ui32Skip;
					continue;
				}
				uint8_t ui8Flags = _vStream[stPos++];
				if ( ui8Flags & NS4_DRF_SKIP ) {
					ui32Skip = ui8Flags & 0x7F;
					continue;
				}
				if ( ui8Flags & NS4_DRF_FREQUENCY ) { stPos += 2; }
				if ( ui8Flags & NS4_DRF_VOLUME ) { ++stPos; }
				if ( ui8Flags & NS4_DRF_PAN ) { ++stPos; }
				if ( ui8Flags & NS4_DRF_INSTRUMENT ) { ++stPos; }
				if ( ui8Flags & NS4_DRF_OFFSET ) { ++stPos; }
				if ( ui8Flags & NS4_DRF_EXTRA ) {
					if ( stPos >= _vStream.size() ) { return false; }
					uint8_t ui8Extra = _vStream[stPos++];
					if ( ui8Extra & NS4_DEF_TEMPO ) { ++stPos; }
					if ( ui8Extra & NS4_DEF_SKIP_BYTE ) { ++stPos; }
				}
			}
		}
		return stPos == _vStream.size();
	}

	/**
	 * Loads the samples of the instruments into memory the way the game's music loader does: in order, each aligned to 16 bytes with at least 16
	 *	bytes after it, looping samples converted to 16-bit (with the 16 samples after the loop end copied from the loop start), and other samples
	 *	converted to 8-bit (with a 16-byte ramp after them).
	 *
	 * \param _pui8Data The samples.
	 * \param _stSize The size of the data to which _pui8Data points.
	 * \return Returns true if every sample was in the data.
	 */
	bool CDcmDriver::LoadSamples( const uint8_t * _pui8Data, size_t _stSize ) {
		size_t stTotal = 0;
		for ( size_t I = 0; I < m_vInstruments.size(); ++I ) {
			stTotal += size_t( m_vInstruments[I].ui32Length ) * 2 + 0x40;
		}
		m_vMemory.clear();
		m_vMemory.reserve( stTotal );

		bool bComplete = true;
		size_t stSrc = 0;
		uint32_t ui32Alloc = 0;
		for ( size_t I = 0; I < m_vInstruments.size(); ++I ) {
			NS4_DCM_INSTRUMENT & diInst = m_vInstruments[I];
			bool b16 = (diInst.ui16Flags & NS4_DIF_16_BIT) != 0;
			bool bLoop = (diInst.ui16Flags & NS4_DIF_LOOP) != 0;
			uint32_t ui32Len = diInst.ui32Length;
			size_t stBytes = size_t( ui32Len ) * (b16 ? 2 : 1);
			std::vector<uint8_t> vSrc( stBytes, 0 );
			if ( stSrc + stBytes > _stSize ) {
				bComplete = false;
				if ( stSrc < _stSize ) { std::memcpy( vSrc.data(), _pui8Data + stSrc, _stSize - stSrc ); }
				stSrc = _stSize;
			}
			else {
				std::memcpy( vSrc.data(), _pui8Data + stSrc, stBytes );
				stSrc += stBytes;
			}

			diInst.ui32Base = ui32Alloc;
			if ( b16 ) {
				for ( size_t J = 0; J < stBytes; ++J ) {
					Write8( diInst.ui32Base + uint32_t( J ), vSrc[J] );
				}
				if ( bLoop ) {
					for ( uint32_t J = 0; J < ui32Len; ++J ) {
						Write16( diInst.ui32Base + J * 2, int16_t( vSrc[J*2] | (vSrc[J*2+1] << 8) ) );
					}
					diInst.b16Bit = true;
					diInst.ui32WaveLength = ui32Len * 2;
					ui32Alloc = (ui32Alloc + ui32Len * 2 + 0x1F) & ~0xFU;
					PadLoop( diInst );
				}
				else {
					for ( uint32_t J = 0; J < ui32Len; ++J ) {
						Write8( diInst.ui32Base + J, uint8_t( int16_t( vSrc[J*2] | (vSrc[J*2+1] << 8) ) >> 8 ) );
					}
					diInst.b16Bit = false;
					diInst.ui32WaveLength = ui32Len;
					ui32Alloc = (ui32Alloc + ui32Len + 0x1F) & ~0xFU;
					PadRamp( diInst );
				}
			}
			else {
				if ( bLoop ) {
					for ( uint32_t J = 0; J < ui32Len; ++J ) {
						Write16( diInst.ui32Base + J * 2, int16_t( int32_t( int8_t( vSrc[J] ) ) * 256 ) );
					}
					diInst.b16Bit = true;
					diInst.ui32WaveLength = ui32Len * 2;
					ui32Alloc = (ui32Alloc + ui32Len * 2 + 0x1F) & ~0xFU;
					PadLoop( diInst );
				}
				else {
					for ( uint32_t J = 0; J < ui32Len; ++J ) {
						Write8( diInst.ui32Base + J, vSrc[J] );
					}
					diInst.b16Bit = false;
					diInst.ui32WaveLength = ui32Len;
					ui32Alloc = (ui32Alloc + ui32Len + 0x1F) & ~0xFU;
					PadRamp( diInst );
				}
			}
		}
		return bComplete;
	}

	/**
	 * Converts a frequency from the song to the pitch ratio the player gives the synthesizer.
	 *
	 * \param _ui32Frequency The frequency.
	 * \return Returns the pitch ratio.
	 */
	float CDcmDriver::Pitch( uint32_t _ui32Frequency ) const {
		uint32_t ui32Freq = _ui32Frequency & 0xFFFF;
		if ( !ui32Freq ) { return 0.0f; }
		int32_t i32Period = int32_t( 14318184 / ui32Freq );
		double dRate = double( int32_t( std::round( m_dSynthHz ) ) );
		double dPitch = (1712.0 / double( float( i32Period ) )) * 8363.0 / dRate;
		float fPitch = float( dPitch );
		if ( double( fPitch ) >= 2.0 ) { fPitch = 1.0f; }
		if ( fPitch < 0.0f ) { fPitch = -fPitch; }
		return fPitch;
	}

	/**
	 * Converts a volume from the song to the volume the player gives the synthesizer.
	 *
	 * \param _ui8Raw The volume from the song (1-255).
	 * \return Returns the synthesizer volume.
	 */
	int16_t CDcmDriver::Volume( uint8_t _ui8Raw ) const {
		float fVolume = std::sqrt( float( _ui8Raw ) ) * float( int16_t( m_ui16MasterVolume ) ) / 16.0f;
		return int16_t( int32_t( fVolume ) );
	}

	/**
	 * Converts a time to samples as libultra does for the time until the player's next tick (_timeToSamplesNoRound()).
	 *
	 * \param _ui32Micros The time in microseconds.
	 * \return Returns the number of samples.
	 */
	uint32_t CDcmDriver::TimeToSamples( uint32_t _ui32Micros ) const {
		float fTmp = float( _ui32Micros ) * float( int32_t( std::round( m_dSynthHz ) ) );
		return uint32_t( int32_t( float( double( fTmp ) / 1000000.0 + 0.5 ) ) );
	}

	/**
	 * Writes a byte to memory, growing the memory if needed.
	 *
	 * \param _ui32Addr The address.
	 * \param _ui8Val The byte to write.
	 */
	void CDcmDriver::Write8( uint32_t _ui32Addr, uint8_t _ui8Val ) {
		if ( _ui32Addr >= m_vMemory.size() ) {
			m_vMemory.resize( size_t( _ui32Addr ) + 1, 0 );
		}
		m_vMemory[_ui32Addr] = _ui8Val;
	}

	/**
	 * Writes the 16 samples after the loop end of a 16-bit wave (copied from the loop start, or the loop backwards for ping-pong loops).
	 *
	 * \param _diInst The instrument.
	 */
	void CDcmDriver::PadLoop( const NS4_DCM_INSTRUMENT &_diInst ) {
		for ( uint32_t I = 0; I < 16; ++I ) {
			uint32_t ui32Dst = _diInst.ui32Base + (_diInst.ui32LoopEnd + I) * 2;
			uint32_t ui32Src = (_diInst.ui16Flags & NS4_DIF_PING_PONG) ?
				_diInst.ui32Base + (_diInst.ui32LoopStart - 1 - I) * 2 :
				_diInst.ui32Base + (_diInst.ui32LoopStart + I) * 2;
			Write16( ui32Dst, Read16( ui32Src ) );
		}
	}

	/**
	 * Writes the 16-byte ramp after the end of an 8-bit wave (from the byte after the wave towards 0).
	 *
	 * \param _diInst The instrument.
	 */
	void CDcmDriver::PadRamp( const NS4_DCM_INSTRUMENT &_diInst ) {
		uint32_t ui32End = _diInst.ui32Base + _diInst.ui32WaveLength;
		int32_t i32Start = int32_t( int8_t( Read8( ui32End ) ) );
		uint8_t ui8Step = uint8_t( i32Start >> 4 );
		uint8_t ui8Total = 0;
		for ( uint32_t I = 0; I < 16; ++I ) {
			Write8( ui32End + I, uint8_t( i32Start - int32_t( ui8Total ) ) );
			ui8Total = uint8_t( ui8Total + ui8Step );
		}
	}

}	// namespace ns4
