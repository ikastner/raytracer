.PHONY: build run test clean

build:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build -j4

run: build
	./build/raytracer

test: build
	cd build && ctest --output-on-failure

clean:
	rm -rf build
