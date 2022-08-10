#!/bin/bash
cd c23_project/
mkdir debug
cd debug/
cmake ../CMakeLists.txt
rm -rf bin/ CMakeFiles/ lib/ CMakeCache.txt cmake_install.cmake
make
rm -rf bin/ CMakeFiles/ lib/ CMakeCache.txt cmake_install.cmake project
cd unit-tests/
rm -rf CMakeFiles/ cmake_install.cmake unit-tests
cd ../../../

