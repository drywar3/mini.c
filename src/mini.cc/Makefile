includes ?= ./include
build_dir ?= ./build
bin_dir ?= ./bin

sources = $(wildcard $(src)/*.cpp)
objects = $(patsubst $(src)/%.cpp, $(build_dir)/%.o, $(sources))

libname = mini.cc
target = $(bin_dir)/lib$(libname).a

c_compiler ?= clang
cc_compiler ?= clang++

all: $(objects)
	@mkdir -p $(bin_dir)
	@$(AR) rcs $(target) $(objects)
	@printf "[%s] %-10s %s\n" $(c_compiler) "shared" $(target)

$(build_dir)/%.o: $(src)/%.cpp
	@$(cc_compiler) -c $^ -o $@ -I$(includes) -std=c++23
	@printf "[%s] %-10s %s\n" $(c_compiler) "object" $@
