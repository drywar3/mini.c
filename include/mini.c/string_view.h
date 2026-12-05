#ifndef MINI_C_STRING_VIEW_H
#define MINI_C_STRING_VIEW_H

#include "mini.c/allocator.h"
#include "mini.c/mini_def.h"
#include "mini.c/string.h"

#ifndef SVARG
#define SVARG(sv) (int)sv.length, sv.data
#endif

#if defined(__cplusplus)
extern "C" {
#endif

typedef struct Mini_StringView {
    const char *data;
    usize length;
} Mini_StringView;

Mini_StringView mini_sv_init(const char *data, usize length);
Mini_StringView mini_sv_from_cstr(const char *string);

Mini_StringView mini_sv_trimr(Mini_StringView sv);
Mini_StringView mini_sv_triml(Mini_StringView sv);
Mini_StringView mini_sv_trim(Mini_StringView sv);

bool mini_sv_contains(Mini_StringView sv, char ch);
bool mini_sv_contains_cstr(Mini_StringView sv, const char *str);

bool mini_sv_begins_with_str(Mini_StringView sv, const char *prefix);
bool mini_sv_ends_with_str(Mini_StringView sv, const char *suffix);

bool mini_sv_begins_with(Mini_StringView sv, Mini_StringView prefix);
bool mini_sv_ends_with(Mini_StringView sv, Mini_StringView suffix);

bool mini_sv_equals(Mini_StringView sv1, Mini_StringView sv2);
bool mini_sv_equals_cstr(Mini_StringView sv1, const char *str);

Mini_StringView mini_sv_substr(Mini_StringView sv, usize n, usize length);

Mini_String mini_sv_to_string(Mini_StringView sv, Mini_Allocator allocator);

Mini_StringView mini_string_substr(Mini_String string, usize n, usize count);

#if defined(MINI_SHORT_NAMES)
    #define sv_init mini_sv_init
    #define sv_initc mini_sv_from_cstr
    #define sv_trimr mini_sv_trimr
    #define sv_triml mini_sv_triml
    #define sv_trim mini_sv_trim
    #define sv_contains mini_sv_contains
    #define sv_containsc mini_sv_contains_cstr
    #define sv_begins_withc mini_sv_begins_with_str
    #define sv_ends_withc mini_sv_ends_with_str
    #define sv_begins_with mini_sv_begins_with
    #define sv_ends_with mini_sv_ends_with
    #define sv_eq mini_sv_equals
    #define sv_eqc mini_sv_equals_cstr
    #define sv_substr mini_sv_substr
    #define sv_to_str mini_sv_to_string
    #define str_substr mini_string_substr
#endif

#if defined(__cplusplus)
}
#endif

#endif // MINI_C_STRING_VIEW_H
