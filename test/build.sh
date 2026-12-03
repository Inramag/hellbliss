cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build

mkdir -p bin/resources
rsync -a --delete resources/ bin/resources/
