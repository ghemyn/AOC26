# !/usr/bin/bash
cmake -S $1 -G "Ninja" -B build -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ && cmake --build build