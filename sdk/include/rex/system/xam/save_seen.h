// lp2-nx t103 (2026-12-31, the user: a notice about the online mode when the player reaches the main menu): the game
// lists the saves right after PRESS START (XamContentAggregateCreateEnumerator), with or without a save on the card.
// The count of those calls, for the app's overlay (lp2_overlay.h). Header only: no link dependency between the libraries.
#pragma once

#include <atomic>
#include <cstdint>

namespace rex::system::xam {
inline std::atomic<uint32_t> g_save_list_asked{0};
}  // namespace rex::system::xam
