#include "mini.c/fs.h"
#include "mini.cc/fs.h"
#include "mini.cc/scope_guard.h"

#include <stdio.h>
#include <stdlib.h>

mini::String mini::fs::canonicalize(mini::StringView path, Mini_Allocator allocator)
{
    auto spath = path.to_string(allocator);
    MINI_DEFER { mini_string_destroy(&spath); };
    return mini::String(mini_fs_canonicalize(spath, allocator));
}


bool mini::fs::exists(mini::StringView path)
{
    auto spath = path.to_string(mini_default_allocator());
    MINI_DEFER { mini_string_destroy(&spath); };
    return mini_fs_exists(spath);
}

bool mini::fs::read_entire_file(mini::StringView path, mini::String *out) {
    auto spath = path.to_string(mini_default_allocator());
    MINI_DEFER { mini_string_destroy(&spath); };
    return mini_fs_read_entire_file(spath, &out->base_);
}

bool mini::fs::write_buffer_to_file(mini::StringView path, const uint8 *buffer, usize count) { MINI_TODO(); }

mini::String mini::fs::path::parent(mini::StringView path, Mini_Allocator allocator) { MINI_TODO(); }
mini::StringView mini::fs::path::extension(mini::StringView path) { MINI_TODO(); }
mini::String mini::fs::path::with_extension(mini::StringView path, Mini_Allocator allocator) { MINI_TODO(); }
bool mini::fs::path::is_directory(mini::StringView path) { MINI_TODO(); }
bool mini::fs::path::is_file(mini::StringView path) { MINI_TODO(); }
bool mini::fs::path::is_symlink(mini::StringView path) { MINI_TODO(); }
