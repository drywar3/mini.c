#include <mini.cc/fs.h>
#include <mini.c/default_allocator.h>

int main() {
    auto allocator = mini_default_allocator();
    const char *path = "./Makefile";
    auto buffer = mini::fs::canonicalize(path);
    printf("%s - %s\n", path, buffer.data());

    buffer.clear();
    MINI_ASSERT(mini::fs::read_entire_file(path, &buffer),);
    printf("INFO: read %zu bytes\n", buffer.count());
}
