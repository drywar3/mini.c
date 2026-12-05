#pragma once

#include <mini.cc/string.h>
#include <mini.cc/string_view.h>
#include <mini.cc/array.h>

namespace mini
{
    struct Format_Args
    {
        bool debug = false;
        int width = -1;
        int padding = 0;
    };

    template<typename Type>
    struct __fmt
    {
        static void operator()(String *buffer, Format_Args args, const Type &object)
        {
            (void)args;
            (void)object;
            buffer->append_fmt("<unknown>");
        }
    };

    template<typename Type>
    struct __fmt<Type*>
    {
        static void operator()(String *buffer, Format_Args args, const Type *object)
        {
            (void)args;
            buffer->append_fmt("%p", (void*)object);
        }
    };

    template<>
    struct __fmt<double>
    {
        static void operator()(String *buffer, Format_Args args, const double &object)
        {
            buffer->append_fmt("%.*f", args.width, object);
        }
    };

    template<>
    struct __fmt<int>
    {

        static void operator()(String *buffer, Format_Args args, const int &object)
        {
            buffer->append_fmt("%.*d", args.width, object);
        }
    };

    template<>
    struct __fmt<uint32>
    {
        static void operator()(String *buffer, Format_Args args, const uint32 &object)
        {
           buffer->append_fmt("%.*d", args.width, object);
       }
    };

    template<>
    struct __fmt<uint64>
    {
        static void operator()(String *buffer, Format_Args args, const uint32 &object)
        {
            buffer->append_fmt("%.*ld", args.width, object);
        }
    };

    template<>
    struct __fmt<int64>
    {
        static void operator()(String *buffer, Format_Args args, const int64 &object)
        {
            buffer->append_fmt("%.*ld", args.width, object);
        }
    };

    template<>
    struct __fmt<uint8>
    {
        static void operator()(String *buffer, Format_Args args, const uint8 &object)
        {
            if (args.debug) {
                buffer->append_fmt("'0x%.*x'", args.width, object);
            } else {
                buffer->append_fmt("%.*d", args.width, object);
            }
        }
    };

    template<>
    struct __fmt<char>
    {
        static void operator()(String *buffer, Format_Args args, const char &object)
        {
            if (args.debug) {
                buffer->append_fmt("'%.*c'", args.width, object);
            } else {
                buffer->append_fmt("%.*c", args.width, object);
            }
        }

#if 0
        static void operator()(String *buffer, Format_Args args, const char* object)
        {
            if (args.debug) {
                buffer->append_fmt("\"%.*s\"", args.width == -1 ? strlen(object) : args.width, object);
            } else {
                buffer->append_fmt("%.*s", args.width == -1 ? strlen(object) : args.width, object);
            }
        }
#endif
    };

    template<typename T>
    struct __fmt<Array<T>>
    {
        static void operator()(String *buffer, Format_Args args, const Array<T> &object)
        {
            if (args.width != -1) {
                if (args.debug) buffer->append('[');
                for (usize index = 0; index < (usize)args.width; index++) {
                    if (index != 0) {
                        if (args.debug) buffer->append_fmt(",");
                        buffer->append(' ');
                    }
                    if (index >= object.count()) buffer->append_fmt("null");
                    else {
                        __fmt<T>()(buffer, {}, object[index]);
                    }
                }
                if (args.debug) buffer->append(']');
                return;
            }

            usize n = 0;
            if (args.debug) buffer->append_fmt("[");
            for (auto &item : object.iter()) {
                if (n != 0) {
                    if (args.debug) buffer->append_fmt(", ");
                    else            buffer->append_fmt(" ");
                }
                __fmt<T>()(buffer, {.debug = args.debug}, item);
                n += 1;
            }
            if (args.debug) buffer->append_fmt("]");
        }
     };

     template<typename T>
     struct __fmt<Array<T> *>
     {
        static void operator()(String *buffer, Format_Args args, const Array<T> *object)
        {
            if (args.debug) {
                usize n = 0;
                buffer->append_fmt("<(%p)[", (void*)object);
                for (auto &item : object->iter()) {
                    if (n != 0) buffer->append_fmt(", ");
                    __fmt<T>()(buffer, {.debug = args.debug}, item);
                    n += 1;
                }
                buffer->append_fmt("]>");
            } else {
                __fmt<void*>()(buffer, args, (void*)object);
            }
        }
    };

    template<>
    struct __fmt<String>
    {
        static void operator()(String *buffer, Format_Args args, const String &object)
        {
            if (args.debug) {
                buffer->append_fmt("\"%.*s\"", args.width == -1 ? object.count() : args.width, object.data());
            } else {
                buffer->append_fmt("%.*s", args.width == -1 ? object.count() : args.width, object.data());
            }
        }
    };

    template<>
    struct __fmt<StringView>
    {
        static void operator()(String *buffer, Format_Args args, const StringView &object)
        {
            if (args.debug) {
                buffer->append_fmt("\"%.*s\"", SV(object));
            } else {
                buffer->append_fmt("%.*s", SV(object));
            }
        }
    };

    template<>
    struct __fmt<const char *>
    {
        static void operator()(String *buffer, Format_Args args, const char *object)
        {
            if (args.debug) {
                buffer->append_fmt("\"%.*s\"", args.width == -1 ? strlen(object) : args.width, object);
            } else {
                buffer->append_fmt("%.*s", args.width == -1 ? strlen(object) : args.width, object);;
            }
        }
    };

    static inline Format_Args parse_format_args(const char *&fmt)
    {
        Format_Args args = {};
        if (*fmt == '#') {
            args.debug = true;
            fmt++;
        }

        if (*fmt == '{') {
            fmt++;
            if (*fmt == '.') {
                fmt++;
                char *end = nullptr;
                int value = strtoll(fmt, &end, 10);
                if (fmt == end) MINI_TODO();
                fmt = end;
                args.width = value;
            }
            MINI_ASSERT(*fmt == '}', "Invalid format argument");
            fmt++;
        }
        return args;
    }

    static inline void format_to_string(String *out, const char *string)
    {
        out->append_fmt("%s", string);
    }

    template<typename T>
    void format_to_string(String *out, const char *fmt, T object)
    {
        while (fmt) {
            if (*fmt == '%') {
                fmt++;
                Format_Args fmt_args = parse_format_args(fmt);
                __fmt<T>()(out, fmt_args, object);
                return format_to_string(out, fmt);
            } else {
                char ch = *fmt;
                out->append(ch);
                fmt++;
            }
        }
    }

    template<typename T, typename... Rest>
    void format_to_string(String *out, const char *fmt, const T object, Rest... args)
    {
        while (fmt) {
            if (*fmt == '%') {
                fmt++;
                Format_Args fmt_args = parse_format_args(fmt);
                __fmt<T>()(out, fmt_args, object);
                return format_to_string(out, fmt, args...);
            } else {
                char ch = *fmt;
                out->append(ch);
                fmt++;
            }
        }
    }

    template<typename... Args>
    void print(FILE *file, const char *fmt, Args... args)
    {
        MINI_ASSERT(file, "Invalid file passed to mini::print");
        String out{mini_default_allocator()};
        format_to_string(&out, fmt, args...);
        fwrite(out.data(), sizeof(char), out.count(), file);
        out.destroy();
    }

    template<typename... Args>
    void print(const char *fmt, Args... args)
    {
        print(stdout, fmt, args...);
    }

    template<typename... Args>
    void println(FILE *file, const char *fmt, Args... args)
    {
        print(file, fmt, args...);
        print(file, "\n");
    }

    template<typename... Args>
    void println(const char *fmt, Args... args)
    {
        println(stdout, fmt, args...);
    }

} // namespace mini
