#pragma once

#include "../Driver/NS4DriverVoiceEvents.h"
#include "../SoundBank/NS4SoundBank.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>


namespace ns4 {

	/**
	 * Class CDcmDriver
	 * \brief A port of H2O's "DCMPLAYER" (Tetrisphere), which plays DCM ("DCM1") modules.
	 *
	 * Description: A DCM module is a tracker song that was converted ahead of time into the values the player hands to the libultra synthesizer on
	 *	every tick: for each channel, the frequency, volume, pan, instrument, sample offset, and whether the voice is (re)started.  Every tracker
	 *	effect (slides, vibrato, arpeggios, volume slides, etc.) is already baked into these per-tick values, so the player has no effect logic of its
	 *	own and its output is exactly the list of synthesizer calls it makes.  The module also holds the samples of its instruments, which the player
	 *	copies into memory one after another (converting them as it goes) the way the game does: a sample offset moves the start of a sample's wave
	 *	table without moving its loop, so a looping voice can play past the end of its sample into the samples that follow it.
	 *
	 * Ticks are numbered in units of NS4_DCM_SAMPLES_PER_TICK samples at the synthesizer's output rate (libultra rounds the time of every parameter
	 *	down to 16 samples).  Every channel of the module is a track.  The song loops by starting over from the beginning (when looping is enabled),
	 *	so the loop markers surround the whole song.
	 */
	class CDcmDriver : public CDriverVoiceEvents {
	public :
		CDcmDriver();


		// == Functions.
		/**
		 * Determines if a file is a DCM module.
		 *
		 * \param _vData The contents of the file.
		 * \return Returns true if the file starts with "DCM1".
		 */
		static bool												IsDcm( const std::vector<uint8_t> &_vData );

		/**
		 * Loads a DCM module (as SubDrag exports it: the header, the instruments, the decompressed song data, and the decompressed samples of the
		 *	instruments in order).
		 *
		 * \param _vData The contents of the file.
		 * \return Returns true if the module was loaded.
		 */
		bool													Load( const std::vector<uint8_t> &_vData );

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
		bool													Play( uint64_t _ui64MaxTicks, bool _bStopAtLoops, std::vector<NS4_DRIVER_TRACK> &_vTracks );

		/**
		 * Gets the wave that a voice plays when it is started with the given sound (the ui32Parm0 of NS4_DVC_START: the instrument in the low 16
		 *	bits and the instrument's sample offset in bits 16-23).  The wave holds the samples the voice reads from the game's memory: from the
		 *	offset to the loop end (looping waves) or to the end of the wave table (other waves).
		 *
		 * \param _ui32Sound The sound.
		 * \return Returns the wave, or nullptr if the instrument does not exist.
		 */
		const CSoundBank::NS4_SAMPLE *							Sample( uint32_t _ui32Sound ) const;

		/**
		 * Sets the master volume of the player (the volume the game gives the player, which scales the volume of every channel).
		 *
		 * \param _ui16Volume The volume (0-0x7FFF).
		 */
		void													SetMasterVolume( uint16_t _ui16Volume ) { m_ui16MasterVolume = _ui16Volume; }

		/**
		 * Sets whether the song starts over when it ends (the player's loop flag).
		 *
		 * \param _bLoop If true, the song loops.
		 */
		void													SetLoop( bool _bLoop ) { m_bLoop = _bLoop; }

		/**
		 * Sets the output rate of the synthesizer, which the player uses to convert frequencies to pitch ratios and libultra uses to convert times to
		 *	samples.
		 *
		 * \param _dHz The output rate.
		 */
		void													SetSynthHz( double _dHz ) { m_dSynthHz = _dHz; }

		/**
		 * Gets the number of channels of the loaded module.
		 *
		 * \return Returns the number of channels.
		 */
		uint32_t												Channels() const { return m_ui8Channels; }

		/**
		 * Gets the warnings produced while loading and playing.
		 *
		 * \return Returns the warnings.
		 */
		const std::vector<std::string> &						Warnings() const { return m_vWarnings; }

		/**
		 * Gets the length of a tick in seconds.
		 *
		 * \param _dGameHz The real playback rate of the hardware.
		 * \return Returns the length of a tick in seconds.
		 */
		static double											TickSeconds( double _dGameHz ) { return double( NS4_DCM_SAMPLES_PER_TICK ) / _dGameHz; }


		// == Members.
		/** The number of synthesizer samples in a tick. */
		static constexpr uint32_t								NS4_DCM_SAMPLES_PER_TICK = 16;

		/** The delay, in samples, the player gives every voice (pvoice->offset), after which voices are started and changed. */
		static constexpr uint32_t								NS4_DCM_VOICE_OFFSET = 0x140;

		/** The length, in samples, of the volume ramp to 0 with which a voice is silenced before it is stopped. */
		static constexpr uint32_t								NS4_DCM_STOP_RAMP = 0x100;

		/** The time between ticks, in microseconds, until the song sets a tempo. */
		static constexpr uint32_t								NS4_DCM_DEFAULT_TICK_US = 20000;


	protected :
		// == Enumerations.
		/** Instrument flags. */
		enum NS4_DCM_INSTRUMENT_FLAGS : uint16_t {
			NS4_DIF_16_BIT										= (1 << 0),	/**< The sample is 16-bit (little-endian); otherwise it is 8-bit. */
			NS4_DIF_LOOP										= (1 << 2),	/**< The sample loops. */
			NS4_DIF_PING_PONG									= (1 << 3),	/**< The 16 samples after the loop end are the loop played backwards. */
		};

		/** The flags at the start of a channel's data on a tick. */
		enum NS4_DCM_ROW_FLAGS : uint8_t {
			NS4_DRF_EXTRA										= 0x01,		/**< A byte of extra flags (NS4_DCM_EXTRA_FLAGS) follows the channel's values. */
			NS4_DRF_START										= 0x02,		/**< The voice is (re)started. */
			NS4_DRF_OFFSET										= 0x04,		/**< The sample offset of the instrument (in units of 256 bytes) follows. */
			NS4_DRF_INSTRUMENT									= 0x08,		/**< The instrument follows. */
			NS4_DRF_PAN											= 0x10,		/**< The pan (0-255) follows. */
			NS4_DRF_VOLUME										= 0x20,		/**< The volume (0-255) follows. */
			NS4_DRF_FREQUENCY									= 0x40,		/**< The frequency (16 bits, little-endian) follows. */
			NS4_DRF_SKIP										= 0x80,		/**< The low 7 bits are the number of channel slots after this one that have no data. */
		};

		/** The extra flags. */
		enum NS4_DCM_EXTRA_FLAGS : uint8_t {
			NS4_DEF_SKIP_BYTE									= 0x20,		/**< An unused byte follows. */
			NS4_DEF_TEMPO										= 0x40,		/**< The tempo (beats per minute) follows. */
		};


		// == Types.
		/** An instrument. */
		struct NS4_DCM_INSTRUMENT {
			uint32_t											ui32Length;		/**< The length of the sample in samples. */
			uint32_t											ui32LoopStart;	/**< The start of the loop in samples. */
			uint32_t											ui32LoopEnd;	/**< The end of the loop in samples. */
			uint16_t											ui16Flags;		/**< NS4_DCM_INSTRUMENT_FLAGS. */
			uint16_t											ui16SampleId;	/**< The sample's number in the game's sample table (informational). */
			uint32_t											ui32Base;		/**< The address of the wave in m_vMemory. */
			uint32_t											ui32WaveLength;	/**< The length of the wave table in bytes. */
			bool												b16Bit;			/**< If true, the wave is 16-bit (big-endian) in memory; otherwise it is 8-bit. */
		};

		/** The state of a channel. */
		struct NS4_DCM_CHANNEL {
			float												fPitch;			/**< The pitch ratio. */
			uint32_t											ui32Frequency;	/**< The frequency the pitch ratio was made from. */
			int16_t												i16Volume;		/**< The volume given to the synthesizer. */
			uint8_t												ui8RawVolume;	/**< The volume from the song (1-255). */
			uint8_t												ui8Pan;			/**< The pan (0-127). */
			uint8_t												ui8Instrument;	/**< The instrument. */
			bool												bPlaying;		/**< The voice has been started (the player never clears this until the song starts over). */
		};


		// == Members.
		/** The song data. */
		std::vector<uint8_t>									m_vStream;
		/** The instruments. */
		std::vector<NS4_DCM_INSTRUMENT>							m_vInstruments;
		/** The memory into which the samples are loaded. */
		std::vector<uint8_t>									m_vMemory;
		/** The waves that have been made, indexed by sound (see Sample()). */
		mutable std::map<uint32_t, CSoundBank::NS4_SAMPLE>		m_mSamples;
		/** The warnings produced while loading and playing. */
		std::vector<std::string>								m_vWarnings;
		/** The output rate of the synthesizer. */
		double													m_dSynthHz;
		/** The master volume. */
		uint16_t												m_ui16MasterVolume;
		/** The number of channels. */
		uint8_t													m_ui8Channels;
		/** If true, the song starts over when it ends. */
		bool													m_bLoop;


		// == Functions.
		/**
		 * Walks the song data to make sure that it ends exactly where it should.
		 *
		 * \param _vStream The song data.
		 * \param _ui8Channels The number of channels.
		 * \return Returns true if the last tick ends on the last byte of the song data.
		 */
		static bool												ValidateStream( const std::vector<uint8_t> &_vStream, uint8_t _ui8Channels );

		/**
		 * Loads the samples of the instruments into memory the way the game's music loader does: in order, each aligned to 16 bytes with at least 16
		 *	bytes after it, looping samples converted to 16-bit (with the 16 samples after the loop end copied from the loop start), and other samples
		 *	converted to 8-bit (with a 16-byte ramp after them).
		 *
		 * \param _pui8Data The samples.
		 * \param _stSize The size of the data to which _pui8Data points.
		 * \return Returns true if every sample was in the data.
		 */
		bool													LoadSamples( const uint8_t * _pui8Data, size_t _stSize );

		/**
		 * Converts a frequency from the song to the pitch ratio the player gives the synthesizer.
		 *
		 * \param _ui32Frequency The frequency.
		 * \return Returns the pitch ratio.
		 */
		float													Pitch( uint32_t _ui32Frequency ) const;

		/**
		 * Converts a volume from the song to the volume the player gives the synthesizer.
		 *
		 * \param _ui8Raw The volume from the song (1-255).
		 * \return Returns the synthesizer volume.
		 */
		int16_t													Volume( uint8_t _ui8Raw ) const;

		/**
		 * Converts a time to samples as libultra does for the time until the player's next tick (_timeToSamplesNoRound()).
		 *
		 * \param _ui32Micros The time in microseconds.
		 * \return Returns the number of samples.
		 */
		uint32_t												TimeToSamples( uint32_t _ui32Micros ) const;

		/**
		 * Reads a byte from memory.
		 *
		 * \param _ui32Addr The address.
		 * \return Returns the byte, or 0 if the address is outside of memory.
		 */
		uint8_t													Read8( uint32_t _ui32Addr ) const { return _ui32Addr < m_vMemory.size() ? m_vMemory[_ui32Addr] : 0; }

		/**
		 * Reads a big-endian 16-bit sample from memory.
		 *
		 * \param _ui32Addr The address.
		 * \return Returns the sample.
		 */
		int16_t													Read16( uint32_t _ui32Addr ) const { return int16_t( (Read8( _ui32Addr ) << 8) | Read8( _ui32Addr + 1 ) ); }

		/**
		 * Writes a byte to memory, growing the memory if needed.
		 *
		 * \param _ui32Addr The address.
		 * \param _ui8Val The byte to write.
		 */
		void													Write8( uint32_t _ui32Addr, uint8_t _ui8Val );

		/**
		 * Writes a big-endian 16-bit sample to memory.
		 *
		 * \param _ui32Addr The address.
		 * \param _i16Val The sample to write.
		 */
		void													Write16( uint32_t _ui32Addr, int16_t _i16Val ) {
			Write8( _ui32Addr, uint8_t( uint16_t( _i16Val ) >> 8 ) );
			Write8( _ui32Addr + 1, uint8_t( _i16Val ) );
		}

		/**
		 * Writes the 16 samples after the loop end of a 16-bit wave (copied from the loop start, or the loop backwards for ping-pong loops).
		 *
		 * \param _diInst The instrument.
		 */
		void													PadLoop( const NS4_DCM_INSTRUMENT &_diInst );

		/**
		 * Writes the 16-byte ramp after the end of an 8-bit wave (from the byte after the wave towards 0).
		 *
		 * \param _diInst The instrument.
		 */
		void													PadRamp( const NS4_DCM_INSTRUMENT &_diInst );
	};

}	// namespace ns4
