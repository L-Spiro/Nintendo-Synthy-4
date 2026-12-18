NS4_ENUM( NS4_EPT_STD ),										/**< Standard pan table. */
NS4_ENUM( NS4_EPT_HEADPHONES ),									/**< Headphones pan table. */
NS4_ENUM( NS4_EPT_MONO ),										/**< Mono pan (no table). */
NS4_ENUM( NS4_EPT_STEREO ),										/**< Stereo pan table. */
NS4_ENUM( NS4_EPT_LIBULTRA ),									/**< libultra/n_audio equal-power pan (eqpower[]): pan = channel pan - 64 + sample pan, clamped to 0-127; L = eqpower[pan], R = eqpower[127-pan]. */
NS4_ENUM( NS4_EPT_LINEAR ),										/**< Linear pan (MikMod): pan = channel pan - 64 + sample pan, clamped to 0-127; L = (127 - pan) / 127, R = pan / 127. */
NS4_ENUM( NS4_EPT_BALANCE ),										/**< Balance pan (Paradigm, Indy Racing 2000): pan = channel pan - 64 + sample pan, clamped to 0-127, then p = int( (pan / 127 - 0.5) * 255 ); L = p <= 0 ? 1 : 1 - p / 128, R = p >= 0 ? 1 : 1 + p / 128. */
