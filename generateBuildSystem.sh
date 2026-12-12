
cmake -G Ninja -D CMAKE_BUILD_TYPE=Release -S . -B build/GccRelease
cmake --build ./build/GccRelease --parallel `nproc`
