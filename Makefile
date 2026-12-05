pwd != pwd

includes ?= -I$(pwd)/. -I$(pwd)/include
build_dir ?= $(pwd)/build
bin_dir ?= $(pwd)/bin

c_compiler ?= clang
cc_compiler ?= clang++



all:
	@printf "[lib] mini.c\n"
	@cd $(pwd)/src && make -s src="$(pwd)/src" includes="$(includes)" build_dir="$(build_dir)" bin_dir="$(bin_dir)"\
        c_compiler="$(c_compiler)" cc_compiler="$(cc_compiler)"
	@printf "[lib] mini.cc\n"
	@cd $(pwd)/src/mini.cc && make src="$(pwd)/src/mini.cc" includes="$(includes)" build_dir="$(build_dir)"\
        bin_dir="$(bin_dir)" -s c_compiler="$(c_compiler)" cc_compiler="$(cc_compiler)"
