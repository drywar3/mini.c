#pragma once

#include "mini.c/string.h"
#include "mini.cc/array.h"
#include <cstdarg>

namespace mini
{
    struct String {
        Mini_String base_;

        String() : base_(nullptr) {}
        explicit String(Mini_Allocator alloc) : base_(mini_string_init(alloc)) {}
        explicit String(Mini_String b) : base_(b) {}

        Mini_String &data()
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return base_;
        }

        const Mini_String &data() const
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return base_;
        }

        bool operator==(const String &other) const
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return mini_string_equals(base_, other.base_);
        }

        const char &operator[](usize n) const
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return base_[n];
        }

        char &operator[](usize n)
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return base_[n];
        }

        usize count() const
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            return mini_string_count(base_);
        }

        static String build(Mini_Allocator a, const char *fmt, ...)
        {
            String s(a);
            va_list args;
            va_start(args, fmt);
            usize n = vsnprintf(nullptr, 0, fmt, args);
            char *string = MINI_ALLOC_MANY(a, char, n + 1);
            va_start(args, fmt);
            n = vsnprintf(string, n + 1, fmt, args);
            s.append_fmt("%s", string);
            MINI_FREE(a, string);
            return s;
        }

        void append(char ch)
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            mini_string_append(&base_, ch);
        }

        void append_fmt(const char *fmt, ...)
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            va_list args;
            va_start(args, fmt);
            usize n = vsnprintf(nullptr, 0, fmt, args);

            auto a = MINI_ARRAY_HDR(base_)->allocator;

            char *string = MINI_ALLOC_MANY(a, char, n + 1);
            va_start(args, fmt);

            n = vsnprintf(string, n + 1, fmt, args);
            mini_string_append_string(&base_, string);
            MINI_FREE(a, string);
        }

        void append_bytes(const uint8 *bytes, usize count)
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            for (usize n = 0; n < count; n++) {
                mini_array_append(base_, bytes[n]);
            }
        }

        Array<uint8> to_bytes(Mini_Allocator allocator = mini_default_allocator()) const
        {
            return arr_from_range<uint8>((const uint8*)data(), count(), allocator);
        }

        void clear()
        {
            MINI_ASSERT(base_ != nullptr, "invalid base pointer");
            mini_array_clear(base_);
            base_[0] = '\0';
            MINI_ARRAY_HDR(base_)->count = 1; // one null-terminator
        }

        void destroy()
        {
            mini_string_destroy(&base_);
        }
    };
} // namespace mini
