#ifndef MINI_FS_H
#define MINI_FS_H

#include "mini.c/allocator.h"
#include "mini.c/string.h"
#include "mini.c/string_view.h"

#if defined(__cplusplus)
extern "C" {
#endif

bool mini_fs_exists(const char *filepath);
bool mini_fs_read_entire_file(const char *path, Mini_String *out);
bool mini_fs_write_buffer_to_file(const char *path, const uint8 *buffer, usize count);
Mini_String mini_fs_canonicalize(const char *path, Mini_Allocator allocator);
bool mini_fs_canonicalize_into(const char *path, Mini_String *out);

Mini_String mini_fs_path_parent(Mini_StringView path);
Mini_StringView mini_fs_path_extension(Mini_StringView path);
Mini_String mini_fs_path_with_extension(Mini_StringView path, Mini_Allocator allocator);

bool mini_fs_path_is_directory(const char *filepath);
bool mini_fs_path_is_file(const char *filepath);
bool mini_fs_path_is_symlink(const char *filepath);

#if defined(__cplusplus)
}
#endif

#endif // MINI_FS_H
