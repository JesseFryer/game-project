.PHONY: build-DEBUG build-RELEASE configure-cmake-DEBUG configure-cmake-RELEASE run-testbed-DEBUG run-testbed-RELEASE

build-DEBUG: configure-cmake-DEBUG
	cmake --build build/debug

build-RELEASE: configure-cmake-RELEASE
	cmake --build build/release

configure-cmake-DEBUG:
	cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -D_DEBUG" -DCMAKE_C_FLAGS_DEBUG="-g -D_DEBUG"
	ln -sf build/debug/compile_commands.json compile_commands.json

configure-cmake-RELEASE:
	cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
	ln -sf build/release/compile_commands.json compile_commands.json

run-testbed-DEBUG: build-DEBUG
	./build/debug/apps/testbed/testbed

run-testbed-RELEASE: build-RELEASE
	./build/release/apps/testbed/testbed
