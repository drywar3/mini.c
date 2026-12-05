#pragma once

namespace mini
{
    template<typename Fn>
    struct ScopeGuard {
        ScopeGuard() {}

        ScopeGuard(Fn fn) : fn(fn) {}
        ~ScopeGuard() {
            fn();
        }
        /* todo: add move/copy operators */

        ScopeGuard<Fn> operator+(Fn fn) {
            return ScopeGuard(fn);
        }
    private:
        Fn fn;
    };

    struct _ScopeGuardPlus {
        template<typename Fn>
        ScopeGuard<Fn> operator+(Fn fn) {
            return ScopeGuard(fn);
        }
    };
} // namespace mini


#define XXX(a, b) a##b
#define XX(a, b)  XXX(a, b)

#define MINI_DEFER auto XX(defer_on_, __LINE__) = mini::_ScopeGuardPlus() + [&]()
