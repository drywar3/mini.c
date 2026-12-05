#pragma once

#include "mini.c/string.h"
#include "mini.c/default_allocator.h"

#include "mini.cc/string_view.h"
#include "mini.cc/string.h"

namespace mini::fs
{
    bool exists(mini::StringView path);
    bool read_entire_file(mini::StringView path, mini::String *out);
    bool write_buffer_to_file(mini::StringView path, const uint8 *buffer, usize count);
    mini::String canonicalize(mini::StringView path, Mini_Allocator allocator = mini_default_allocator());

    namespace path {
        mini::String parent(mini::StringView path, Mini_Allocator allocator = mini_default_allocator());
        mini::StringView extension(mini::StringView path);
        mini::String with_extension(mini::StringView path, Mini_Allocator allocator = mini_default_allocator());
        bool is_directory(mini::StringView path);
        bool is_file(mini::StringView path);
        bool is_symlink(mini::StringView path);
    }
} // namespace mini::fs
