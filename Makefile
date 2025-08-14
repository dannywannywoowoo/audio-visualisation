init: 
	cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build build

valgrind:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
	cmake --build build
	cmake --build build --target valgrind
