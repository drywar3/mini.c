#include <mini.cc/fmt.h>
#include <mini.cc/fs.h>
#include <mini.c/default_allocator.h>

using namespace mini;

int main(int argc, char **argv)
{
    print("test | % %# % %# |\n", "foobar", "hello", 10, 'c');

    auto arr = arr_from_range<int>((int[]){10, 20, 30, 40, 50}, 5);
    println("%#{.10}", arr);

    auto args = arr_from_range<const char*>(argv, argc);
    println("args = %#", args);

    String out{mini_default_allocator()};
    fs::read_entire_file("Makefile", &out);
    print("-----------------\n%#{.3}\n-----------------\n", out);
}
