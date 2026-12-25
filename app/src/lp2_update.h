// lp2-nx (2026-12-24): the update at the start, as Budokai-NX's launcher: see lp2_update.cpp.
#pragma once

namespace lp2::update {

// Writes to the log what the update step did: it runs before there is a log.
void LogStart();
// The game's first frames are on the screen: a version just installed is kept (see Recover).
void Confirm();

}  // namespace lp2::update
