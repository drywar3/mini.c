#define MINI_SHORT_NAMES
#include <mini.c/map.h>
#include <mini.c/default_allocator.h>

#include <assert.h>

uint64 strhash(void *p)
{
    const char **sp = (const char**)p;
    const char *str = *sp;
    if (!str) return 0;
    usize hash = 14695981039346656037ULL;
    while (*str) {
        hash ^= (unsigned char)(*str++);
        hash *= 1099511628211ULL;
    }
    return hash;
}

bool streq(void *one, void *two)
{
    return !strcmp(*((const char**)one), (*(const char **)two));
}

void dtor(void *kp, void *vp)
{
    const char *key = *(const char**)kp;
    double value = *(double*)vp;
    printf("key = `%s` and value = %f\n", key, value);
}

int main()
{
    Mini_Allocator allocator = mini_default_allocator();
    void *map = map_init(char *, double, strhash, streq, allocator);
    map_attach_dtor(map, dtor);
    _Defer map_destroy(map, char*, int);

    map_put(map, (char*)"james", 20.0);
    double value = *mini_map_get(map, double, (const char*)"james");
    printf("value = %f\n", value);

    map_put(map, (char*)"foobar", 1000.0);
    value = *map_get(map, double, (const char*)"foobar");
    printf("value = %f\n", value);

    map_put(map, (char*)"joshua", 40.0);
    double *score = map_put_and_get(map, (char*)"bonlang", 50.0);
    printf("value = %f\n", *score);
    *score = 10;
    printf("value = %f\n", *score);

    map_foreach(map, const char *, key, double, value, {
        printf("=======================\n");
        printf("key = %s\n", *key);
        printf("value = %f\n", *value);
    });
    printf("=======================\n");
}
