// SPDX-License-Identifier: GPL-2.0-or-later

// The menu's sounds: short effects as it is used (moving, choosing, going back...) and a style's music, mixed on a thread of
// their own and sent to the console's audio output (on a Switch 2, through aud:u). The menu's own effects are made here, from
// tones; a style can give its own, and music, as WAV files in its folder: 16-bit PCM or IMA ADPCM, mono or stereo, any rate
// (48000 Hz plays as it is, the rest is resampled). Nothing is required: without the output, everything is silent.
#pragma once

#include <map>
#include <string>

namespace Sound {

/// The output and its thread. False, with `why`, when the console's audio output can't be had (the menu is then silent).
bool Start(std::string& why);
void Stop();

/// An effect, by name: move, focus, select, start, back, open, close, page, style, carry, drop, error, ask, toggle. One of the
/// style's own files when it has one by that name, else the menu's own.
void Effect(const std::string& name);

/// A style's own effects (name: a WAV file, as the C library takes its path), in place of the menu's; empty: the menu's.
/// What can't be read is left out, and said by Problems().
void UseEffects(const std::map<std::string, std::string>& files, float volume);

/// Music, from a WAV file streamed off the card (as the C library takes its path), at `volume` (0..1), from its start again at
/// its end when `loop`. The same file as now: it goes on as it is. Empty: none.
void Music(const std::string& file, float volume, bool loop);

/// The menu's own levels (its settings), 0..1: everything is played at these, times a style's own.
void Levels(float effects, float music);

/// What couldn't be played lately (a file that isn't a WAV this reads), for the style's log; emptied by reading it.
std::string Problems();

} // namespace Sound
