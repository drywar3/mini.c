#pragma once

#include <mini.c/string_view.h>
#include <cstring>

#define SV(sv) SVARG(sv.base())

namespace mini
{
    struct StringView {
      public:
        StringView();
        StringView(const char *s);
        StringView(const char *s, usize length);
        StringView(Mini_StringView s) : base_(s) {}

        inline bool operator==(const mini::StringView &b) const
        {
            if (length() != b.length()) return false;
            if (data() == b.data()) return true;
            return std::memcmp(data(), b.data(), length()) == 0;
        }


        Mini_String to_string(Mini_Allocator a = mini_default_allocator()) const
        {
            return mini_sv_to_string(base_, a);
        }

        Mini_StringView &base() { return base_; }
        const Mini_StringView &base() const { return base_; }

        StringView substr(usize n, usize length) const {
            return mini_sv_substr(base_, n, length);
        }

        bool begins_with(mini::StringView prefix) const {
            return mini_sv_begins_with(base(), prefix.base());
        }

        bool ends_with(mini::StringView suffix) const {
            return mini_sv_ends_with(base(), suffix.base());
        }

        mini::StringView shift_right(int n) const {
            return substr(n, length() - n);
        }

        usize length() const { return base_.length; }
        const char *data() const { return base_.data; }

        operator Mini_StringView() const { return base_; }

        const char &operator[](usize n) const
        {
            MINI_ASSERT(n < length(), "index out of bounds");
            return base_.data[n];
        }
      private:
        Mini_StringView base_;
    };
} // namespace mini
