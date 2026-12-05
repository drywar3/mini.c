includes ?= ./include
build_dir ?= ./build
bin_dir ?= ./bin

sources = $(wildcard $(src)/*.c)
objects = $(patsubst $(src)/%.c, $(build_dir)/%.o, $(sources))

libname = mini.c
target = $(bin_dir)/lib$(libname).a

c_compiler ?= clang
cc_compiler ?= clang++

flags = -lasan

all: $(objects)
	@mkdir -p $(bin_dir)
	@$(AR) rcs $(target) $(objects)
	@printf "[%s] %-10s %s\n" $(c_compiler) "shared" $(target)

$(build_dir)/%.o: $(src)/%.c
	@$(c_compiler) -c $^ -o $@ -I$(includes)
	@printf "[%s] %-10s %s\n" $(c_compiler) "object" $@
