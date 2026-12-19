#pragma once

#include "../Driver/NS4DriverVoiceEvents.h"

#include <cstdint>
#include <istream>
#include <map>
#include <string>
#include <vector>


namespace ns4 {

	/**
	 * Class CMusyXDriver
	 * \brief A port of Factor 5's MusyX sound system for the Nintendo 64 (as built into Indiana Jones and the Infernal Machine): the song
	 *	sequencer, the SoundMacro interpreter, the voice allocator, and the parts of the synthesizer that decide what each hardware voice
	 *	plays (ADSR, volume, pan, pitch, sample start, loop and end).
	 *
	 * Description: The project (the pool of SoundMacros, tables, keymaps and layers, the project's groups with their page tables, drum
	 *	tables and MIDI setups, and the sample directory) comes from the ".musyx" file SubDrag's sound bank tool writes next to the sound
	 *	bank, and the song comes from SubDrag's "TrackParseDebug" text, which lists the song's bytes and its song ID.  The driver is run one
	 *	192-sample sub-frame at a time at the synthesizer's output rate (MusyX runs the sequencer and the voices every 2 sub-frames at
	 *	22,050 Hz, about 57.4 times per second) and records what each hardware voice plays during each sub-frame.  The result is rendered
	 *	by CMidiFile::RenderMusyXVoiceToStereo().
	 *
	 * Every voice event uses the sub-frame as its tick.  The voice's volumes are the levels the synthesizer ramps to (linearly) over the
	 *	sub-frame, and pitches are relative to the output rate (a ratio of 1.0 plays the sample at the output rate).
	 */
	class CMusyXDriver : public CDriverVoiceEvents {
	public :
		CMusyXDriver();


		// == Types.
		/** A sample of the sample directory. */
		struct NS4_MX_SAMPLE {
			uint16_t											ui16Id;				/**< The sample's ID. */
			uint8_t												ui8RootKey;			/**< The note at which the sample plays at its own rate. */
			uint32_t											ui32Rate;			/**< The sample's rate. */
			uint32_t											ui32Samples;		/**< The number of samples. */
			uint32_t											ui32LoopStart;		/**< The loop start. */
			uint32_t											ui32LoopLength;		/**< The loop length (0 = no loop). */
			uint32_t											ui32Tail;			/**< Samples after the loop (when 10 or more, a released voice leaves the loop and plays to the end). */
		};


		// == Functions.
		/**
		 * Determines if a debug file holds a MusyX song: the line "MusyX Song" is near the top.
		 *
		 * \param _isStream The text stream.  It is returned to the position at which it was given.
		 * \return Returns true if the text is a MusyX song debug file.
		 */
		static bool												IsMusyXDebug( std::istream &_isStream );

		/**
		 * Loads a MusyX song "TrackParseDebug" text file (the song ID and the song's bytes).
		 *
		 * \param _isStream The text stream, positioned at the start of the file.
		 * \return Returns true if the song was loaded.
		 */
		bool													LoadDebug( std::istream &_isStream );

		/**
		 * Sets the project from the contents of a ".musyx" file.
		 *
		 * \param _vFile The contents of the file.
		 * \return Returns true if the project is valid.
		 */
		bool													SetProject( const std::vector<uint8_t> &_vFile );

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
		bool													Play( uint32_t _ui32Bank, uint64_t _ui64MaxTicks, bool _bStopAtLoops, std::vector<NS4_DRIVER_TRACK> &_vTracks );

		/**
		 * Sets the synthesizer's output rate (22,050 Hz in Indiana Jones and the Infernal Machine).
		 *
		 * \param _ui32Hz The output rate.
		 */
		void													SetOutputRate( uint32_t _ui32Hz ) { m_ui32OutputHz = _ui32Hz ? _ui32Hz : 22050; }

		/**
		 * Gets the synthesizer's output rate.
		 *
		 * \return Returns the output rate.
		 */
		uint32_t												OutputRate() const { return m_ui32OutputHz; }

		/**
		 * Sets the number of hardware voices (16 in Indiana Jones and the Infernal Machine, at most 32).
		 *
		 * \param _ui32Voices The number of voices.
		 */
		void													SetVoices( uint32_t _ui32Voices ) { m_ui32Voices = _ui32Voices < 1 ? 1 : (_ui32Voices > NS4_MX_MAX_VOICES ? NS4_MX_MAX_VOICES : _ui32Voices); }

		/**
		 * Sets the song ID, replacing the one in the debug text.
		 *
		 * \param _ui32Id The song ID.
		 */
		void													SetSongId( uint32_t _ui32Id ) { m_ui32SongId = _ui32Id; }

		/**
		 * Gets the song ID.
		 *
		 * \return Returns the song ID.
		 */
		uint32_t												SongId() const { return m_ui32SongId; }

		/**
		 * Gets a sample of the sample directory by its index (the index is the sound number in the sound bank).
		 *
		 * \param _ui32Index The index of the sample.
		 * \return Returns the sample or nullptr.
		 */
		const NS4_MX_SAMPLE *									Sample( uint32_t _ui32Index ) const { return _ui32Index < m_vSamples.size() ? &m_vSamples[_ui32Index] : nullptr; }

		/**
		 * Gets the warnings produced while loading and playing.
		 *
		 * \return Returns the warnings.
		 */
		const std::vector<std::string> &						Warnings() const { return m_vWarnings; }

		/**
		 * Gets the number of output samples per sub-frame.
		 *
		 * \return Returns the number of output samples per sub-frame.
		 */
		static constexpr uint32_t								SamplesPerTick() { return NS4_MX_SUBFRAME; }

		/**
		 * Resamples the way the hardware does: a 4-tap filter picked by the top 6 bits of the fraction.
		 *
		 * \param _pdSamples The samples before, at, and the 2 after the position.
		 * \param _dFrac The fraction between the sample at the position and the next.
		 * \return Returns the resampled value.
		 */
		static double											Resample( const double * _pdSamples, double _dFrac );


		// == Members.
		/** Samples per sub-frame. */
		static constexpr uint32_t								NS4_MX_SUBFRAME = 192;

		/** The most hardware voices. */
		static constexpr uint32_t								NS4_MX_MAX_VOICES = 32;


	protected :
		// == Enumerations.
		/** Voice flags. */
		enum NS4_MX_VOICE_FLAGS : uint32_t {
			NS4_MVF_SYNTH_WAS_ON								= (1 << 0),	/**< The hardware voice was playing when the macro started (it is stopped on the first frame). */
			NS4_MVF_STARTED										= (1 << 1),	/**< The macro started this frame (the voice cannot be stolen yet). */
			NS4_MVF_WAIT_KEYOFF									= (1 << 2),	/**< The wait ends when the key is released. */
			NS4_MVF_KEYOFF										= (1 << 3),	/**< The key has been released. */
			NS4_MVF_SAMPLE_ON									= (1 << 4),	/**< A sample was started. */
			NS4_MVF_SAMPLE_PENDING								= (1 << 5),	/**< A sample starts on this frame's voice update. */
			NS4_MVF_FREE_PENDING								= (1 << 6),	/**< The voice is freed on its next frame. */
			NS4_MVF_SYNTH_KEYOFF								= (1 << 7),	/**< The hardware voice's key is released on this frame's voice update (KEYOFF). */
			NS4_MVF_PITCH_SET									= (1 << 8),	/**< The pitch was set by SETPITCH. */
			NS4_MVF_ADSR_SET									= (1 << 9),	/**< The envelope was set by SETADSR (STARTSAMPLE keeps it). */
			NS4_MVF_PORTA_ON									= (1 << 11),	/**< Portamento is on. */
			NS4_MVF_PORTA_OFF									= (1 << 12),	/**< Portamento is controlled by PORTAMENTO instead of the portamento controller. */
			NS4_MVF_PORTA_SEEN									= (1 << 13),	/**< The portamento controller has been checked. */
			NS4_MVF_VIBRATO										= (1 << 14),	/**< Vibrato is on. */
			NS4_MVF_VIBRATO_MOD									= (1 << 15),	/**< The vibrato depth is scaled by the mod wheel. */
			NS4_MVF_VOL_RAMP									= (1 << 16),	/**< A volume ramp (ENVELOPE, FADEIN) runs. */
			NS4_MVF_PITCHWHEEL									= (1 << 17),	/**< The pitch wheel is applied even before a sample starts. */
			NS4_MVF_PORTA_LEGATO								= (1 << 18),	/**< The portamento continues from the previous note. */
			NS4_MVF_WAIT_SAMPLE_END								= (1 << 19),	/**< The wait ends when the sample ends. */
			NS4_MVF_PEDAL										= (1 << 29),	/**< The sustain pedal is down. */
		};

		/** The controller evaluators of a voice. */
		enum NS4_MX_EVALUATORS : uint32_t {
			NS4_ME_VOLUME,			/**< Volume (controller 7). */
			NS4_ME_PAN,				/**< Pan (controller 10). */
			NS4_ME_SPAN,			/**< Surround pan (controller 0x83). */
			NS4_ME_PITCHWHEEL,		/**< Pitch wheel. */
			NS4_ME_DOPPLER,			/**< Doppler (controller 0x84). */
			NS4_ME_MODWHEEL,		/**< Mod wheel (controller 1). */
			NS4_ME_PEDAL,			/**< Sustain pedal (controller 0x40). */
			NS4_ME_PORTAMENTO,		/**< Portamento (controller 0x41). */
			NS4_ME_REVERB,			/**< Reverb (controller 0x5B). */
			NS4_ME_TOTAL,			/**< The number of evaluators. */
		};


		// == Types.
		/** A SoundMacro command. */
		struct NS4_MX_CMD {
			uint32_t											ui32W0;				/**< The first word (big-endian). */
			uint32_t											ui32W1;				/**< The second word (big-endian). */
		};

		/** A page-table entry (an object to play for a program). */
		struct NS4_MX_PAGE {
			uint16_t											ui16Object;			/**< The SoundMacro, keymap or layer. */
			uint8_t												ui8Priority;		/**< The priority. */
			uint8_t												ui8MaxVoices;		/**< The most voices the object may use. */
			uint8_t												ui8Program;			/**< The program (0xFF ends the table). */
		};

		/** A song group of the project. */
		struct NS4_MX_GROUP {
			uint16_t											ui16Id;				/**< The group's ID. */
			std::vector<NS4_MX_PAGE>							vPages;				/**< The page table. */
			std::vector<NS4_MX_PAGE>							vDrums;				/**< The drum page table. */
			std::map<uint16_t, std::vector<uint8_t>>			mSetups;			/**< The MIDI setups (16 entries of program, volume, pan, reverb, chorus), by song ID. */
		};

		/** One input of a controller evaluator. */
		struct NS4_MX_EVAL_INPUT {
			uint8_t												ui8Ctrl;			/**< The controller (or 0xA0/0xA1 for the LFOs). */
			uint8_t												ui8Combine;			/**< 0 = set, 1 = add, 2 = multiply. */
			int16_t												i16Scale;			/**< The scale (0x100 = 1.0). */
		};

		/** A controller evaluator. */
		struct NS4_MX_EVALUATOR {
			NS4_MX_EVAL_INPUT									eiInputs[4];		/**< The inputs. */
			uint8_t												ui8Count;			/**< The number of inputs. */
		};

		/** A low-frequency oscillator. */
		struct NS4_MX_LFO {
			uint32_t											ui32Phase;			/**< The time into the period. */
			uint32_t											ui32Period;			/**< The period (0 = off). */
			int16_t												i16Value;			/**< The output (-4,096..4,096). */
		};

		/** A voice (the SoundMacro side). */
		struct NS4_MX_VOICE {
			int32_t												i32Macro;			/**< The macro (index into m_vMacros, -1 = none). */
			uint32_t											ui32Cmd;			/**< The next command. */
			int32_t												i32RetMacro;		/**< The macro to which STOP returns. */
			uint32_t											ui32RetCmd;			/**< The command to which STOP returns. */
			int32_t												i32TrapMacro;		/**< The macro run when the key is released (-1 = none). */
			uint32_t											ui32TrapCmd;		/**< The command run when the key is released. */
			uint32_t											ui32Flags;			/**< NS4_MX_VOICE_FLAGS. */
			int32_t												i32ChainNext;		/**< The next voice of the same note (-1 = none). */
			int32_t												i32ChainPrev;		/**< The previous voice of the same note (-1 = none). */
			int32_t												i32Id;				/**< (Object << 16) | (note << 8) | voice (-1 = free). */
			uint32_t											ui32Vid;			/**< The ID of the note (0 = none). */
			uint8_t												ui8Busy;			/**< Set while the voice starts another macro. */
			uint8_t												ui8Group;			/**< The volume group. */
			uint8_t												ui8Aux;				/**< The studio (unused). */
			uint8_t												ui8Chan;			/**< The MIDI channel (0xFF = none). */
			uint8_t												ui8Seq;				/**< The sequencer (0xFF = none). */
			uint8_t												ui8Sfx;				/**< Set for voices that are not played by a song. */
			uint8_t												ui8Slot;			/**< The song's track slot. */
			uint8_t												ui8Priority;		/**< The priority. */
			uint32_t											ui32Age;			/**< The age counter (the lowest is stolen first). */
			uint32_t											ui32SampleInfo;		/**< The sample's root key << 24 | rate. */
			uint16_t											ui16AgeSpeed;		/**< How fast the age counter counts down. */
			uint16_t											ui16RootObject;		/**< The object that started the voice. */
			uint16_t											ui16MacroId;		/**< The macro's ID. */
			uint16_t											ui16Note;			/**< The note. */
			uint16_t											ui16OrigNote;		/**< The note the voice was started with. */
			int8_t												i8Detune;			/**< The detune in cents. */
			uint8_t												ui8LastNote;		/**< The channel's previous note. */
			uint32_t											ui32Vol;			/**< The volume (16.16, 0-0x7F0000). */
			uint32_t											ui32OrigVol;		/**< The velocity << 16. */
			int32_t												i32VolRate;			/**< The volume ramp's step. */
			uint32_t											ui32VolTarget;		/**< The volume ramp's target. */
			int32_t												i32VolTime;			/**< The volume ramp's remaining time. */
			uint32_t											ui32Pan[2];			/**< The pan and the surround pan (16.16). */
			uint32_t											ui32PanRate[2];		/**< The pan sweeps' steps. */
			uint32_t											ui32PanTime[2];		/**< The pan sweeps' remaining time. */
			uint32_t											ui32PanTarget[2];	/**< The pan sweeps' targets. */
			uint32_t											ui32Sweep[2];		/**< The pitch sweeps. */
			uint32_t											ui32SweepStep[2];	/**< The pitch sweeps' steps. */
			uint8_t												ui8SweepCount[2];	/**< The pitch sweeps' lengths. */
			uint8_t												ui8SweepLeft[2];	/**< The pitch sweeps' remaining steps. */
			NS4_MX_LFO											lLfo[2];			/**< The LFOs. */
			uint8_t												ui8VibSemis;		/**< The vibrato depth in semitones. */
			uint8_t												ui8VibCents;		/**< The vibrato depth in cents. */
			uint32_t											ui32VibPhase;		/**< The time into the vibrato's period. */
			uint32_t											ui32VibPeriod;		/**< The vibrato's period. */
			int32_t												i32VibValue;		/**< The vibrato's output. */
			uint32_t											ui32PortaTime;		/**< The portamento's time. */
			uint32_t											ui32PortaLength;	/**< The portamento's length. */
			uint32_t											ui32PortaPitch;		/**< The portamento's pitch. */
			uint8_t												ui8PortaMode;		/**< The portamento's mode. */
			uint8_t												ui8PwDown;			/**< The pitch-wheel range down. */
			uint8_t												ui8PwUp;			/**< The pitch-wheel range up. */
			uint16_t											ui16PwCache;		/**< The last pitch-wheel value. */
			uint8_t												ui8RevScale;		/**< The reverb scale. */
			uint8_t												ui8RevAdd;			/**< The reverb added. */
			uint16_t											ui16LoopCount;		/**< The LOOP counter. */
			uint32_t											ui32WaitUntil;		/**< The time at which the wait ends (0 = not waiting, 0xFFFFFFFF = forever). */
			uint32_t											ui32WaitBase;		/**< The time the last wait ended. */
			uint32_t											ui32Time;			/**< The voice's time (milliseconds * 256). */
			uint8_t												ui8InitVel;			/**< The starting velocity. */
			uint8_t												ui8InitPan;			/**< The starting pan. */
			uint8_t												ui8InitChan;		/**< The starting MIDI channel. */
			uint8_t												ui8InitSeq;			/**< The starting sequencer. */
			uint8_t												ui8InitSlot;		/**< The starting track slot. */
			uint8_t												ui8InitGroup;		/**< The starting volume group. */
			uint8_t												ui8InitAux;			/**< The starting studio. */
			NS4_MX_EVALUATOR									eEval[NS4_ME_TOTAL];	/**< The controller evaluators. */
			uint16_t											ui16Vars[16];		/**< The macro variables. */
		};

		/** A hardware voice of the synthesizer. */
		struct NS4_MX_SYNTH {
			uint8_t												ui8State;			/**< 0 = off, 1 = starting, 2 = playing. */
			uint8_t												ui8Immediate;		/**< Set if the last sub-frame was the voice's first (its levels were not ramped). */
			uint8_t												ui8KeyOn;			/**< Cleared when the key is released. */
			uint16_t											ui16Pitch;			/**< The pitch (4.12, relative to the output rate). */
			int16_t												i16Level[4];		/**< Left, right, rear, reverb (before the envelope). */
			int16_t												i16Out[4];			/**< The levels of the last sub-frame. */
			uint16_t											ui16Attack;			/**< The attack in milliseconds. */
			uint16_t											ui16Decay;			/**< The decay in milliseconds. */
			float												fSustain;			/**< The sustain level. */
			uint16_t											ui16Release;		/**< The release in milliseconds. */
			float												fEnv;				/**< The envelope level. */
			uint32_t											ui32EnvTime;		/**< The time into the envelope stage (milliseconds * 65,536). */
			float												fEnvTarget;			/**< The envelope stage's target. */
			float												fEnvStart;			/**< The envelope stage's start. */
			uint16_t											ui16EnvLength;		/**< The envelope stage's length in milliseconds. */
			uint8_t												ui8EnvStage;		/**< 0 = attack, 1 = decay, 2 = sustain, 3 = release. */
			int32_t												i32Sample;			/**< The sample (index into m_vSamples, -1 = none). */
			double												dPos;				/**< The position in the sample. */
			uint32_t											ui32Offset;			/**< The start offset. */
		};

		/** A note waiting for its key release. */
		struct NS4_MX_NOTE {
			uint32_t											ui32Vid;			/**< The ID of the note. */
			uint32_t											ui32OffTick;		/**< The tick of the key release. */
			uint32_t											ui32Frac;			/**< The fraction of the note's time. */
			uint32_t											ui32Time;			/**< The note's time. */
		};

		/** A track slot of the song. */
		struct NS4_MX_SLOT {
			uint32_t											ui32RegionList;		/**< The start of the slot's region list (0 = none). */
			uint32_t											ui32Region;			/**< The next region (0 = done). */
			uint32_t											ui32Frac;			/**< The fraction of the slot's time. */
			uint32_t											ui32Time;			/**< The slot's time in ticks. */
			uint32_t											ui32TrkFrac;		/**< The fraction of the track's time. */
			uint32_t											ui32TrkTime;		/**< The track's time in ticks. */
			uint32_t											ui32TrkLast;		/**< The tick of the last event. */
			uint32_t											ui32Events;			/**< The next event (0 = none). */
			uint32_t											ui32PitchWheel;		/**< The next pitch-wheel change (0 = none). */
			uint32_t											ui32ModWheel;		/**< The next mod-wheel change (0 = none). */
			uint16_t											ui16PitchValue;		/**< The pitch wheel. */
			uint16_t											ui16ModValue;		/**< The mod wheel. */
			uint32_t											ui32PitchTick;		/**< The tick of the last pitch-wheel change. */
			uint32_t											ui32ModTick;		/**< The tick of the last mod-wheel change. */
			uint8_t												ui8Chan;			/**< The MIDI channel. */
			int8_t												i8VelAdd;			/**< Added to velocities. */
			int8_t												i8Transpose;		/**< Added to notes. */
		};

		/** The sequencer. */
		struct NS4_MX_SEQ {
			bool												bActive;			/**< The song plays. */
			uint8_t												ui8ProgPage[128];	/**< The page-table entry of each program (0xFF = none). */
			uint8_t												ui8DrumPage[128];	/**< The drum page-table entry of each program (0xFF = none). */
			uint32_t											ui32ChanPage[16];	/**< The page of each channel ((object << 16) | (priority << 8) | max voices, 0xFFFFFFFF = none). */
			uint32_t											ui32TickFrac;		/**< The fraction of ticks per frame (16 bits). */
			uint32_t											ui32TickInt;		/**< The whole ticks per frame. */
			uint32_t											ui32TickHalf;		/**< Half of the whole ticks per frame (the look-ahead). */
			uint32_t											ui32Tempo;			/**< The tempo (beats per minute). */
			uint32_t											ui32TempoTable;		/**< The tempo table (0 = none). */
			uint32_t											ui32TempoNext;		/**< The next tempo change. */
			uint32_t											ui32TempoFrac;		/**< The fraction of the song's time. */
			uint32_t											ui32TempoTime;		/**< The song's time in ticks. */
			uint16_t											ui16Speed;			/**< The speed (0x100 = 1.0). */
			uint16_t											ui16LoopCount;		/**< The number of loops. */
			NS4_MX_SLOT											sSlots[38];			/**< The track slots. */
			std::vector<NS4_MX_NOTE>							vNotes;				/**< Notes waiting for their key releases. */
			std::vector<uint32_t>								vReleased;			/**< Notes whose keys have been released. */
		};

		/** A note ID. */
		struct NS4_MX_VID {
			uint32_t											ui32Vid;			/**< The ID. */
			int32_t												i32Voice;			/**< The first voice of the note ((object << 16) | (note << 8) | voice). */
		};

		/** Per-voice recording state. */
		struct NS4_MX_RECORD {
			uint8_t												ui8State;			/**< The last synthesizer state recorded. */
			uint8_t												ui8KeyOn;			/**< The last key state recorded. */
			uint16_t											ui16Pitch;			/**< The last pitch recorded. */
			int16_t												i16Out[4];			/**< The last levels recorded. */
		};


		// == Members.
		/** The SoundMacros. */
		std::vector<std::vector<NS4_MX_CMD>>					m_vMacros;

		/** The index of each SoundMacro by ID. */
		std::map<uint16_t, int32_t>								m_mMacroIds;

		/** The tables by ID. */
		std::map<uint16_t, std::vector<uint8_t>>				m_mTables;

		/** The keymaps by ID (128 entries of 8 bytes). */
		std::map<uint16_t, std::vector<uint8_t>>				m_mKeymaps;

		/** The layers by ID (entries of 12 bytes). */
		std::map<uint16_t, std::vector<uint8_t>>				m_mLayers;

		/** The song groups. */
		std::vector<NS4_MX_GROUP>								m_vGroups;

		/** The sample directory. */
		std::vector<NS4_MX_SAMPLE>								m_vSamples;

		/** The index of each sample by ID. */
		std::map<uint16_t, int32_t>								m_mSampleIds;

		/** The song. */
		std::vector<uint8_t>									m_vSong;

		/** The song ID. */
		uint32_t												m_ui32SongId;

		/** Set when a project is loaded. */
		bool													m_bProject;

		/** Warnings. */
		std::vector<std::string>								m_vWarnings;

		/** The synthesizer's output rate. */
		uint32_t												m_ui32OutputHz;

		/** The number of hardware voices. */
		uint32_t												m_ui32Voices;

		/** Samples per frame. */
		uint32_t												m_ui32FrameSamples;

		/** Time per frame (milliseconds * 256). */
		uint32_t												m_ui32Dt;

		/** The random seed. */
		uint32_t												m_ui32Seed;

		/** The ticks rate of each sequencer (index 3 = no sequencer). */
		uint32_t												m_ui32TickRate[4];

		/** The controllers of each channel of the sequencer and of voices without one (index 1). */
		uint8_t													m_ui8Ctrl[2][16][0x86];

		/** The last note of each channel. */
		uint8_t													m_ui8LastNote[2][16];

		/** The portamento flag of each channel. */
		uint8_t													m_ui8PortaFlag[2][16];

		/** The last voice of each channel. */
		uint8_t													m_ui8LastVoice[16];

		/** The last voice of each voice without a channel. */
		uint8_t													m_ui8LastVoiceNoSeq[NS4_MX_MAX_VOICES];

		/** The volume of each volume group (0x7F = 1.0). */
		int16_t													m_i16GroupVol[32];

		/** The fade of each volume group (0x7F = 1.0). */
		int16_t													m_i16GroupFade[32];

		/** The volume of each track slot. */
		uint8_t													m_ui8SlotVol[38];

		/** The voices. */
		NS4_MX_VOICE											m_vVoices[NS4_MX_MAX_VOICES];

		/** The hardware voices. */
		NS4_MX_SYNTH											m_sSynths[NS4_MX_MAX_VOICES];

		/** The free list (previous, next, free flag). */
		uint8_t													m_ui8FreePrev[NS4_MX_MAX_VOICES];

		/** The free list's next links. */
		uint8_t													m_ui8FreeNext[NS4_MX_MAX_VOICES];

		/** Set for voices on the free list. */
		uint8_t													m_ui8FreeIn[NS4_MX_MAX_VOICES];

		/** The free list's head. */
		uint8_t													m_ui8FreeHead;

		/** The free list's tail. */
		uint8_t													m_ui8FreeTail;

		/** The priority lists' previous links. */
		uint8_t													m_ui8PrioPrev[NS4_MX_MAX_VOICES];

		/** The priority lists' next links. */
		uint8_t													m_ui8PrioNext[NS4_MX_MAX_VOICES];

		/** Set for voices in a priority list. */
		uint8_t													m_ui8PrioIn[NS4_MX_MAX_VOICES];

		/** The first voice of each priority. */
		uint8_t													m_ui8PrioHead[256];

		/** The next priority in use. */
		uint16_t												m_ui16PrioNext[256];

		/** The previous priority in use. */
		uint16_t												m_ui16PrioPrev[256];

		/** The lowest priority in use. */
		uint16_t												m_ui16PrioLowest;

		/** The number of song voices. */
		uint8_t													m_ui8MusicVoices;

		/** The number of other voices. */
		uint8_t													m_ui8SfxVoices;

		/** The most song voices. */
		uint8_t													m_ui8MusicLimit;

		/** The most other voices. */
		uint8_t													m_ui8SfxLimit;

		/** The note IDs, sorted. */
		std::vector<NS4_MX_VID>									m_vVids;

		/** The last note ID. */
		uint32_t												m_ui32VidCounter;

		/** The sequencer. */
		NS4_MX_SEQ												m_sSeq;

		/** The song group. */
		const NS4_MX_GROUP *									m_pgGroup;

		/** Set when a track slot loops during the current frame. */
		bool													m_bLoopedThisFrame;

		/** Set once the song has looped. */
		bool													m_bLooped;


		// == Functions.
		/**
		 * Resets the whole sound system.
		 */
		void													Reset();

		/**
		 * Starts the song.
		 *
		 * \return Returns false if the song has no setup.
		 */
		bool													StartSong();

		/**
		 * Runs the sequencer for one frame.
		 */
		void													SeqUpdate();

		/**
		 * Advances the track slots' regions.
		 *
		 * \return Returns true if a slot plays.
		 */
		bool													SeqRegions();

		/**
		 * Runs the tracks' events.
		 *
		 * \return Returns true if a track plays.
		 */
		bool													SeqEvents();

		/**
		 * Runs the pitch-wheel or mod-wheel changes of the tracks.
		 *
		 * \param _bMod If true, the mod wheel is run.
		 */
		void													SeqWheels( bool _bMod );

		/**
		 * Releases the keys of notes that have ended.
		 *
		 * \return Returns true if notes are waiting for their releases.
		 */
		bool													SeqNoteOffs();

		/**
		 * Resets the tempo table to a tick.
		 *
		 * \param _ui32Tick The tick.
		 */
		void													SeqResetTempo( uint32_t _ui32Tick );

		/**
		 * Recalculates the ticks per frame.
		 */
		void													SeqTicksPerFrame();

		/**
		 * Gets a page-table entry as a word ((object << 16) | (priority << 8) | max voices).
		 *
		 * \param _ui8Chan The channel (9 uses the drum table).
		 * \param _ui8Prog The program.
		 * \param _ui32Word Receives the word.
		 * \return Returns true if the program has an entry.
		 */
		bool													PageWord( uint8_t _ui8Chan, uint8_t _ui8Prog, uint32_t &_ui32Word ) const;

		/**
		 * Sets a controller.
		 *
		 * \param _ui8Ctrl The controller.
		 * \param _ui8Chan The channel.
		 * \param _ui8Seq The sequencer (0xFF = none).
		 * \param _ui8Val The value.
		 */
		void													SetCtrl( uint8_t _ui8Ctrl, uint8_t _ui8Chan, uint8_t _ui8Seq, uint8_t _ui8Val );

		/**
		 * Gets a controller as a 14-bit value.
		 *
		 * \param _ui8Ctrl The controller.
		 * \param _ui8Chan The channel.
		 * \param _ui8Seq The sequencer (0xFF = none).
		 * \return Returns the value.
		 */
		uint32_t												GetCtrl( uint8_t _ui8Ctrl, uint8_t _ui8Chan, uint8_t _ui8Seq ) const;

		/**
		 * Resets the controllers of a channel.
		 *
		 * \param _ui8Chan The channel.
		 * \param _ui8Seq The sequencer (0xFF = none).
		 */
		void													ResetCtrls( uint8_t _ui8Chan, uint8_t _ui8Seq );

		/**
		 * Evaluates a controller evaluator of a voice.
		 *
		 * \param _sVoice The voice.
		 * \param _ui32Eval The evaluator (NS4_MX_EVALUATORS).
		 * \return Returns the value (0-0x3FFF).
		 */
		uint32_t												Evaluate( const NS4_MX_VOICE &_sVoice, uint32_t _ui32Eval ) const;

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
		int32_t													StartObject( uint32_t _ui32Word, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan, uint8_t _ui8Seq,
			uint16_t _ui16Slot, uint8_t _ui8Group, int16_t _i16PrioAdd );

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
		int32_t													StartLayer( uint32_t _ui32Word, uint16_t _ui16Root, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan,
			uint8_t _ui8Seq, uint16_t _ui16Step, uint16_t _ui16Slot, uint8_t _ui8Group, uint8_t _ui8Aux );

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
		int32_t													StartMacro( uint32_t _ui32Word, uint16_t _ui16Root, uint8_t _ui8Note, uint8_t _ui8Vel, uint8_t _ui8Pan, uint8_t _ui8Chan,
			uint8_t _ui8Seq, uint16_t _ui16Step, uint16_t _ui16Slot, bool _bVid, uint8_t _ui8Group, uint8_t _ui8Aux );

		/**
		 * Allocates a voice.
		 *
		 * \param _ui8Prio The priority.
		 * \param _ui8MaxVoices The most voices of the object.
		 * \param _ui16Root The root object.
		 * \param _bSfx If true, the voice is not played by a song.
		 * \return Returns the voice or -1.
		 */
		int32_t													AllocVoice( uint8_t _ui8Prio, uint8_t _ui8MaxVoices, uint16_t _ui16Root, bool _bSfx );

		/**
		 * Removes a voice from its priority list.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													PrioUnlink( uint32_t _ui32Voice );

		/**
		 * Puts a voice into a priority list.
		 *
		 * \param _ui32Voice The voice.
		 * \param _ui8Prio The priority.
		 */
		void													PrioInsert( uint32_t _ui32Voice, uint8_t _ui8Prio );

		/**
		 * Unlinks a voice from its note.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													ResetVoice( uint32_t _ui32Voice );

		/**
		 * Returns a voice to the free list.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													FreeVoice( uint32_t _ui32Voice );

		/**
		 * Gives a voice a note ID.
		 *
		 * \param _ui32Voice The voice.
		 * \return Returns the note ID.
		 */
		uint32_t												NewVid( uint32_t _ui32Voice );

		/**
		 * Finds a note ID.
		 *
		 * \param _ui32Vid The note ID.
		 * \return Returns the index in m_vVids or -1.
		 */
		int32_t													FindVid( uint32_t _ui32Vid ) const;

		/**
		 * Releases the key of a note.
		 *
		 * \param _ui32Vid The note ID.
		 */
		void													KeyOff( uint32_t _ui32Vid );

		/**
		 * Runs a voice's SoundMacro for one frame.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													RunMacro( uint32_t _ui32Voice );

		/**
		 * Runs a SoundMacro command.
		 *
		 * \param _ui32Voice The voice.
		 * \param _cCmd The command.
		 * \return Returns true if the macro stops for this frame.
		 */
		bool													RunCmd( uint32_t _ui32Voice, NS4_MX_CMD &_cCmd );

		/**
		 * Starts waiting (WAIT_TICKS, WAIT_MS and the commands that end with a wait).
		 *
		 * \param _ui32Voice The voice.
		 * \param _cCmd The command.
		 * \return Returns true if the voice waits.
		 */
		bool													Wait( uint32_t _ui32Voice, const NS4_MX_CMD &_cCmd );

		/**
		 * Converts a time in ticks to milliseconds * 256.
		 *
		 * \param _sVoice The voice.
		 * \param _ui32Ticks The ticks.
		 * \return Returns the time.
		 */
		uint32_t												TicksToTime( const NS4_MX_VOICE &_sVoice, uint32_t _ui32Ticks ) const;

		/**
		 * Starts a volume ramp (ENVELOPE, FADEIN).
		 *
		 * \param _ui32Voice The voice.
		 * \param _cCmd The command.
		 * \param _ui32Start The volume at the start of the ramp.
		 */
		void													VolumeRamp( uint32_t _ui32Voice, const NS4_MX_CMD &_cCmd, uint32_t _ui32Start );

		/**
		 * Applies a volume curve table.
		 *
		 * \param _ui16Table The table.
		 * \param _ui32Vol The volume.
		 * \return Returns the new volume.
		 */
		uint32_t												Curve( uint16_t _ui16Table, uint32_t _ui32Vol ) const;

		/**
		 * Sets the note of a voice and remembers it as the channel's last note.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													StoreLastNote( uint32_t _ui32Voice );

		/**
		 * Determines if a voice is the last voice of its channel.
		 *
		 * \param _sVoice The voice.
		 * \return Returns true if the voice is its channel's last voice.
		 */
		bool													IsLastVoice( const NS4_MX_VOICE &_sVoice ) const;

		/**
		 * Gets the next random number.
		 *
		 * \return Returns a number from 0 to 0xFFFF.
		 */
		uint32_t												Random();

		/**
		 * Updates the voices for one frame.
		 */
		void													VoiceUpdate();

		/**
		 * Starts a sample on a hardware voice (STARTSAMPLE).
		 *
		 * \param _ui32Voice The voice.
		 * \param _ui32Sample The sample's index.
		 * \param _ui32Offset The start offset.
		 * \param _bDefaultAdsr If true, the default envelope is used.
		 */
		void													SynthSetSample( uint32_t _ui32Voice, uint32_t _ui32Sample, uint32_t _ui32Offset, bool _bDefaultAdsr );

		/**
		 * Starts a hardware voice's envelope.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													SynthStart( uint32_t _ui32Voice );

		/**
		 * Starts a hardware voice's release.
		 *
		 * \param _ui32Voice The voice.
		 */
		void													SynthRelease( uint32_t _ui32Voice );

		/**
		 * Renders one sub-frame of the hardware voices.
		 */
		void													SynthSubFrame();

		/**
		 * Gets a level from the volume table.
		 *
		 * \param _ui32Vol The volume (16.16).
		 * \return Returns the level.
		 */
		static float											VolTable( uint32_t _ui32Vol );

		/**
		 * Gets a level from the pan table.
		 *
		 * \param _ui32Pan The pan (16.16).
		 * \return Returns the level.
		 */
		static float											PanTable( uint32_t _ui32Pan );

		/**
		 * Gets the sine table's value.
		 *
		 * \param _ui32Phase The phase (0-0xFFF is one period).
		 * \return Returns the value (-4,096..4,096).
		 */
		static int32_t											Sine( uint32_t _ui32Phase );

		/**
		 * Gets a byte of a command (by its big-endian offset).
		 *
		 * \param _cCmd The command.
		 * \param _ui32Off The offset (0-7).
		 * \return Returns the byte.
		 */
		static uint8_t											CmdByte( const NS4_MX_CMD &_cCmd, uint32_t _ui32Off ) {
			return uint8_t( _ui32Off < 4 ? (_cCmd.ui32W0 >> (8 * (3 - _ui32Off))) : (_cCmd.ui32W1 >> (8 * (7 - _ui32Off))) );
		}

		/**
		 * Reads a big-endian 32-bit value from the song.
		 *
		 * \param _ui32Off The offset.
		 * \return Returns the value (0 past the end).
		 */
		uint32_t												SongU32( uint32_t _ui32Off ) const;

		/**
		 * Reads a big-endian 16-bit value from the song.
		 *
		 * \param _ui32Off The offset.
		 * \return Returns the value (0 past the end).
		 */
		uint16_t												SongU16( uint32_t _ui32Off ) const;

		/**
		 * Reads a byte from the song.
		 *
		 * \param _ui32Off The offset.
		 * \return Returns the value (0 past the end).
		 */
		uint8_t													SongU8( uint32_t _ui32Off ) const { return _ui32Off < m_vSong.size() ? m_vSong[_ui32Off] : 0; }

		/**
		 * Multiplies 2 32-bit values, keeping the low 32 bits.
		 *
		 * \param _i32A The first value.
		 * \param _i32B The second value.
		 * \return Returns the low 32 bits of the product.
		 */
		static int32_t											Mul( int32_t _i32A, int32_t _i32B ) { return int32_t( uint32_t( _i32A ) * uint32_t( _i32B ) ); }
	};

}	// namespace ns4
