.PHONY: all clean configure submodules

all: configure 
	cmake --build build

submodules:
	git submodule update --init --depth 1
clean:
	rm -rf build
configure: submodules
	cmake -S ./ -B ./build

	