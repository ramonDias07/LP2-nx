// lp2-nx t101 (2026-12-30, review kernel-io #1): what was written to the files of writable devices (saves, profiles),
// kept by host path until the save is closed, so the content manager can tell a whole save from one whose write failed
// or came short. The definitions are in host_path_file.cpp; host_path_entry.cpp keeps the notes true when a file is made
// anew, cut, renamed or deleted, and content_manager.cpp asks at the close.

#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace rex::filesystem {

// A write of `asked` bytes at `offset` that put `done` of them (ok false: the file system refused it).
void NoteWrite(const std::filesystem::path& file, uint64_t offset, uint64_t asked, uint64_t done, bool ok);
// The file's length was set.
void NoteLength(const std::filesystem::path& file, uint64_t length);
void NoteRenamed(const std::filesystem::path& from, const std::filesystem::path& to);
// Drops the notes of a file, or of everything inside a folder.
void ForgetWriteNotes(const std::filesystem::path& path);
// What went wrong with the writes to the files inside `folder` and was not put right by a later write (a write that
// failed or came short; a file shorter on the card than what was written to it). Empty = nothing.
std::string WriteTrouble(const std::filesystem::path& folder);

}  // namespace rex::filesystem
